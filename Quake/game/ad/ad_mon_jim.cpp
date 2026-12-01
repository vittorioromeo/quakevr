// ad_mon_jim.cpp -- the game code of QuakeC's ad/ad_mon_jim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.t_width < time) {
	if (self->t_width < G->time)
	{
		// self.t_width = time + 0.9;
		self.set (&qfields::t_width, G->time + 0.899999976f);
		// sound (self, ad_CHAN_AUTO, "jim/gunidle2.wav", 0.3, ad_ATTN_WEAPON);
		qc::sound (self, G->cVR_OffHand, qstr::jim_gunidle2_wav, 0.300000012f, G->VR_MELEE_WRIST_SWING_);
	}
	// if (self.ad_idletimer < time) ad_monster_idle_sound();
	if (self->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound (self);
	}
	// if (self.t_length < time) {
	if (self->t_length < G->time)
	{
		// self.t_length = time + 0.2;
		self.set (&qfields::t_length, G->time + 0.200000003f);
		// self.ad_exactskin = self.ad_exactskin + 1;
		self.set (&qfields::ad_exactskin, self->ad_exactskin + 1.0f);
		// if (self.ad_exactskin > 2) self.ad_exactskin = 0;
		if (self->ad_exactskin > 2.0f)
		{
			self.set (&qfields::ad_exactskin, 0.0f);
		}
		// self.skin = self.ad_exactskin;
		self.set (&qfields::skin, self->ad_exactskin);
	}
	// if (self.enemy) {
	if (self->enemy)
	{
		// self.ad_idlebusy = ad_FALSE;
		self.set (&qfields::ad_idlebusy, 0.0f);
		// if (ad_fstate == ad_JS_IDLE) {
		if (ad_fstate == G->cVR_OffHand)
		{
			// if (self.origin_z > self.oldorigin_z) ad_fstate = ad_JS_UP;
			if (self->origin.z > self->oldorigin.z)
			{
				ad_fstate = G->FL_CLIENT_;
				// else if (self.origin_z < self.oldorigin_z) ad_fstate = ad_JS_DOWN;
			}
			else if (self->origin.z < self->oldorigin.z)
			{
				ad_fstate = G->AID_PLASMA_;
			}
			// else {
			// if (self.count == 0 && self.ad_idlereverse) {
		}
	}
	else
	{
		t1 = QI (self->ad_idlereverse);
		if ((self->count == 0.0f) && QF (t1))
		{
			// if (self.ad_idlebusy == ad_JS_TURNLEFT || self.ad_idlebusy == ad_JS_TURNRIGHT) {
			t0 = self->ad_idlebusy == G->AID_LAVA_NAILS_;
			if (!QI (t0))
			{
				t1 = QI (self->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_);
			}
			if (t0 || QF (t1))
			{
				// self.ad_idlebusy = ad_JS_IDLE;
				self.set (&qfields::ad_idlebusy, 0.0f);
				// self.ad_idlereverse = ad_FALSE;
				self.set (&qfields::ad_idlereverse, 0.0f);
				// self.waitmin = time + 2 + random() * 4;
				t0 = G->time + 2.0f;
				t1 = QI (qbi::random () * 4.0f);
				t0 = t0 + QF (t1);
				t1 = QCPP_ADDRESS (self, fld::waitmin, 574291);
				QCPP_STOREP (t1, QI (t0));
			}
			// else if (self.count == ad_JS_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			t0 = self->count == 5.0f;
			if (QI (t0))
			{
				t1 = QI (!self->ad_idlereverse);
			}
			if (t0 && QF (t1))
			{
				// if (self.ad_idlebusy == ad_JS_IDLE && self.waitmin < time) {
				t0 = self->ad_idlebusy == G->cVR_OffHand;
				if (QI (t0))
				{
					t1 = QI (self->waitmin < G->time);
				}
				if (t0 && QF (t1))
				{
					// if (self.velocity_x == 0 && self.velocity_y == 0) {
					t0 = self->velocity.x == 0.0f;
					if (QI (t0))
					{
						t1 = QI (self->velocity.y == 0.0f);
					}
					if (t0 && QF (t1))
					{
						// if (self.ad_idletimer < time) ad_monster_idle_sound();
						if (self->ad_idletimer < G->time)
						{
							qc::ad_monster_idle_sound (self);
						}
						// self.lip = random();
						self.set (&qfields::lip, qbi::random ());
						// if (self.lip < 0.3) self.ad_idlebusy = ad_JS_TURNLEFT;
						if (self->lip < 0.300000012f)
						{
							self.set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
							// else if (self.lip < 0.6) self.ad_idlebusy = ad_JS_TURNRIGHT;
						}
						else if (self->lip < 0.600000024f)
						{
							self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// else if (self.lip < 0.8) self.ad_idlebusy = ad_JS_IDLE2;
						}
						else if (self->lip < 0.800000012f)
						{
							self.set (&qfields::ad_idlebusy, G->TRUE_);
							// else self.ad_idlebusy = ad_JS_IDLE3;
						}
						else
						{
							self.set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
							// else if (self.ad_idlebusy == ad_JS_IDLE2 || self.ad_idlebusy == ad_JS_IDLE3) {
						}
					}
				}
				else
				{
					t0 = self->ad_idlebusy == G->TRUE_;
					if (!QI (t0))
					{
						t1 = QI (self->ad_idlebusy == G->VR_ATT_DAGGER_);
					}
					if (t0 || QF (t1))
					{
						// self.ad_idlebusy = ad_JS_IDLE;
						self.set (&qfields::ad_idlebusy, 0.0f);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI (qbi::random () * 4.0f);
						t0 = t0 + QF (t1);
						t1 = QCPP_ADDRESS (self, fld::waitmin, 574356);
						QCPP_STOREP (t1, QI (t0));
						// else if (self.ad_idlebusy == ad_JS_TURNLEFT) {
					}
					else if (self->ad_idlebusy == G->AID_LAVA_NAILS_)
					{
						// self.ad_idlebusy = ad_JS_IDLELEFT;
						self.set (&qfields::ad_idlebusy, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI (qbi::random () * 4.0f);
						t0 = t0 + QF (t1);
						t1 = QCPP_ADDRESS (self, fld::waitmin, 574368);
						QCPP_STOREP (t1, QI (t0));
						// else if (self.ad_idlebusy == ad_JS_TURNRIGHT) {
					}
					else if (self->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_)
					{
						// self.ad_idlebusy = ad_JS_IDLERIGHT;
						self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI (qbi::random () * 4.0f);
						t0 = t0 + QF (t1);
						t1 = QCPP_ADDRESS (self, fld::waitmin, 574380);
						QCPP_STOREP (t1, QI (t0));
						// else if (self.ad_idlebusy == ad_JS_IDLELEFT) {
					}
					else if (self->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// if (self.waitmin < time && random() < 0.5) {
						t0 = self->waitmin < G->time;
						if (QI (t0))
						{
							t1 = QI (qbi::random () < 0.5f);
						}
						if (t0 && QF (t1))
						{
							// self.ad_idlebusy = ad_JS_TURNLEFT;
							self.set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
							// self.ad_idlereverse = ad_TRUE;
							self.set (&qfields::ad_idlereverse, G->TRUE_);
						}
						// else if (self.ad_idlebusy == ad_JS_IDLERIGHT) {
					}
					else if (self->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
					{
						// if (self.waitmin < time && random() < 0.5) {
						t0 = self->waitmin < G->time;
						if (QI (t0))
						{
							t1 = QI (qbi::random () < 0.5f);
						}
						if (t0 && QF (t1))
						{
							// self.ad_idlebusy = ad_JS_TURNRIGHT;
							self.set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// self.ad_idlereverse = ad_TRUE;
							self.set (&qfields::ad_idlereverse, G->TRUE_);
						}
						// if (self.velocity_x == 0 && self.velocity_y == 0) {
					}
				}
			}
		}
		t0 = self->velocity.x == 0.0f;
		if (QI (t0))
		{
			t1 = QI (self->velocity.y == 0.0f);
		}
		if (t0 && QF (t1))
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
				QSETF (self, fld::velocity_z, 574435, 2.0f * self->lip);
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
				t1 = QI (self->velocity.x < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (self, fld::velocity, 574450, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = self->velocity.y > -5.0f;
			if (QI (t0))
			{
				t1 = QI (self->velocity.y < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (self, fld::velocity_y, 574459, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = self->velocity.z > -5.0f;
			if (QI (t0))
			{
				t1 = QI (self->velocity.z < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (self, fld::velocity_z, 574468, 0.0f);
			}
			// self.ad_attack_finished = time + 0.5;
			self.set (&qfields::ad_attack_finished, G->time + 0.5f);
			// if (self.ad_idlereverse) self.count = self.count - 1;
		}
	}
	if (self->ad_idlereverse != 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		// else self.count = self.count + 1;
	}
	else
	{
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count >= ad_JS_ANIMBLOCK) self.count = 0;
	}
	if (self->count >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::count, 0.0f);
	}
	// if (self.count < 0) self.count = ad_JS_ANIMBLOCK-1;
	if (self->count < 0.0f)
	{
		self.set (&qfields::count, 5.0f);
	}
	// if (self.ad_idlebusy > 0) ad_fstate = self.ad_idlebusy;
	if (self->ad_idlebusy > 0.0f)
	{
		ad_fstate = self->ad_idlebusy;
	}
	// self.frame = ad_fstate * ad_JS_ANIMBLOCK + self.count;
	t0 = (ad_fstate * G->QVR_HS_RIGHT_HIP_HOLSTER_) + self->count;
	self.set (&qfields::frame, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_jim.qc:180
void ad_jim_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_stand1);
	// void() ad_jim_stand1 =[ $idle1, ad_jim_stand1 ] {
	game::self ().state (0.0f, G->ad_jim_stand1);
	// self.solid = ad_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// ad_jim_update(ad_JS_IDLE); ad_ai_stand();
	qc::ad_jim_update (game::self (), G->cVR_OffHand);
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_jim.qc:186
void ad_jim_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_walk1);
	// void() ad_jim_walk1 =[ $idle1, ad_jim_walk1 ] {
	game::self ().state (0.0f, G->ad_jim_walk1);
	// self.solid = ad_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_jim_update(ad_JS_IDLE); ad_ai_walk(8);
	qc::ad_jim_update (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
	// };
}

// ad/ad_mon_jim.qc:193
void ad_jim_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_run1);
	// void() ad_jim_run1 =[ $idle1, ad_jim_run1 ] {
	game::self ().state (0.0f, G->ad_jim_run1);
	// self.solid = ad_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update (game::self (), G->cVR_OffHand);
	// ad_ai_run(16);
	qc::ad_ai_run (16.0f);
	// if (self.ad_movespeed != 0) ad_ai_face();
	if (E (G->self)->ad_movespeed != 0.0f)
	{
		qc::ad_ai_face (game::self ());
	}
	// };
}

// ad/ad_mon_jim.qc:207
void ad_jim_laser (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_laser);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_jim_laser, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_jim_laser, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 12', ad_FALSE) ) return;
	I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
	t0 = qc::ad_visxray (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 12.0f), G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_JIMPROJ + (ad_skill * ad_SPEED_JIMPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_jim.qc:237
void ad_jim_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_rocket);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_jim_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_jim_rocket, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 -12', ad_FALSE) ) return;
	I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
	t0 = qc::ad_visxray (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, -12.0f), G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "jim/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::jim_rocket_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget (self) - glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_JIMPROJ + (ad_skill * ad_SPEED_JIMPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_JIM2, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_JIM2, self->ad_attack_speed);
	// };
}

// ad/ad_mon_jim.qc:265
void ad_jim_vel (Ent self, float ad_vspeed)
{
	const FnFrame frame (fnum::ad_jim_vel);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// if (self.ad_movespeed == 0)
	if (self->ad_movespeed == 0.0f)
	{
		// self.velocity = self.ad_attack_track * ad_vspeed;
		self.set (&qfields::velocity, self->ad_attack_track * ad_vspeed);
	}
	// };
}

// ad/ad_mon_jim.qc:276
void ad_jim_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_attack);
	int t0;
	glm::vec3 v0;
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_movespeed == 0) self.movetype = ad_MOVETYPE_FLY;
	if (self->ad_movespeed == 0.0f)
	{
		self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = v_up * (50 + random() * 100);
	t0 = QI (qbi::random () * 100.0f);
	v0 = G->v_up * (50.0f + QF (t0));
	self.set (&qfields::pos1, v0);
	// self.pos2 = v_right * (ad_crandom() * 200);
	t0 = QI (qc::ad_crandom () * 200.0f);
	v0 = G->v_right * QF (t0);
	self.set (&qfields::pos2, v0);
	// self.ad_pos3 = v_forward * (random() * 100);
	t0 = QI (qbi::random () * 100.0f);
	v0 = G->v_forward * QF (t0);
	self.set (&qfields::ad_pos3, v0);
	// self.ad_attack_track = self.pos1 + self.pos2 + self.ad_pos3;
	v0 = self->pos1 + self->pos2;
	self.set (&qfields::ad_attack_track, v0 + self->ad_pos3);
	// traceline(self.origin, self.origin+self.ad_attack_track, ad_FALSE, self);
	bi::traceline (self->origin, self->origin + self->ad_attack_track, G->cVR_OffHand, self);
	// };
}

