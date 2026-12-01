// ad_mon_lostsoul.cpp -- the game code of QuakeC's ad/ad_mon_lostsoul.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0, t2;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_idletimer < time && self.state == ad_LOST_STATE_RUN)
	t0 = self->ad_idletimer < G->time;
	if (QI (t0))
	{
		t1 = self->state == G->AID_LAVA_NAILS_;
	}
	if (t0 && t1)
	{
		// ad_monster_idle_sound();
		qc::ad_monster_idle_sound (self);
	}
	// if (self.t_length < time) {
	if (self->t_length < G->time)
	{
		// ad_particle_explode(self.origin+'0 0 12', self.state, 1, ad_PARTICLE_BURST_YELLOW, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode (self, self->origin + glm::vec3 (0.0f, 0.0f, 12.0f), self->state, 1.0f, G->TRUE_, G->QVR_VRBITS0_HANDSTRACKED_);
		// self.t_length = time + 0.2;
		self.set (&qfields::t_length, G->time + 0.200000003f);
		// self.ad_exactskin = self.ad_exactskin + 1;
		self.set (&qfields::ad_exactskin, self->ad_exactskin + 1.0f);
		// if (self.ad_exactskin > 5) self.ad_exactskin = 0;
		if (self->ad_exactskin > 5.0f)
		{
			self.set (&qfields::ad_exactskin, 0.0f);
		}
		// self.skin = self.ad_exactskin;
		t1 = QF (QCPP_ADDRESS (self, fld::skin, 575379));
		QCPP_STOREP (QI (t1), QI (self->ad_exactskin));
	}
	// if (self.state == ad_LOST_STATE_STAND || self.state == ad_LOST_STATE_GUARD) {
	t0 = self->state == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = self->velocity.x == 0.0f;
		if (QI (t0))
		{
			t1 = self->velocity.y == 0.0f;
		}
		if (t0 && t1)
		{
			// if (self.ad_attack_timer < time) {
			if (self->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				self.set (&qfields::ad_attack_timer, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (self->lip < 1.0f)
				{
					self.set (&qfields::lip, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					self.set (&qfields::lip, -1.0f);
					// self.velocity_z = 2 * self.lip;
				}
				t1 = QF (QCPP_ADDRESS (self, fld::velocity_z, 575411));
				QCPP_STOREP (QI (t1), QI (2.0f * self->lip));
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = self->velocity * self->ad_velocityfriction;
			self.set (&qfields::velocity, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = self->velocity.x > -5.0f;
			if (QI (t0))
			{
				t1 = self->velocity.x < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF (self, fld::velocity, 575426, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = self->velocity.y > -5.0f;
			if (QI (t0))
			{
				t1 = self->velocity.y < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF (self, fld::velocity_y, 575435, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = self->velocity.z > -5.0f;
			if (QI (t0))
			{
				t1 = self->velocity.z < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF (self, fld::velocity_z, 575444, 0.0f);
			}
			// if (self.state == ad_LOST_STATE_GUARD) {
		}
	}
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_meleeattack < time) {
		if (self->ad_meleeattack < G->time)
		{
			// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
			t0 = G->time + 4.0f;
			t1 = qbi::random ();
			t1 = t1 + qbi::random ();
			t2 = qbi::random () * 4.0f;
			t0 = t0 + (t1 + t2);
			self.set (&qfields::ad_meleeattack, t0);
			// if (random() < 0.5) self.lefty = 1;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				self.set (&qfields::lefty, 1.0f);
				// else self.lefty = -1;
			}
			else
			{
				self.set (&qfields::lefty, -1.0f);
				// self.avelocity = '0 0 0';
			}
			self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.avelocity_y = self.lefty*50;
			QSETF (self, fld::avelocity_y, 575475, self->lefty * 50.0f);
			// self.ad_attack_sidestep = 0;
			self.set (&qfields::ad_attack_sidestep, 0.0f);
			// self.ad_attack_sidedeny = rint(4 + random()*4);
			t0 = qbi::random () * 4.0f;
			self.set (&qfields::ad_attack_sidedeny, qbi::rint (4.0f + t0));
		}
		// self.ad_attack_sidestep = self.ad_attack_sidestep + 1;
		self.set (&qfields::ad_attack_sidestep, self->ad_attack_sidestep + 1.0f);
		// if (self.ad_attack_sidestep > self.ad_attack_sidedeny) self.avelocity = '0 0 0';
		t1 = self->ad_attack_sidedeny;
		if (self->ad_attack_sidestep > t1)
		{
			self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// else self.avelocity_y = self.avelocity_y * 1.25;
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (self, fld::avelocity_y, 575498));
			QCPP_STOREP (QI (t1), QI (self->avelocity.y * 1.25f));
			// if (self.ad_lostenemy && self.ad_losttimer < time) {
		}
		t0 = self->ad_lostenemy.bits ();
		if (QI (t0))
		{
			t1 = self->ad_losttimer < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_losttimer = ad_LARGE_TIMER;
			self.set (&qfields::ad_losttimer, G->ad_LARGE_TIMER);
			// if (self.ad_lostenemy.health < 0) self.ad_lostenemy = world;
			if (E (self->ad_lostenemy)->health < 0.0f)
			{
				self.set (&qfields::ad_lostenemy, G->world);
				// else {
				// self.enemy = self.ad_lostenemy;
			}
			else
			{
				self.set (&qfields::enemy, self->ad_lostenemy);
				// self.think = self.ad_th_run;
				t1 = QF (QCPP_ADDRESS (self, fld::think, 575519));
				QCPP_STOREP (QI (t1), self->ad_th_run);
				// self.state = ad_LOST_STATE_RUN;
				self.set (&qfields::state, G->AID_LAVA_NAILS_);
				// ad_FoundHuntTarget(ad_FALSE);
				qc::ad_FoundHuntTarget (self, G->cVR_OffHand);
				// if (self.state == ad_LOST_STATE_STAND || self.state == ad_LOST_STATE_WALK) {
			}
		}
	}
	t0 = self->state == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.count == 0 && self.ad_idlereverse) {
		t1 = self->ad_idlereverse;
		if ((self->count == 0.0f) && t1)
		{
			// if (self.ad_idlebusy == ad_LOST_TURNLEFT || self.ad_idlebusy == ad_LOST_TURNRIGHT) {
			t0 = self->ad_idlebusy == G->AID_LAVA_NAILS_;
			if (!QI (t0))
			{
				t1 = self->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			if (t0 || t1)
			{
				// self.ad_idlebusy = ad_LOST_IDLE;
				self.set (&qfields::ad_idlebusy, 0.0f);
				// self.ad_idlereverse = ad_FALSE;
				self.set (&qfields::ad_idlereverse, 0.0f);
				// self.waitmin = time + 2 + random() * 4;
				t0 = G->time + 2.0f;
				t1 = qbi::random () * 4.0f;
				t0 = t0 + t1;
				self.set (&qfields::waitmin, t0);
			}
			// else if (self.count == ad_LOST_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			t0 = self->count == 5.0f;
			if (QI (t0))
			{
				t1 = !self->ad_idlereverse;
			}
			if (t0 && t1)
			{
				// if (self.state == ad_LOST_STATE_WALK) {
				if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					// if (self.ad_idlebusy == ad_LOST_IDLELEFT) {
					if (self->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// self.ad_idlebusy = ad_LOST_TURNLEFT;
						self.set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
						// self.ad_idlereverse = ad_TRUE;
						self.set (&qfields::ad_idlereverse, G->TRUE_);
						// else if (self.ad_idlebusy == ad_LOST_IDLERIGHT) {
					}
					else if (self->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
					{
						// self.ad_idlebusy = ad_LOST_TURNRIGHT;
						self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
						// self.ad_idlereverse = ad_TRUE;
						self.set (&qfields::ad_idlereverse, G->TRUE_);
						// else {
						// self.ad_idlebusy = ad_LOST_IDLE;
					}
					else
					{
						self.set (&qfields::ad_idlebusy, 0.0f);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = qbi::random () * 4.0f;
						t0 = t0 + t1;
						self.set (&qfields::waitmin, t0);
						// else {
						// if (self.ad_idlebusy == ad_LOST_IDLE && self.waitmin < time) {
					}
				}
				else
				{
					t0 = self->ad_idlebusy == G->cVR_OffHand;
					if (QI (t0))
					{
						t1 = self->waitmin < G->time;
					}
					if (t0 && t1)
					{
						// self.lip = random();
						self.set (&qfields::lip, qbi::random ());
						// if (self.lip < 0.4) self.ad_idlebusy = ad_LOST_TURNLEFT;
						if (self->lip < 0.400000006f)
						{
							self.set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
							// else if (self.lip < 0.6) self.ad_idlebusy = ad_LOST_TURNRIGHT;
						}
						else if (self->lip < 0.600000024f)
						{
							self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// else if (self.lip < 0.8) self.ad_idlebusy = ad_LOST_IDLEB;
						}
						else if (self->lip < 0.800000012f)
						{
							self.set (&qfields::ad_idlebusy, G->TRUE_);
							// else self.ad_idlebusy = ad_LOST_IDLEF;
						}
						else
						{
							self.set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
							// else if (self.ad_idlebusy == ad_LOST_IDLEB || self.ad_idlebusy == ad_LOST_IDLEF) {
						}
					}
					else
					{
						t0 = self->ad_idlebusy == G->TRUE_;
						if (!QI (t0))
						{
							t1 = self->ad_idlebusy == G->VR_ATT_DAGGER_;
						}
						if (t0 || t1)
						{
							// self.ad_idlebusy = ad_LOST_IDLE;
							self.set (&qfields::ad_idlebusy, 0.0f);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random () * 4.0f;
							t0 = t0 + t1;
							self.set (&qfields::waitmin, t0);
							// else if (self.ad_idlebusy == ad_LOST_TURNLEFT) {
						}
						else if (self->ad_idlebusy == G->AID_LAVA_NAILS_)
						{
							// self.ad_idlebusy = ad_LOST_IDLELEFT;
							self.set (&qfields::ad_idlebusy, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random () * 4.0f;
							t0 = t0 + t1;
							self.set (&qfields::waitmin, t0);
							// else if (self.ad_idlebusy == ad_LOST_TURNRIGHT) {
						}
						else if (self->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_)
						{
							// self.ad_idlebusy = ad_LOST_IDLERIGHT;
							self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random () * 4.0f;
							t0 = t0 + t1;
							self.set (&qfields::waitmin, t0);
							// else if (self.ad_idlebusy == ad_LOST_IDLELEFT) {
						}
						else if (self->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
						{
							// if (self.waitmin < time && random() < 0.5) {
							if (self->waitmin < G->time && qbi::random () < 0.5f)
							{
								// self.ad_idlebusy = ad_LOST_TURNLEFT;
								self.set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
								// self.ad_idlereverse = ad_TRUE;
								self.set (&qfields::ad_idlereverse, G->TRUE_);
							}
							// else if (self.ad_idlebusy == ad_LOST_IDLERIGHT) {
						}
						else if (self->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
						{
							// if (self.waitmin < time && random() < 0.5) {
							if (self->waitmin < G->time && qbi::random () < 0.5f)
							{
								// self.ad_idlebusy = ad_LOST_TURNRIGHT;
								self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
								// self.ad_idlereverse = ad_TRUE;
								self.set (&qfields::ad_idlereverse, G->TRUE_);
							}
							// else {
							// self.ad_idlereverse = ad_FALSE;
						}
					}
				}
			}
		}
	}
	else
	{
		self.set (&qfields::ad_idlereverse, 0.0f);
		// self.ad_idlebusy = ad_FALSE;
		self.set (&qfields::ad_idlebusy, 0.0f);
		// if (self.ad_idlereverse) self.count = self.count - 1;
	}
	if (self->ad_idlereverse != 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		// else self.count = self.count + 1;
	}
	else
	{
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count >= ad_LOST_ANIMBLOCK) self.count = 0;
	}
	if (self->count >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::count, 0.0f);
	}
	// if (self.count < 0) self.count = ad_LOST_ANIMBLOCK-1;
	if (self->count < 0.0f)
	{
		self.set (&qfields::count, 5.0f);
	}
	// if (self.ad_idlebusy > 0) ad_fstate = self.ad_idlebusy;
	if (self->ad_idlebusy > 0.0f)
	{
		ad_fstate = self->ad_idlebusy;
	}
	// self.frame = ad_fstate * ad_LOST_ANIMBLOCK + self.count;
	t0 = (ad_fstate * G->QVR_HS_RIGHT_HIP_HOLSTER_) + self->count;
	self.set (&qfields::frame, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_lostsoul.qc:230
void ad_lost_flymode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_flymode);
	int t0;
	// self.solid = ad_SOLID_SLIDEBOX; // Reset just in case
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY; // Turn body into projectile
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// };
}

// ad/ad_mon_lostsoul.qc:239
void ad_lost_stepmode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_stepmode);
	// self.velocity = '0 0 0';   // Back to regular movement
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';   // Cancel any rotation velocity
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.angles_x = self.angles_z = 0; // Reset any X/Y angles
	QSETF (self, fld::angles_z, 575745, 0.0f);
	QSETF (self, fld::angles_x, 575747, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;  // Always reset
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;  // Back to discreet movement
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_mon_lostsoul.qc:251
void ad_lost_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_stand1);
	// void() ad_lost_stand1 = [ $idle1, ad_lost_stand1 ] {
	game::self ().state (0.0f, G->ad_lost_stand1);
	// if (self.state != ad_LOST_STATE_GUARD) self.state = ad_LOST_STATE_STAND;
	if (E (G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// ad_lost_flymode();    // allow velocity updates
	qc::ad_lost_flymode (game::self ());
	// ad_lost_update(ad_LOST_IDLE);  // Update skin + velocity
	qc::ad_lost_update (game::self (), G->cVR_OffHand);
	// ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_lostsoul.qc:257
void ad_lost_guard1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_guard1);
	// void() ad_lost_guard1 = { self.state = ad_LOST_STATE_GUARD; ad_lost_stand1(); };
	game::self ().set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_lost_stand1 ();
}

// ad/ad_mon_lostsoul.qc:259
void ad_lost_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_walk1);
	// void() ad_lost_walk1 = [ $idle1, ad_lost_walk1 ] {
	game::self ().state (0.0f, G->ad_lost_walk1);
	// self.state = ad_LOST_STATE_WALK;
	game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_lost_stepmode();   // back to discreet step mode
	qc::ad_lost_stepmode (game::self ());
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update (game::self (), G->cVR_OffHand);
	// ad_ai_walk(8);
	qc::ad_ai_walk (8.0f);
	// };
}

// ad/ad_mon_lostsoul.qc:265
void ad_lost_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_run1);
	// void() ad_lost_run1 = [ $idle1, ad_lost_run1 ] {
	game::self ().state (0.0f, G->ad_lost_run1);
	// self.state = ad_LOST_STATE_RUN;
	game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
	// ad_lost_stepmode();   // back to discreet step mode
	qc::ad_lost_stepmode (game::self ());
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update (game::self (), G->cVR_OffHand);
	// ad_ai_run(8);
	qc::ad_ai_run (8.0f);
	// };
}

