// ad_traps_sawblade.cpp -- the game code of QuakeC's ad/ad_traps_sawblade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_func.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_traps_sawblade.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
constexpr int v_angle = 70;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trap_sawblade_touch = 11422;
constexpr int ad_trap_sawblade_stopthink = 11423;
constexpr int ad_trap_sawblade_stop = 11424;
constexpr int ad_trap_sawblade_use = 11425;
constexpr int ad_trap_sawblade_setup = 11426;
constexpr int ad_trap_sawblade_on = 11427;
constexpr int ad_trap_sawbladey = 11428;
constexpr int ad_trap_sawbladex = 11429;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_traps_sawblade.qc:39
void ad_trap_sawblade_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_touch, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (ad_trigger_check_body(other,ad_DEAD_EXPLODE)) return;
	t0 = qc::ad_trigger_check_body(G->other.ofs (), G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->health < 1.0f || E(G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.state == ad_STATE_ON) {
	if (E(G->self)->state == G->TRUE_)
	{
		// if (self.waitmin > 0) self.ad_attack_finished = time + self.waitmin;
		if (E(G->self)->waitmin > 0.0f)
		{
			game::self ().set (&qfields::ad_attack_finished, G->time + E(G->self)->waitmin);
		}
		// if (self.noise2 !="") sound (self, ad_CHAN_AUTO, self.noise2, 1, 1);
		if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(E(G->self)->noise2.bits ()), 1.0f, 1.0f);
		}
		// else {
		// if (self.height > 0) self.ad_attack_finished = time + self.height;
	}
	else if (E(G->self)->height > 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, G->time + E(G->self)->height);
	}
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->TRUE_);
		// ad_SpawnMeatSpray ( other, other, ad_crandom() * 200);
	}
	t0 = qc::ad_crandom() * 200.0f;
	qc::ad_SpawnMeatSpray(G->other.ofs (), G->other.ofs (), t0);
	// };
}

// ad/ad_traps_sawblade.qc:73
void ad_trap_sawblade_stopthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_stopthink, 3);
	const Ent self = game::self ();
	float ad_remaining, t0, t1;
	glm::vec3 v0;
	// if (self.ad_pain_finished <= time) {
	if (self->ad_pain_finished <= G->time)
	{
		// self.velocity = self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// ad_remaining = (self.ad_pain_finished - time) / self.lip;
	ad_remaining = (self->ad_pain_finished - G->time) / self->lip;
	// if (self.ad_rad_time && self.ad_rad_time <= time) {
	t0 = self->ad_rad_time;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = self->ad_rad_time <= G->time;
	}
	if (t0 && t1)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(self, self.ad_finaldest);
		QBUILTIN(qb::setorigin, G->self, self->ad_finaldest);
		// self.ad_rad_time = 0;
		self.set (&qfields::ad_rad_time, 0.0f);
	}
	// if (ad_CheckZeroVector(self.velocity) == ad_FALSE)
	F(OFS_RETURN) = qc::ad_CheckZeroVector(self->velocity);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.velocity = normalize(self.velocity) * self.speed * ad_remaining;
		QSETV(OFS_RETURN, qbi::normalize(self->velocity));
		v0 = (QV(OFS_RETURN) * self->speed) * ad_remaining;
		self.set (&qfields::velocity, v0);
	}
	// self.avelocity = normalize(self.avelocity) * self.yaw_speed * ad_remaining;
	QSETV(OFS_RETURN, qbi::normalize(self->avelocity));
	v0 = (QV(OFS_RETURN) * self->yaw_speed) * ad_remaining;
	self.set (&qfields::avelocity, v0);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// ad/ad_traps_sawblade.qc:108
void ad_trap_sawblade_stop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_stop, 6);
	float ad_d, ad_timeToPathCorner;
	// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	// self.ad_pain_finished = time + self.lip;
	game::self ().set (&qfields::ad_pain_finished, G->time + E(G->self)->lip);
	// ad_timeToPathCorner = vlen(self.origin-self.ad_finaldest) / self.speed;
	ad_timeToPathCorner = qbi::vlen(E(G->self)->origin - E(G->self)->ad_finaldest) / E(G->self)->speed;
	// if (self.lip * 0.5 > ad_timeToPathCorner ) {
	if ((E(G->self)->lip * 0.5f) > ad_timeToPathCorner)
	{
		// ad_d = ad_mathlib_sqrt( 1 - ( 2 * ad_timeToPathCorner / self.lip ) );
		ad_d = qc::ad_mathlib_sqrt(1.0f - ((2.0f * ad_timeToPathCorner) / E(G->self)->lip));
		// ad_d = self.lip * ( 1 - ad_d );
		ad_d = E(G->self)->lip * (1.0f - ad_d);
		// self.ad_rad_time = time + ad_d;
		game::self ().set (&qfields::ad_rad_time, G->time + ad_d);
	}
	// self.think = ad_trap_sawblade_stopthink;
	game::self ().set (&qfields::think, G->ad_trap_sawblade_stopthink);
	// self.think();
	QCALLD(E(G->self)->think);
	// };
}