// ad/ad_mon_jim.qc:294
void ad_jim_fire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire1);
	// void() ad_jim_fire1 =[ $idle1, ad_jim_fire2 ] {ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_fire2);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (self.ad_classtype == ad_CT_MONJIM)
	if (self->ad_classtype == G->ad_CT_MONJIM)
	{
		// sound (self, ad_CHAN_WEAPON, "jim/laser_load.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::jim_laser_load_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "jim/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::jim_rocket_load_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_jim.qc:299
void ad_jim_fire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire2);
	// void() ad_jim_fire2 =[ $idle1, ad_jim_fire3 ] {ad_jim_update(ad_JS_IDLE);ad_jim_attack();
	self.state (0.0f, G->ad_jim_fire3);
	qc::ad_jim_update (self, G->cVR_OffHand);
	qc::ad_jim_attack (self);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.4);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 0.400000006f);
		// };
		return;
	}
	// else ad_jim_vel(1.5);
	qc::ad_jim_vel (self, 1.5f);
	// };
}

// ad/ad_mon_jim.qc:303
void ad_jim_fire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire3);
	// void() ad_jim_fire3 =[ $idle1, ad_jim_fire4 ] {
	self.state (0.0f, G->ad_jim_fire4);
	// ad_jim_update(ad_JS_IDLE); if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.6);};
	qc::ad_jim_update (self, G->cVR_OffHand);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 0.600000024f);
	}
}