// ad/ad_mon_lostsoul.qc:276
void ad_lost_charge_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge_touch);
	int t0;
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.think = self.ad_th_run;
	game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = QI (E (G->self)->ad_classtype != E (G->other)->ad_classtype);
	if (QF (t0) && E (G->other)->takedamage)
	{
		// ad_T_Damage (other, self, self, ad_DAMAGE_LOSTCHARGE, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, G->self, G->MOVETYPE_BOUNCE_, G->TRUE_);
		// ad_spawn_touchblood (self, other, ad_DAMAGE_LOSTCHARGE*3);
		qc::ad_spawn_touchblood (G->self, G->other, 30.0f);
		// if (other.flags & ad_FL_CLIENT) {
		if ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.ad_lostsearch = ad_FALSE;
			game::self ().set (&qfields::ad_lostsearch, 0.0f);
			// makevectors (self.angles);
			bi::makevectors (E (G->self)->angles);
			// other.velocity = other.velocity + (v_forward * 200 + '0 0 50');
			G->other.set (&qfields::velocity,
			              E (G->other)->velocity + ((G->v_forward * 200.0f) + glm::vec3 (0.0f, 0.0f, 50.0f)));
		}
		// };
	}
}

// ad/ad_mon_lostsoul.qc:298
void ad_lost_charge1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge1);
	glm::vec3 v0;
	// sound (self, ad_CHAN_WEAPON, "lostsoul/charge.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::lostsoul_charge_wav, 1.0f, G->TRUE_);
	// self.count = 0;    // reset start of animation block
	self.set (&qfields::count, 0.0f);
	// ad_lost_flymode();    // allow velocity updates
	qc::ad_lost_flymode (self);
	// ad_lost_update(ad_LOST_CHARGE); // Update skin
	qc::ad_lost_update (self, G->AID_PLASMA_);
	// if (ad_skill < ad_SKILL_HARD) self.ad_lostsearch = ad_FALSE;
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::ad_lostsearch, 0.0f);
	}
	// self.cnt = 0;         // reset speed updates
	self.set (&qfields::cnt, 0.0f);
	// self.ad_attack_speed = ad_SPEED_LOSTSTART;   // Initial speed
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_);
	// self.pos1 = ad_SUB_orgEnemyTarget() + '0 0 12'; // Aim towards head
	v0 = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	self.set (&qfields::pos1, v0);
	// self.pos2 = normalize(self.pos1 - self.origin); // Vector direction
	self.set (&qfields::pos2, qbi::normalize (self->pos1 - self->origin));
	// self.touch = ad_lost_charge_touch;     // Damage/end function
	self.set (&qfields::touch, G->ad_lost_charge_touch);
	// self.velocity = self.pos2 * self.ad_attack_speed; // Launch body missile!
	v0 = self->pos2 * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.angles = vectoangles(self.velocity);  // Turn straight away
	bi::vectoangles (self->velocity);
	QSETV3 (self, fld::angles_x, 575861, QV (OFS_RETURN));
	// self.think = self.ad_th_charge;
	self.set (&qfields::think, self->ad_th_charge);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_lostsoul.qc:322
