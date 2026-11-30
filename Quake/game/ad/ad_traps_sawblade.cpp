// ad_traps_sawblade.cpp -- the game code of QuakeC's ad/ad_traps_sawblade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_func.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int ad_rad_time = 3044;
constexpr int nextthink = 46;
constexpr int ad_pain_finished = 3035;
constexpr int think = 44;
constexpr int state = 529;
constexpr int spawnflags = 89;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_fire = 3343;
constexpr int touch = 42;
constexpr int ad_estate = 3338;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int mdl = 496;
constexpr int ad_classtype = 3226;
constexpr int volume = 540;
constexpr int angles = 19;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int dmg = 518;
constexpr int waitmin = 537;
constexpr int speed = 470;
constexpr int delay = 512;
constexpr int wait = 511;
constexpr int height = 536;
constexpr int lip = 528;
constexpr int yaw_speed = 86;
constexpr int v_angle = 70;
constexpr int ad_finaldest = 3068;
constexpr int ad_dest0 = 3052;
constexpr int owner = 95;
constexpr int ad_bsporigin = 3191;
constexpr int ad_direction = 3305;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_reset = 3344;
constexpr int ad_estate_disable = 3341;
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
} // namespace

namespace qc
{

// ad/ad_traps_sawblade.qc:39
void ad_trap_sawblade_touch ()
{
	QCPP_ENTERF(11422, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_trigger_check_body(other,ad_DEAD_EXPLODE)) return;
	t0 = qc::ad_trigger_check_body(G->other, G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->health < 1.0f || E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_ON) {
	if (E(G->self)->state == G->TRUE_)
	{
		// if (self.waitmin > 0) self.ad_attack_finished = time + self.waitmin;
		if (E(G->self)->waitmin > 0.0f)
		{
			QSETF(G->self, fld::ad_attack_finished, 536149, G->time + E(G->self)->waitmin);
		}
		// if (self.noise2 !="") sound (self, ad_CHAN_AUTO, self.noise2, 1, 1);
		if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
		{
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise2)), 1.0f, 1.0f);
		}
		// else {
		// if (self.height > 0) self.ad_attack_finished = time + self.height;
	}
	else if (E(G->self)->height > 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 536166, G->time + E(G->self)->height);
	}
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
		// ad_SpawnMeatSpray ( other, other, ad_crandom() * 200);
	}
	t0 = qc::ad_crandom() * 200.0f;
	qc::ad_SpawnMeatSpray(G->other, G->other, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:73
void ad_trap_sawblade_stopthink ()
{
	QCPP_ENTERF(11423, 3);
	float ad_remaining, t0, t1;
	glm::vec3 v0;
	// if (self.ad_pain_finished <= time) {
	if (E(G->self)->ad_pain_finished <= G->time)
	{
		// self.velocity = self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 536197, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::velocity, 536199, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_remaining = (self.ad_pain_finished - time) / self.lip;
	ad_remaining = (E(G->self)->ad_pain_finished - G->time) / E(G->self)->lip;
	// if (self.ad_rad_time && self.ad_rad_time <= time) {
	t0 = E(G->self)->ad_rad_time;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ad_rad_time <= G->time;
	}
	if (t0 && t1)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 536213, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(self, self.ad_finaldest);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
		// self.ad_rad_time = 0;
		QSETF(G->self, fld::ad_rad_time, 536218, 0.0f);
	}
	// if (ad_CheckZeroVector(self.velocity) == ad_FALSE)
	F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->velocity);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.velocity = normalize(self.velocity) * self.speed * ad_remaining;
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
		v0 = (QV(OFS_RETURN) * E(G->self)->speed) * ad_remaining;
		QSETV3(G->self, fld::velocity, 536229, v0);
	}
	// self.avelocity = normalize(self.avelocity) * self.yaw_speed * ad_remaining;
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->avelocity));
	v0 = (QV(OFS_RETURN) * E(G->self)->yaw_speed) * ad_remaining;
	QSETV3(G->self, fld::avelocity, 536236, v0);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 536239, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:108
void ad_trap_sawblade_stop ()
{
	QCPP_ENTERF(11424, 6);
	float ad_d, ad_timeToPathCorner;
	// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.ad_pain_finished = time + self.lip;
	QSETF(G->self, fld::ad_pain_finished, 536250, G->time + E(G->self)->lip);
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
		QSETF(G->self, fld::ad_rad_time, 536272, G->time + ad_d);
	}
	// self.think = ad_trap_sawblade_stopthink;
	QSETI(G->self, fld::think, 536274, G->ad_trap_sawblade_stopthink);
	// self.think();
	QCALLD(E(G->self)->think);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:136