// ad/ad_mon_jim.qc:305
void ad_jim_fire4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire4);
	// void() ad_jim_fire4 =[ $idle1, ad_jim_fire5 ] { ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_fire5);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.8);};
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 0.800000012f);
	}
}

// ad/ad_mon_jim.qc:307
void ad_jim_fire5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire5);
	// void() ad_jim_fire5 =[ $idle1, ad_jim_fire6 ] {ad_jim_update(ad_JS_IDLE);ad_jim_vel(1.0);};
	self.state (0.0f, G->ad_jim_fire6);
	qc::ad_jim_update (self, G->cVR_OffHand);
	qc::ad_jim_vel (self, 1.0f);
}

// ad/ad_mon_jim.qc:308
void ad_jim_fire6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire6);
	// void() ad_jim_fire6 =[ $idle1, ad_jim_fire7 ] {
	self.state (0.0f, G->ad_jim_fire7);
	// ad_jim_update(ad_JS_IDLE); if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.2);
	qc::ad_jim_update (self, G->cVR_OffHand);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 1.20000005f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM) ad_jim_laser();
	if (self->ad_classtype == G->ad_CT_MONJIM)
	{
		qc::ad_jim_laser (self);
		// };
		return;
	}
	// else ad_jim_rocket();
	qc::ad_jim_rocket (self);
	// };
}