void ad_lost_charge2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_charge2);
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_lost_update(ad_LOST_CHARGE);
	qc::ad_lost_update (self, G->AID_PLASMA_);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.cnt = self.cnt + 1;      // speed updates
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if (self.cnt > 12) self.think = self.ad_th_run; // End of charge attack
	if (self->cnt > 12.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
		// };
		return;
	}
	// if (self.ad_attack_speed < ad_SPEED_LOSTMAX)
	if (self->ad_attack_speed < G->ad_DEF_GRAVITY)
	{
		// self.ad_attack_speed = self.ad_attack_speed + ad_SPEED_LOSTCHARGE;
		self.set (&qfields::ad_attack_speed, self->ad_attack_speed + G->MG3_BASE_HEALTH_);
	}
	// self.velocity = self.pos2 * self.ad_attack_speed;
	v0 = self->pos2 * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.think = self.ad_th_charge;
	self.set (&qfields::think, self->ad_th_charge);
	// };
}

// ad/ad_mon_lostsoul.qc:343
void ad_lost_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_bite);
	float ad_ldmg, t0;
	int ad_enemy_targ;
	// ad_enemy_targ = ad_SUB_entEnemyTarget();
	ad_enemy_targ = qc::ad_SUB_entEnemyTarget (game::self ()).ofs ();
	// if (!ad_enemy_targ) return;
	if (!ad_enemy_targ)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);       // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);     // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEELOSTSOUL,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (575924, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (ad_enemy_targ.takedamage < 1) return;
	if (E (ad_enemy_targ)->takedamage < 1.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "lostsoul/bite.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::lostsoul_bite_wav, 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = qbi::random ();
	t0 = t0 + qbi::random ();
	t0 = t0 + qbi::random ();
	ad_ldmg = t0 * 3.0f;
	// ad_T_Damage (ad_enemy_targ, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (ad_enemy_targ), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_spawn_touchblood (self, ad_enemy_targ, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (ad_enemy_targ), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_lostsoul.qc:374
void ad_lost_melee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_melee2);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_lost_update(ad_LOST_MELEE); // Update skin
	qc::ad_lost_update (game::self (), G->FL_CLIENT_);
	// self.cnt = self.cnt + 1; // Next frame
	game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
	// if (self.cnt == 3) ad_lost_bite();
	if (E (G->self)->cnt == 3.0f)
	{
		qc::ad_lost_bite ();
	}
	// if (self.cnt >= 5) {
	if (E (G->self)->cnt >= 5.0f)
	{
		// self.think = self.ad_th_run;
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
		// else self.think = ad_lost_melee2;
	}
	else
	{
		game::self ().set (&qfields::think, G->ad_lost_melee2);
		// self.nextthink = time + 0.1;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_lostsoul.qc:398
void ad_lost_melee1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_melee1);
	// self.count = 0;    // reset start of animation block
	self.set (&qfields::count, 0.0f);
	// self.cnt = 0;    // Reset bite frame counter
	self.set (&qfields::cnt, 0.0f);
	// ad_lost_flymode();    // stay in flymode just in case collison probs
	qc::ad_lost_flymode (self);
	// ad_lost_update(ad_LOST_MELEE); // Update skin
	qc::ad_lost_update (self, G->FL_CLIENT_);
	// self.think = ad_lost_melee2;
	self.set (&qfields::think, G->ad_lost_melee2);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_lostsoul.qc:411