// ad/ad_traps_sawblade.qc:136
void ad_trap_sawblade_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_use, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		game::self ().set (&qfields::state, G->TRUE_);
		// ad_func_train_resume();
		qc::ad_func_train_resume();
		// };
		return;
	}
	// self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_trap_sawblade_stop();
	qc::ad_trap_sawblade_stop();
	// };
}

// ad/ad_traps_sawblade.qc:154
void ad_trap_sawblade_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_setup, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 536301);
		QCPP_STOREP(t1, QI(E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	// self.ad_estate_on();     // Switch on entity
	QCALLD(E(G->self)->ad_estate_on);
	// ad_func_train_startcorner();   // Move to first corner
	qc::ad_func_train_startcorner();
	// self.ad_estate_use = ad_trap_sawblade_use;// Switch ON sawblade
	game::self ().set (&qfields::ad_estate_use, G->ad_trap_sawblade_use);
	// self.ad_estate_fire = ad_func_train_next; // Move to next path corner
	game::self ().set (&qfields::ad_estate_fire, G->ad_func_train_next);
	// self.state = ad_STATE_OFF;    // sawblade is OFF, waiting
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.touch = ad_trap_sawblade_touch;
	game::self ().set (&qfields::touch, G->ad_trap_sawblade_touch);
	// if (self.owner && self.spawnflags & ad_SAW_STARTON) {
	t0 = E(G->self)->owner.bits ();
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	}
	if (t0 && QF(t1))
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = self.ad_estate_use;
		game::self ().set (&qfields::think, E(G->self)->ad_estate_use);
	}
	// };
}