// ad/ad_mon_jim.qc:313
void ad_jim_fire7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire7);
	// void() ad_jim_fire7 =[ $idle1, ad_jim_fire8 ] {ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_fire8);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.4);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 1.39999998f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM) ad_jim_laser();
	if (self->ad_classtype == G->ad_CT_MONJIM)
	{
		qc::ad_jim_laser (self);
	}
	// };
}

// ad/ad_mon_jim.qc:317
void ad_jim_fire8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire8);
	// void() ad_jim_fire8 =[ $idle1, ad_jim_fire9 ] {ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_fire9);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.3);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 1.29999995f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM && ad_skill >= ad_SKILL_NORMAL) ad_jim_laser();
	if ((self->ad_classtype == G->ad_CT_MONJIM) && (G->ad_skill >= G->TRUE_))
	{
		qc::ad_jim_laser (self);
	}
	// };
}

// ad/ad_mon_jim.qc:321
void ad_jim_fire9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire9);
	// void() ad_jim_fire9 =[ $idle1, ad_jim_fire10] {ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_fire10);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.1);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel (self, 1.10000002f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM && ad_skill >= ad_SKILL_HARD) ad_jim_laser();
	if ((self->ad_classtype == G->ad_CT_MONJIM) && (G->ad_skill >= G->VR_ATT_DAGGER_))
	{
		qc::ad_jim_laser (self);
	}
	// };
}