void ad_lost_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_growangle);
	float t0;
	// void() ad_lost_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF (self, fld::angles_y, 576005, t0);
}

// ad/ad_mon_lostsoul.qc:412
void ad_lost_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow1);
	// void() ad_lost_grow1 = [ $grow1, ad_lost_grow2 ] {};
	game::self ().state (66.0f, G->ad_lost_grow2);
}

// ad/ad_mon_lostsoul.qc:413
void ad_lost_grow2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow2);
	// void() ad_lost_grow2 = [ $grow2, ad_lost_grow3 ] {ad_lost_growangle();};
	self.state (67.0f, G->ad_lost_grow3);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:414
void ad_lost_grow3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow3);
	// void() ad_lost_grow3 = [ $grow3, ad_lost_grow4 ] {ad_lost_growangle();};
	self.state (68.0f, G->ad_lost_grow4);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:415
void ad_lost_grow4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow4);
	// void() ad_lost_grow4 = [ $grow4, ad_lost_grow5 ] {ad_lost_growangle();};
	self.state (69.0f, G->ad_lost_grow5);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:416
void ad_lost_grow5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow5);
	// void() ad_lost_grow5 = [ $grow5, ad_lost_grow6 ] {ad_lost_growangle();};
	self.state (70.0f, G->ad_lost_grow6);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:417