void ad_trap_sawblade_use ()
{
	QCPP_ENTERF(11425, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 536287, G->TRUE_);
		// ad_func_train_resume();
		qc::ad_func_train_resume();
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536291, G->VR_ATT_DAGGER_);
	// ad_trap_sawblade_stop();
	qc::ad_trap_sawblade_stop();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:154
void ad_trap_sawblade_setup ()
{
	QCPP_ENTERF(11426, 4);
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
	QSETI(G->self, fld::ad_estate_use, 536306, G->ad_trap_sawblade_use);
	// self.ad_estate_fire = ad_func_train_next; // Move to next path corner
	QSETI(G->self, fld::ad_estate_fire, 536308, G->ad_func_train_next);
	// self.state = ad_STATE_OFF;    // sawblade is OFF, waiting
	QSETF(G->self, fld::state, 536310, G->VR_ATT_DAGGER_);
	// self.touch = ad_trap_sawblade_touch;
	QSETI(G->self, fld::touch, 536312, G->ad_trap_sawblade_touch);
	// if (self.owner && self.spawnflags & ad_SAW_STARTON) {
	t0 = QF(E(G->self)->owner);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	}
	if (t0 && QF(t1))
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 536321, G->time + 0.100000001f);
		// self.think = self.ad_estate_use;
		QSETI(G->self, fld::think, 536324, E(G->self)->ad_estate_use);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:179