// ad/ad_traps_sawblade.qc:179
void ad_trap_sawblade_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawblade_on, 3);
	const Ent self = game::self ();
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;    // Switch on entity
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.solid = ad_SOLID_TRIGGER;    // Keep on cutting!
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NOCLIP;  // Free movement
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel (self, self.mdl);    // Show bmodel/model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins , self.ad_bbmaxs); // Use pre-defined size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_traps_sawblade.qc:196
void ad_trap_sawbladey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawbladey, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.sounds > 0) {
	if (self->sounds > 0.0f)
	{
		// if (self.sounds == 1) {
		if (self->sounds == 1.0f)
		{
			// self.noise = ("traps/sawblade_off.wav");
			self.set (&qfields::noise, game::Str (QSTR(68655, "traps/sawblade_off.wav")));
			// self.noise1 = ("traps/sawblade_on.wav");
			self.set (&qfields::noise1, game::Str (QSTR(68656, "traps/sawblade_on.wav")));
			// self.noise2 = ("traps/sawstrike1.wav"); // lunaran
			self.set (&qfields::noise2, game::Str (QSTR(68657, "traps/sawstrike1.wav")));
			// else if (self.sounds == 5) {
		}
		else if (self->sounds == 5.0f)
		{
			// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
			if (QCPP_SEQ(self->noise, QSTR(53425, "")))
			{
				self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			}
			// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
			if (QCPP_SEQ(self->noise1, QSTR(53425, "")))
			{
				self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			}
			// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY; // lunaran
			if (QCPP_SEQ(self->noise2, QSTR(53425, "")))
			{
				self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
			}
			// precache_sound (self.noise);
		}
		QBUILTIN(qb::precache_sound, self->noise.bits ());
		// precache_sound (self.noise1);
		QBUILTIN(qb::precache_sound, self->noise1.bits ());
		// precache_sound (self.noise2); // lunaran
		QBUILTIN(qb::precache_sound, self->noise2.bits ());
	}
	// self.mdl = "progs/trap_sawblade.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68658, "progs/trap_sawblade.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_classtype = ad_CT_SAWBLADE;
	self.set (&qfields::ad_classtype, G->ad_CT_SAWBLADE);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[SAWBLADE]\b missing path corner target!\n");
		QBUILTIN(qb::dprint, QSTR(68659, ".......... missing path corner target!\n"));
	}
	// if (self.spawnflags & ad_SAW_XAXIS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.angles = '0 0 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.ad_bbmins = '-20 -2 -20';
		self.set (&qfields::ad_bbmins, glm::vec3(-20.0f, -2.0f, -20.0f));
		// self.ad_bbmaxs = '20 2 20';
		self.set (&qfields::ad_bbmaxs, glm::vec3(20.0f, 2.0f, 20.0f));
		// else {
		// self.angles = '0 90 0';
	}
	else
	{
		self.set (&qfields::angles, glm::vec3(0.0f, 90.0f, 0.0f));
		// self.ad_bbmins = '-2 -20 -20';
		self.set (&qfields::ad_bbmins, glm::vec3(-2.0f, -20.0f, -20.0f));
		// self.ad_bbmaxs = '2 20 20';
		self.set (&qfields::ad_bbmaxs, glm::vec3(2.0f, 20.0f, 20.0f));
		// if (!self.dmg) self.dmg = 4;   // Default touch damage
	}
	if (!QI(self->dmg))
	{
		self.set (&qfields::dmg, 4.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.1; // Damage throttle ON state
	if (!QI(self->waitmin))
	{
		self.set (&qfields::waitmin, 0.100000001f);
	}
	// if (self.speed < 1) self.speed = 100; // Default path speed
	if (self->speed < 1.0f)
	{
		self.set (&qfields::speed, 100.0f);
	}
	// self.wait = self.delay = 0;    // reset wait and delay
	self.set (&qfields::delay, 0.0f);
	self.set (&qfields::wait, 0.0f);
	// if (!self.height) self.height = 1;   // Damage throttle OFF state
	if (!QI(self->height))
	{
		self.set (&qfields::height, 1.0f);
	}
	// if (!self.lip) self.lip = 2;   // Deceleration time, -1 for none
	if (!QI(self->lip))
	{
		self.set (&qfields::lip, 2.0f);
	}
	// if (self.lip < 0) self.lip = 0;   // Convert -1 switch to 0 time
	if (self->lip < 0.0f)
	{
		self.set (&qfields::lip, 0.0f);
	}
	// if (!self.yaw_speed) self.yaw_speed = 180;
	if (!QI(self->yaw_speed))
	{
		self.set (&qfields::yaw_speed, 180.0f);
	}
	// self.v_angle = '0 0 0';
	self.set (&qfields::v_angle, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.v_angle_x = self.yaw_speed;
	QSETF(G->self, fld::v_angle, 536461, self->yaw_speed);
	// self.ad_dest0 = self.ad_finaldest = self.origin;
	v0 = self->origin;
	self.set (&qfields::ad_finaldest, v0);
	self.set (&qfields::ad_dest0, v0);
	// if (self.target == "") self.owner = self;
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		self.set (&qfields::owner, G->self);
	}
	// self.ad_bsporigin = ad_FALSE;
	self.set (&qfields::ad_bsporigin, 0.0f);
	// if (self.spawnflags & ad_SAW_STARTON && self.spawnflags & ad_ENT_STARTOFF)
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	if (t0 && QF(t1))
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// if (self.spawnflags & ad_SAW_REVERSE) self.ad_direction = 1;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::ad_direction, 1.0f);
		// else self.ad_direction = 0;
	}
	else
	{
		self.set (&qfields::ad_direction, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trap_sawblade_on;
	self.set (&qfields::ad_estate_on, G->ad_trap_sawblade_on);
	// self.ad_estate_off = ad_func_train_off;
	self.set (&qfields::ad_estate_off, G->ad_func_train_off);
	// self.ad_estate_use = ad_trap_sawblade_setup;
	self.set (&qfields::ad_estate_use, G->ad_trap_sawblade_setup);
	// self.ad_estate_reset = ad_func_train_reset;
	self.set (&qfields::ad_estate_reset, G->ad_func_train_reset);
	// self.ad_estate_disable = ad_func_train_disable;
	self.set (&qfields::ad_estate_disable, G->ad_func_train_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(self->ad_estate_off);
		// };
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = self.ad_estate_use;
	self.set (&qfields::think, self->ad_estate_use);
	// };
}

// ad/ad_traps_sawblade.qc:283
void ad_trap_sawbladex ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_sawbladex, 5);
	const Ent self = game::self ();
	// self.spawnflags = self.spawnflags | ad_SAW_XAXIS;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// ad_trap_sawbladey();
	qc::ad_trap_sawbladey();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trap_sawblade_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_touch ();
	QCPP_DONEG();
}
void ad_trap_sawblade_stopthink ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_stopthink ();
	QCPP_DONEG();
}
void ad_trap_sawblade_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_stop ();
	QCPP_DONEG();
}
void ad_trap_sawblade_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_use ();
	QCPP_DONEG();
}
void ad_trap_sawblade_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_setup ();
	QCPP_DONEG();
}
void ad_trap_sawblade_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawblade_on ();
	QCPP_DONEG();
}
void ad_trap_sawbladey ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawbladey ();
	QCPP_DONEG();
}
void ad_trap_sawbladex ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_sawbladex ();
	QCPP_DONEG();
}
} // namespace qct