void ad_lost_grow6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow6);
	// void() ad_lost_grow6 = [ $grow6, ad_lost_grow7 ] {ad_lost_growangle();};
	self.state (71.0f, G->ad_lost_grow7);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:418
void ad_lost_grow7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow7);
	// void() ad_lost_grow7 = [ $grow7, ad_lost_grow8 ] {ad_lost_growangle();};
	self.state (72.0f, G->ad_lost_grow8);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:419
void ad_lost_grow8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow8);
	// void() ad_lost_grow8 = [ $grow8, ad_lost_grow9 ] {ad_lost_growangle();};
	self.state (73.0f, G->ad_lost_grow9);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:420
void ad_lost_grow9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow9);
	// void() ad_lost_grow9 = [ $grow9, ad_lost_grow10] {ad_lost_growangle();};
	self.state (74.0f, G->ad_lost_grow10);
	qc::ad_lost_growangle (self);
}

// ad/ad_mon_lostsoul.qc:421
void ad_lost_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow10);
	const Ent self = game::self ();
	float t0;
	// void() ad_lost_grow10= [ $grow10, ad_lost_run1 ] {
	self.state (75.0f, G->ad_lost_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed (G->self, G->self);
		// };
		return;
	}
	// self.state = ad_LOST_STATE_RUN;
	self.set (&qfields::state, G->AID_LAVA_NAILS_);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update (self, G->cVR_OffHand);
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF (G->self, fld::angles_y, 576055, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// self.ad_th_stand = ad_lost_stand1;
	self.set (&qfields::ad_th_stand, G->ad_lost_stand1);
	// self.ad_th_altstand = ad_lost_guard1;
	self.set (&qfields::ad_th_altstand, G->ad_lost_guard1);
	// self.ad_th_walk = ad_lost_walk1;
	self.set (&qfields::ad_th_walk, G->ad_lost_walk1);
	// self.ad_th_run = ad_lost_run1;
	self.set (&qfields::ad_th_run, G->ad_lost_run1);
	// self.ad_th_melee = ad_lost_melee1;
	self.set (&qfields::ad_th_melee, G->ad_lost_melee1);
	// self.ad_th_missile = ad_lost_charge1;
	self.set (&qfields::ad_th_missile, G->ad_lost_charge1);
	// self.ad_th_charge = ad_lost_charge2;
	self.set (&qfields::ad_th_charge, G->ad_lost_charge2);
	// if (self.health > 0 && self.enemy) {
	if ((self->health > 0.0f) && self->enemy.bits ())
	{
		// ad_ai_face();
		qc::ad_ai_face (self);
		// self.think = self.ad_th_missile;
		self.set (&qfields::think, self->ad_th_missile);
	}
	// };
}