void ad_trap_sawblade_on ()
{
	QCPP_ENTERF(11427, 3);
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;    // Switch on entity
	QSETF(G->self, fld::ad_estate, 536331, G->TRUE_);
	// self.solid = ad_SOLID_TRIGGER;    // Keep on cutting!
	QSETF(G->self, fld::solid, 536333, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NOCLIP;  // Free movement
	QSETF(G->self, fld::movetype, 536335, G->FL_CLIENT_);
	// setmodel (self, self.mdl);    // Show bmodel/model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins , self.ad_bbmaxs); // Use pre-defined size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	QSETV3(G->self, fld::avelocity, 536350, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 536352, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:196
void ad_trap_sawbladey ()
{
	QCPP_ENTERF(11428, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.sounds > 0) {
	if (E(G->self)->sounds > 0.0f)
	{
		// if (self.sounds == 1) {
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise = ("traps/sawblade_off.wav");
			QSETI(G->self, fld::noise, 536361, QSTR(68655, "traps/sawblade_off.wav"));
			// self.noise1 = ("traps/sawblade_on.wav");
			QSETI(G->self, fld::noise1, 536363, QSTR(68656, "traps/sawblade_on.wav"));
			// self.noise2 = ("traps/sawstrike1.wav"); // lunaran
			QSETI(G->self, fld::noise2, 536365, QSTR(68657, "traps/sawstrike1.wav"));
			// else if (self.sounds == 5) {
		}
		else if (E(G->self)->sounds == 5.0f)
		{
			// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
			if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
			{
				QSETI(G->self, fld::noise, 536374, G->ad_SOUND_EMPTY);
			}
			// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
			if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
			{
				QSETI(G->self, fld::noise1, 536379, G->ad_SOUND_EMPTY);
			}
			// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY; // lunaran
			if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
			{
				QSETI(G->self, fld::noise2, 536384, G->ad_SOUND_EMPTY);
			}
			// precache_sound (self.noise);
		}
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// precache_sound (self.noise1);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
		// precache_sound (self.noise2); // lunaran
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// self.mdl = "progs/trap_sawblade.mdl";
	QSETI(G->self, fld::mdl, 536392, QSTR(68658, "progs/trap_sawblade.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_SAWBLADE;
	QSETF(G->self, fld::ad_classtype, 536396, G->ad_CT_SAWBLADE);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536398, G->VR_ATT_DAGGER_);
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536400, 0.5f);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[SAWBLADE]\b missing path corner target!\n");
		QBUILTIN(qb::dprint, QSTR(68659, ".......... missing path corner target!\n"));
	}
	// if (self.spawnflags & ad_SAW_XAXIS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.angles = '0 0 0';
		QSETV3(G->self, fld::angles, 536411, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.ad_bbmins = '-20 -2 -20';
		QSETV3(G->self, fld::ad_bbmins, 536413, glm::vec3(-20.0f, -2.0f, -20.0f));
		// self.ad_bbmaxs = '20 2 20';
		QSETV3(G->self, fld::ad_bbmaxs, 536415, glm::vec3(20.0f, 2.0f, 20.0f));
		// else {
		// self.angles = '0 90 0';
	}
	else
	{
		QSETV3(G->self, fld::angles, 536418, glm::vec3(0.0f, 90.0f, 0.0f));
		// self.ad_bbmins = '-2 -20 -20';
		QSETV3(G->self, fld::ad_bbmins, 536420, glm::vec3(-2.0f, -20.0f, -20.0f));
		// self.ad_bbmaxs = '2 20 20';
		QSETV3(G->self, fld::ad_bbmaxs, 536422, glm::vec3(2.0f, 20.0f, 20.0f));
		// if (!self.dmg) self.dmg = 4;   // Default touch damage
	}
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 536426, 4.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.1; // Damage throttle ON state
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 536430, 0.100000001f);
	}
	// if (self.speed < 1) self.speed = 100; // Default path speed
	if (E(G->self)->speed < 1.0f)
	{
		QSETF(G->self, fld::speed, 536435, 100.0f);
	}
	// self.wait = self.delay = 0;    // reset wait and delay
	QSETF(G->self, fld::delay, 536437, 0.0f);
	QSETF(G->self, fld::wait, 536439, 0.0f);
	// if (!self.height) self.height = 1;   // Damage throttle OFF state
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 536443, 1.0f);
	}
	// if (!self.lip) self.lip = 2;   // Deceleration time, -1 for none
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 536447, 2.0f);
	}
	// if (self.lip < 0) self.lip = 0;   // Convert -1 switch to 0 time
	if (E(G->self)->lip < 0.0f)
	{
		QSETF(G->self, fld::lip, 536452, 0.0f);
	}
	// if (!self.yaw_speed) self.yaw_speed = 180;
	if (!QI(E(G->self)->yaw_speed))
	{
		QSETF(G->self, fld::yaw_speed, 536456, 180.0f);
	}
	// self.v_angle = '0 0 0';
	QSETV3(G->self, fld::v_angle, 536458, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.v_angle_x = self.yaw_speed;
	QSETF(G->self, fld::v_angle, 536461, E(G->self)->yaw_speed);
	// self.ad_dest0 = self.ad_finaldest = self.origin;
	v0 = E(G->self)->origin;
	QSETV3(G->self, fld::ad_finaldest, 536464, v0);
	QSETV3(G->self, fld::ad_dest0, 536466, v0);
	// if (self.target == "") self.owner = self;
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QSETI(G->self, fld::owner, 536471, G->self);
	}
	// self.ad_bsporigin = ad_FALSE;
	QSETF(G->self, fld::ad_bsporigin, 536473, 0.0f);
	// if (self.spawnflags & ad_SAW_STARTON && self.spawnflags & ad_ENT_STARTOFF)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	if (t0 && QF(t1))
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 536485, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// if (self.spawnflags & ad_SAW_REVERSE) self.ad_direction = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_direction, 536491, 1.0f);
		// else self.ad_direction = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_direction, 536494, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 536499, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trap_sawblade_on;
	QSETI(G->self, fld::ad_estate_on, 536501, G->ad_trap_sawblade_on);
	// self.ad_estate_off = ad_func_train_off;
	QSETI(G->self, fld::ad_estate_off, 536503, G->ad_func_train_off);
	// self.ad_estate_use = ad_trap_sawblade_setup;
	QSETI(G->self, fld::ad_estate_use, 536505, G->ad_trap_sawblade_setup);
	// self.ad_estate_reset = ad_func_train_reset;
	QSETI(G->self, fld::ad_estate_reset, 536507, G->ad_func_train_reset);
	// self.ad_estate_disable = ad_func_train_disable;
	QSETI(G->self, fld::ad_estate_disable, 536509, G->ad_func_train_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 536519, G->time + 0.100000001f);
	// self.think = self.ad_estate_use;
	QSETI(G->self, fld::think, 536522, E(G->self)->ad_estate_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_sawblade.qc:283
void ad_trap_sawbladex ()
{
	QCPP_ENTERF(11429, 5);
	// self.spawnflags = self.spawnflags | ad_SAW_XAXIS;
	QSETF(G->self, fld::spawnflags, 536527, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// ad_trap_sawbladey();
	qc::ad_trap_sawbladey();
	// };
	QCPP_LEAVE(); return;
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