// ad/ad_mon_jim.qc:325
void ad_jim_fire10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire10);
	// void() ad_jim_fire10 =[ $idle1, ad_jim_fire11]{ad_jim_update(ad_JS_IDLE);ad_jim_vel(0.5);};
	self.state (0.0f, G->ad_jim_fire11);
	qc::ad_jim_update (self, G->cVR_OffHand);
	qc::ad_jim_vel (self, 0.5f);
}

// ad/ad_mon_jim.qc:326
void ad_jim_fire11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_fire11);
	float t0;
	// void() ad_jim_fire11 =[ $idle1, ad_jim_run1 ] {ad_jim_update(ad_JS_IDLE);
	self.state (0.0f, G->ad_jim_run1);
	qc::ad_jim_update (self, G->cVR_OffHand);
	// if (random() < 0.8) ad_SUB_AttackFinished( 1 + random() );
	t0 = qbi::random () < 0.800000012f;
	if (QI (t0))
	{
		qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
		// };
		return;
	}
	// else ad_SUB_AttackFinished( 1 + random()*0.5 );
	t0 = qbi::random () * 0.5f;
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// };
}

// ad/ad_mon_jim.qc:336
void ad_jim_inpain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_inpain);
	int t0;
	// self.think = ad_jim_inpain;
	self.set (&qfields::think, G->ad_jim_inpain);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_inpain ==  0) {
	if (self->ad_inpain == 0.0f)
	{
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = QI (qbi::random () * 10.0f);
		qc::ad_particle_dust (self, self->origin, 10.0f + QF (t0), 16.0f, G->TRUE_);
		// self.pos1 = '0 0 0';
		self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.pos1_x = random() * self.lefty; // Pitch away from dmg
		F (OFS_RETURN) = qbi::random ();
		QSETF (self, fld::pos1, 574852, F (OFS_RETURN) * self->lefty);
		// self.pos1_z = ad_crandom() * -10;   // Roll left / right
		t0 = QI (qc::ad_crandom () * -10.0f);
		QSETF (self, fld::pos1_z, 574856, QF (t0));
		// else if (self.ad_inpain >= 5) {
	}
	else if (self->ad_inpain >= 5.0f)
	{
		// self.angles_x = self.angles_z = 0;
		QSETF (self, fld::angles_z, 574862, 0.0f);
		QSETF (self, fld::angles_x, 574864, 0.0f);
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
		// else {
		// self.pos1 = self.pos1 * 1.2;
	}
	else
	{
		self.set (&qfields::pos1, self->pos1 * 1.20000005f);
		// self.angles = self.angles + self.pos1;
		QSETV3 (self, fld::angles_x, 574877, self->angles + self->pos1);
		// ad_jim_update(ad_JS_PAIN);
	}
	qc::ad_jim_update (self, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_inpain = self.ad_inpain + 1;
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
	// };
}

// ad/ad_mon_jim.qc:369
void ad_jim_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_pain);
	int t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
		// self.ad_inpain = 0;
	}
	self.set (&qfields::ad_inpain, 0.0f);
	// if (ad_infront(ad_attacker)) self.lefty = 10; // Hit from infront
	t0 = QI (qc::ad_infront (self, ad_attacker) != 0.0f);
	if (t0)
	{
		self.set (&qfields::lefty, 10.0f);
		// else self.lefty = -10;     // Hit from behind
	}
	else
	{
		self.set (&qfields::lefty, -10.0f);
		// ad_jim_inpain();
	}
	qc::ad_jim_inpain (self);
	// };
}