// ad/ad_mon_lostsoul.qc:457
void ad_lost_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_grow);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound (self);
	// ad_lost_stepmode();
	qc::ad_lost_stepmode (self);
	// ad_lost_grow1();
	qc::ad_lost_grow1 ();
	// };
}

// ad/ad_mon_lostsoul.qc:471
void ad_lost_inpain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_inpain);
	// ad_lost_update(self.ad_attack_rage);
	qc::ad_lost_update (self, self->ad_attack_rage);
	// self.ad_inpain = self.ad_inpain + 1;
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
	// if (self.ad_inpain >= 5) self.think = self.ad_th_run;
	if (self->ad_inpain >= 5.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
		// else self.think = ad_lost_inpain;
	}
	else
	{
		self.set (&qfields::think, G->ad_lost_inpain);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_lostsoul.qc:484
void ad_lost_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.state != ad_LOST_STATE_PAIN) {
	if (self->state != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// ad_lost_stepmode();
		qc::ad_lost_stepmode (self);
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// if (ad_infront(ad_attacker)) self.ad_attack_rage = ad_LOST_PAINB; // Hit from infront
	t0 = qc::ad_infront (self, ad_attacker) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_attack_rage, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// else self.ad_attack_rage = ad_LOST_PAINF;      // Hit from behind
	}
	else
	{
		self.set (&qfields::ad_attack_rage, G->MOVETYPE_BOUNCE_);
		// self.state = ad_LOST_STATE_PAIN;
	}
	self.set (&qfields::state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_inpain = self.count = 0;
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_inpain, 0.0f);
	// ad_lost_inpain();
	qc::ad_lost_inpain (self);
	// };
}

// ad/ad_mon_lostsoul.qc:506
void ad_lost_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_die1);
	// void() ad_lost_die1 = [ $pain1, ad_lost_die2 ] {};
	game::self ().state (54.0f, G->ad_lost_die2);
}

// ad/ad_mon_lostsoul.qc:507
void ad_lost_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_die2);
	float t0;
	// void() ad_lost_die2 = [ $pain2, ad_lost_die2 ] {
	game::self ().state (55.0f, G->ad_lost_die2);
	// ad_T_RadiusDamage (self, self, ad_DAMAGE_LOSTSOUL, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, G->IID_ANTIGRAV_, G->world, G->FL_CLIENT_);
	// if (random() < 0.5) self.lip = ad_EXPLODE_SMALL;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::lip, G->TRUE_);
		// else if (random() < 0.9) self.lip = ad_EXPLODE_MED;
	}
	else
	{
		t0 = qbi::random () < 0.899999976f;
		if (QI (t0))
		{
			game::self ().set (&qfields::lip, G->VR_ATT_DAGGER_);
			// else self.lip = ad_EXPLODE_BIG;
		}
		else
		{
			game::self ().set (&qfields::lip, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_SpawnExplosion(self.lip, self.origin, "lostsoul/death.wav");
		}
	}
	qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, qstr::lostsoul_death_wav);
	// ad_entity_remove(self, 0.1);
	qc::ad_entity_remove (G->self, 0.100000001f);
	// };
}

// ad/ad_mon_lostsoul.qc:520
void ad_lost_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lost_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// self.flags = self.flags | ad_FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->TRUE_));
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// ad_lost_die1();
	qc::ad_lost_die1 ();
	// };
}

// ad/ad_mon_lostsoul.qc:535
void ad_monster_lostsoul ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_lostsoul);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_lostsoul.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_lostsoul_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_idle_sound = "lostsoul/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::lostsoul_idle1_wav);
	// self.ad_idle_sound2 = "lostsoul/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::lostsoul_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound ("lostsoul/charge.wav");  // charge hiss/scream
	bi::precache_sound (qstr::lostsoul_charge_wav);
	// precache_sound ("lostsoul/bite.wav");  // chomp with teeth
	bi::precache_sound (qstr::lostsoul_bite_wav);
	// self.ad_pain_sound = "lostsoul/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::lostsoul_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("lostsoul/death.wav");
	bi::precache_sound (qstr::lostsoul_death_wav);
	// if (self.ad_classtype != ad_CT_CACHELOSTSOUL) ad_setup_lostsoul();
	if (self->ad_classtype != G->ad_CT_CACHELOSTSOUL)
	{
		qc::ad_setup_lostsoul ();
	}
	// };
}

// ad/ad_mon_lostsoul.qc:559
void ad_monster_skullwizminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_skullwizminion);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHELOSTSOUL;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHELOSTSOUL);
	// ad_monster_lostsoul();
	qc::ad_monster_lostsoul ();
	// };
}

// ad/ad_mon_lostsoul.qc:566
void ad_setup_lostsoul ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_lostsoul);
	const Ent self = game::self ();
	int t0;
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// if (self.health < 1) self.health = 30;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 30.0f);
	}
	// self.yaw_speed = 35;   // Really fast at turning
	self.set (&qfields::yaw_speed, 35.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;   // Always go into pain
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;  // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_meleeattack = time + 4; // no rotation at spawn
	self.set (&qfields::ad_meleeattack, G->time + 4.0f);
	// self.mangle = self.angles;  // idle rotate left/right
	self.set (&qfields::mangle, self->angles);
	// self.ad_idlebusy = 0;    // Tilt/turn head animations
	self.set (&qfields::ad_idlebusy, 0.0f);
	// self.ad_idlereverse = ad_FALSE;  // Reverse direction for idle
	self.set (&qfields::ad_idlereverse, 0.0f);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (self->ad_velocityfriction <= 0.0f)
	{
		t0 = QI (qbi::random () * 0.100000001f);
		self.set (&qfields::ad_velocityfriction, 0.800000012f + QF (t0));
	}
	// self.ad_exactskin = rint(random()*5); // Randomize eye glow
	self.set (&qfields::ad_exactskin, qbi::rint (qbi::random () * 5.0f));
	// self.ad_lostenemy = world;    // Setup old enemy
	self.set (&qfields::ad_lostenemy, G->world);
	// self.ad_losttimer = ad_LARGE_TIMER;  // Stop lost timer
	self.set (&qfields::ad_losttimer, G->ad_LARGE_TIMER);
	// self.ad_lostsearch = ad_FALSE;   // Not searching for an enemy
	self.set (&qfields::ad_lostsearch, 0.0f);
	// self.ad_deathstring = " was found by a Lost Soul\n";
	self.set (&qfields::ad_deathstring, qstr::was_found_by_a_lost_soul);
	// self.ad_poisonous = ad_FALSE;
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_LostCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_LostCheckAttack);
	// self.ad_th_pain = ad_lost_pain;
	self.set (&qfields::ad_th_pain, G->ad_lost_pain);
	// self.ad_th_die = ad_lost_die;
	self.set (&qfields::ad_th_die, G->ad_lost_die);
	// if (self.ad_classtype == ad_CT_MINIONLOSTSOUL) {
	if (self->ad_classtype == G->ad_CT_MINIONLOSTSOUL)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_lost_grow;
		self.set (&qfields::ad_th_run, G->ad_lost_grow);
		self.set (&qfields::ad_th_walk, G->ad_lost_grow);
		self.set (&qfields::ad_th_stand, G->ad_lost_grow);
		// self.ad_th_missile = ad_SUB_Null;
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_lost_stand1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_lost_stand1);
		// self.ad_th_altstand = ad_lost_guard1;
		self.set (&qfields::ad_th_altstand, G->ad_lost_guard1);
		// self.ad_th_walk = ad_lost_walk1;
		self.set (&qfields::ad_th_walk, G->ad_lost_walk1);
		// self.ad_th_run = ad_lost_run1;
		self.set (&qfields::ad_th_run, G->ad_lost_run1);
		// self.ad_th_melee = ad_lost_melee1;
		self.set (&qfields::ad_th_melee, G->ad_lost_melee1);
		// self.ad_th_missile = ad_lost_charge1;
		self.set (&qfields::ad_th_missile, G->ad_lost_charge1);
		// self.ad_th_charge = ad_lost_charge2;
		self.set (&qfields::ad_th_charge, G->ad_lost_charge2);
		// self.ad_classtype = ad_CT_MONLOSTSOUL;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONLOSTSOUL);
	// self.ad_classgroup = ad_CG_WIZARD;
	self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_lostsoul.qc:631