// ad/ad_mon_jim.qc:397
void ad_jim_dying1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_dying1);
	float t0;
	// self.frame = ad_JS_DYING + self.cnt;
	self.set (&qfields::frame, G->MOVETYPE_BOUNCE_ + self->cnt);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward * 300) + (v_up * -30);
	self.set (&qfields::velocity, (G->v_forward * 300.0f) + (G->v_up * -30.0f));
	// if (self.lefty == 1) self.angles_y = (self.angles_y + 10);
	if (self->lefty == 1.0f)
	{
		QSETF (self, fld::angles_y, 574944, self->angles.y + 10.0f);
		// else self.angles_y = (self.angles_y - 10);
	}
	else
	{
		QSETF (self, fld::angles_y, 574949, self->angles.y - 10.0f);
		// if (random() < 0.3) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	}
	t0 = qbi::random () < 0.300000012f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	}
	// self.think = ad_jim_dying1;
	self.set (&qfields::think, G->ad_jim_dying1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.cnt > 3) {
	if (self->cnt > 3.0f)
	{
		// self.think = ad_jim_dying2; // Next function
		self.set (&qfields::think, G->ad_jim_dying2);
		// self.waitmin = time + 1; // Setup timer for next part
		self.set (&qfields::waitmin, G->time + 1.0f);
		// self.cnt = 0;     // Reset death animation
		self.set (&qfields::cnt, 0.0f);
	}
	// };
}

// ad/ad_mon_jim.qc:427
void ad_jim_dying2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_dying2);
	float t0;
	glm::vec3 v0;
	// self.frame = ad_JS_DYING + self.cnt;
	self.set (&qfields::frame, G->MOVETYPE_BOUNCE_ + self->cnt);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if (self.cnt > 5) self.cnt = 0;
	if (self->cnt > 5.0f)
	{
		self.set (&qfields::cnt, 0.0f);
	}
	// if (random() > 0.7) ad_SpawnExplosion(ad_EXPLODE_MED, self.origin, "jim/explode_minor.wav");
	t0 = qbi::random () > 0.699999988f;
	if (QI (t0))
	{
		qc::ad_SpawnExplosion (G->VR_ATT_DAGGER_, self->origin, qstr::jim_explode_minor_wav);
		// else if (random() < 0.3) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	}
	else
	{
		t0 = qbi::random () < 0.300000012f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
		}
		// makevectors(self.angles);
	}
	bi::makevectors (self->angles);
	// self.solid = ad_SOLID_BBOX; // Collision + touch
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.velocity = (self.velocity * 0.2) + ((v_forward * 100) * 0.8);
	self.set (&qfields::velocity, (self->velocity * 0.200000003f) + ((G->v_forward * 100.0f) * 0.800000012f));
	// self.velocity = normalize(self.velocity) * 300;
	v0 = qbi::normalize (self->velocity) * 300.0f;
	self.set (&qfields::velocity, v0);
	// self.velocity_z = self.velocity_z - 200;
	QSETF (self, fld::velocity_z, 575022, self->velocity.z - 200.0f);
	// if (self.lefty == 1) self.angles_y = (self.angles_y + 10);
	if (self->lefty == 1.0f)
	{
		QSETF (self, fld::angles_y, 575029, self->angles.y + 10.0f);
		// else self.angles_y = (self.angles_y - 10);
	}
	else
	{
		QSETF (self, fld::angles_y, 575034, self->angles.y - 10.0f);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.waitmin < time) self.think = ad_jim_is_dead;
	if (self->waitmin < G->time)
	{
		self.set (&qfields::think, G->ad_jim_is_dead);
		// };
		return;
	}
	// else self.think = ad_jim_dying2;
	self.set (&qfields::think, G->ad_jim_dying2);
	// };
}

// ad/ad_mon_jim.qc:456
void ad_jim_is_dead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_is_dead);
	int t0;
	// self.think = self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	self.set (&qfields::think, G->ad_SUB_Null);
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI (qbi::random () * 10.0f);
	qc::ad_particle_dust (self, self->origin, 10.0f + QF (t0), 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "jim/explode_major.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->origin, qstr::jim_explode_major_wav);
	// ad_entity_hide(self);
	qc::ad_entity_hide (self);
	// };
}

// ad/ad_mon_jim.qc:472
void ad_jim_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_jim_die);
	int t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound(self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_FEET, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->AID_LAVA_NAILS_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_EXTRA1, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_EXTRA2, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->AID_PLASMA_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, "jim/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::jim_death1_wav, 1.0f, G->TRUE_);
	// self.solid = ad_SOLID_NOT;   // No world colision
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_FLY; // Free velocity movement
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.touch = ad_jim_is_dead;  // still can touch stuff
	game::self ().set (&qfields::touch, G->ad_jim_is_dead);
	// self.cnt = 0;     // Death frame 0
	game::self ().set (&qfields::cnt, 0.0f);
	// self.ad_movespeed = 0;    // Make sure turret mode off
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	// self.avelocity_x = (random() * 50) - 100;
	t0 = QI (qbi::random () * 50.0f);
	QSETF (G->self, fld::avelocity_x, 575133, QF (t0) - 100.0f);
	// self.avelocity_y = (random() * 50) - 100;
	t0 = QI (qbi::random () * 50.0f);
	QSETF (G->self, fld::avelocity_y, 575138, QF (t0) - 100.0f);
	// self.avelocity_z = (random() * 50) - 100;
	t0 = QI (qbi::random () * 50.0f);
	QSETF (G->self, fld::avelocity_z, 575143, QF (t0) - 100.0f);
	// if (random() < 0.5) self.lefty = 1;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::lefty, 1.0f);
		// else self.lefty = 0;
	}
	else
	{
		game::self ().set (&qfields::lefty, 0.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	}
	t0 = QI (qbi::random () * 10.0f);
	qc::ad_particle_dust (game::self (), E (G->self)->origin, 10.0f + QF (t0), 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "jim/explode_minor.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E (G->self)->origin, qstr::jim_explode_minor_wav);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_jim_dying1();
	qc::ad_jim_dying1 (game::self ());
	// };
}

// ad/ad_mon_jim.qc:516
void ad_monster_jim ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_jim);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_JIM_ROCKET) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/mon_jimrock.mdl";
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_mon_jimrock_mdl);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/mon_jim.mdl";
	}
	else if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_mon_jim_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_sound("jim/death1.wav");
	bi::precache_sound (qstr::jim_death1_wav);
	// self.ad_pain_sound = "jim/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::jim_pain1_wav);
	// self.ad_pain_sound2 = "jim/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::jim_pain2_wav);
	// precache_sound(self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound(self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound("jim/explode_minor.wav");
	bi::precache_sound (qstr::jim_explode_minor_wav);
	// precache_sound("jim/explode_major.wav");
	bi::precache_sound (qstr::jim_explode_major_wav);
	// precache_sound("jim/gunidle2.wav");  // Long buzzing sound
	bi::precache_sound (qstr::jim_gunidle2_wav);
	// self.ad_sight_sound = "jim/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::jim_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.oldorigin = self.origin;  // Used for wing angles
	self.set (&qfields::oldorigin, self->origin);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (self->ad_velocityfriction <= 0.0f)
	{
		t0 = qbi::random () * 0.100000001f;
		self.set (&qfields::ad_velocityfriction, 0.800000012f + t0);
	}
	// self.ad_idlebusy = 0;     // Rotate gun idle states
	self.set (&qfields::ad_idlebusy, 0.0f);
	// self.ad_idlereverse = ad_FALSE;   // Reverse direction for idle
	self.set (&qfields::ad_idlereverse, 0.0f);
	// self.ad_attack_offset = '20 0 -10'; // front of laser/rocket
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, -10.0f));
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_JimCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_JimCheckAttack);
	// self.ad_th_stand = ad_jim_stand1;
	self.set (&qfields::ad_th_stand, G->ad_jim_stand1);
	// self.ad_th_walk = ad_jim_walk1;
	self.set (&qfields::ad_th_walk, G->ad_jim_walk1);
	// self.ad_th_run = ad_jim_run1;
	self.set (&qfields::ad_th_run, G->ad_jim_run1);
	// self.ad_th_pain = ad_jim_pain;
	self.set (&qfields::ad_th_pain, G->ad_jim_pain);
	// self.ad_th_die = ad_jim_die;
	self.set (&qfields::ad_th_die, G->ad_jim_die);
	// self.ad_th_missile = ad_jim_fire1;
	self.set (&qfields::ad_th_missile, G->ad_jim_fire1);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_JIM_ROCKET) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_classtype = ad_CT_MONJIMROCKET;
		self.set (&qfields::ad_classtype, G->ad_CT_MONJIMROCKET);
		// if (self.health < 1) self.health = 50;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 50.0f);
		}
		// self.ad_deathstring = " was blown away by Jim\n";
		self.set (&qfields::ad_deathstring, qstr::was_blown_away_by_jim_nl);
		// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
		self.set (&qfields::ad_attack_explosive, G->TRUE_);
		// self.ad_idle_sound = "jim/idle1.wav";
		self.set (&qfields::ad_idle_sound, qstr::jim_idle1_wav);
		// self.ad_idle_sound2 = "jim/idle3.wav";
		self.set (&qfields::ad_idle_sound2, qstr::jim_idle3_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (self->ad_idle_sound2);
		// precache_sound("jim/rocket_load.wav");  // Wind up
		bi::precache_sound (qstr::jim_rocket_load_wav);
		// precache_sound("jim/rocket_fire.wav");  // Fire
		bi::precache_sound (qstr::jim_rocket_fire_wav);
		// precache_sound("jim/rocket_hit.wav");  // Impact
		bi::precache_sound (qstr::jim_rocket_hit_wav);
		// else {
		// self.ad_classtype = ad_CT_MONJIM;
	}
	else
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONJIM);
		// if (self.health < 1) self.health = 100;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 100.0f);
		}
		// self.ad_deathstring = " was cauterized by Jim\n";
		self.set (&qfields::ad_deathstring, qstr::was_cauterized_by_jim_nl);
		// self.ad_idle_sound = "jim/idle1.wav";
		self.set (&qfields::ad_idle_sound, qstr::jim_idle1_wav);
		// self.ad_idle_sound2 = "jim/idle2.wav";
		self.set (&qfields::ad_idle_sound2, qstr::jim_idle2_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (self->ad_idle_sound2);
		// precache_model (ad_MODEL_PROJ_LASER);  // Enforcer laser model
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		// precache_sound("jim/laser_load.wav"); // Wind up
		bi::precache_sound (qstr::jim_laser_load_wav);
		// precache_sound (ad_SOUND_LASER_FIRE);  // Fire
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		// precache_sound (ad_SOUND_LASER_HIT);  // Impact
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
		// ad_monster_start();
	}
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_jim.qc:615
void ad_monster_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_bob);
	// void() ad_monster_bob = { ad_monster_jim(); }
	qc::ad_monster_jim ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_jim_update ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_update (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_jim_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_stand1 ();
	QCPP_DONEG ();
}
void ad_jim_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_walk1 ();
	QCPP_DONEG ();
}
void ad_jim_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_run1 ();
	QCPP_DONEG ();
}
void ad_jim_laser ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_laser (game::self ());
	QCPP_DONEG ();
}
void ad_jim_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_rocket (game::self ());
	QCPP_DONEG ();
}
void ad_jim_vel ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_vel (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_jim_attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_attack (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire1 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire2 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire3 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire4 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire5 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire6 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire7 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire8 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire9 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire10 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_fire11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_fire11 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_inpain ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_inpain (game::self ());
	QCPP_DONEG ();
}
void ad_jim_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_jim_dying1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_dying1 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_dying2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_dying2 (game::self ());
	QCPP_DONEG ();
}
void ad_jim_is_dead ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_is_dead (game::self ());
	QCPP_DONEG ();
}
void ad_jim_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_jim_die ();
	QCPP_DONEG ();
}
void ad_monster_jim ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_jim ();
	QCPP_DONEG ();
}
void ad_monster_bob ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_bob ();
	QCPP_DONEG ();
}
} // namespace qct