void ad_minion_lostsoul (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_lostsoul);
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent (game::self (), ad_minion_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount (G->self, 1.0f);
	// ad_minion = spawn();
	ad_minion = bi::spawn ().ofs ();
	// ad_minion.classname = "monster_lostsoul"; // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_lostsoul);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONLOSTSOUL; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONLOSTSOUL);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.ad_classgroup = ad_CG_WIZARD;   // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// ad_minion.mdl = "progs/mon_lostsoul.mdl";
	Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_lostsoul_mdl);
	// ad_minion.ad_pain_sound = "lostsoul/pain1.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::lostsoul_pain1_wav);
	// ad_minion.ad_idle_sound = "lostsoul/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::lostsoul_idle1_wav);
	// ad_minion.ad_idle_sound2 = "lostsoul/idle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::lostsoul_idle2_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_lostsoul;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_lostsoul);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_lost_update ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_update (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_lost_flymode ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_flymode (game::self ());
	QCPP_DONEG ();
}
void ad_lost_stepmode ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_stepmode (game::self ());
	QCPP_DONEG ();
}
void ad_lost_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_stand1 ();
	QCPP_DONEG ();
}
void ad_lost_guard1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_guard1 ();
	QCPP_DONEG ();
}
void ad_lost_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_walk1 ();
	QCPP_DONEG ();
}
void ad_lost_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_run1 ();
	QCPP_DONEG ();
}
void ad_lost_charge_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_charge_touch ();
	QCPP_DONEG ();
}
void ad_lost_charge1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_charge1 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_charge2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_charge2 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_bite ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_bite ();
	QCPP_DONEG ();
}
void ad_lost_melee2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_melee2 ();
	QCPP_DONEG ();
}
void ad_lost_melee1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_melee1 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_growangle ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_growangle (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow1 ();
	QCPP_DONEG ();
}
void ad_lost_grow2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow2 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow3 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow4 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow5 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow6 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow7 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow8 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow9 (game::self ());
	QCPP_DONEG ();
}
void ad_lost_grow10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow10 ();
	QCPP_DONEG ();
}
void ad_lost_grow ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_grow (game::self ());
	QCPP_DONEG ();
}
void ad_lost_inpain ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_inpain (game::self ());
	QCPP_DONEG ();
}
void ad_lost_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_lost_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_die1 ();
	QCPP_DONEG ();
}
void ad_lost_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_die2 ();
	QCPP_DONEG ();
}
void ad_lost_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_lost_die ();
	QCPP_DONEG ();
}
void ad_monster_lostsoul ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_lostsoul ();
	QCPP_DONEG ();
}
void ad_monster_skullwizminion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_skullwizminion ();
	QCPP_DONEG ();
}
void ad_setup_lostsoul ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_lostsoul ();
	QCPP_DONEG ();
}
void ad_minion_lostsoul ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_lostsoul (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
