// ad_func_doorsecret.cpp -- the game code of QuakeC's ad/ad_func_doorsecret.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int state = 529;
constexpr int takedamage = 59;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int velocity = 16;
constexpr int message = 99;
constexpr int health = 48;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int max_health = 79;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_bsporigin = 3191;
constexpr int mdl = 496;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int yaw_speed = 86;
constexpr int wait = 511;
constexpr int dmg = 518;
constexpr int ad_dest0 = 3052;
constexpr int touch = 42;
constexpr int blocked = 45;
constexpr int ad_th_die = 3029;
constexpr int lip = 528;
constexpr int t_width = 501;
constexpr int dest1 = 505;
constexpr int t_length = 500;
constexpr int dest2 = 508;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_reset = 3344;
constexpr int ad_estate_disable = 3341;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_doorsecret.qc:57
void ad_func_door_secret_touch ()
{
	QCPP_ENTERF(11047, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 2;
	QSETF(G->self, fld::ad_attack_finished, 521876, G->time + 2.0f);
	// if (self.message) {
	if (E(G->self)->message)
	{
		// ad_centerprint (other, self.message);
		qc::ad_centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound (other, ad_CHAN_BODY, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:74
void ad_func_door_secret_done ()
{
	QCPP_ENTERF(11048, 5);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 521890, G->TRUE_);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_SECRET_ALWAYS_SHOOT) self.takedamage = ad_DAMAGE_YES;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QSETF(G->self, fld::takedamage, 521900, G->TRUE_);
	}
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:84
void ad_func_door_secret_move6 ()
{
	QCPP_ENTERF(11049, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.ad_dest0, self.speed, ad_func_door_secret_done);
	qc::ad_SUB_CalcMove(E(G->self)->ad_dest0, E(G->self)->speed, G->ad_func_door_secret_done);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:93
void ad_func_door_secret_move5 ()
{
	QCPP_ENTERF(11050, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 521930, E(G->self)->ltime + 1.0f);
	// self.think = ad_func_door_secret_move6;
	QSETI(G->self, fld::think, 521932, G->ad_func_door_secret_move6);
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:103
void ad_func_door_secret_move4 ()
{
	QCPP_ENTERF(11051, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest1, self.yaw_speed, ad_func_door_secret_move5);
	qc::ad_SUB_CalcMove(E(G->self)->dest1, E(G->self)->yaw_speed, G->ad_func_door_secret_move5);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:112
void ad_func_door_secret_move3 ()
{
	QCPP_ENTERF(11052, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
	// if (!(self.spawnflags & ad_SECRET_OPEN_ONCE)) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 521972, t0);
		// self.think = ad_func_door_secret_move4;
		QSETI(G->self, fld::think, 521974, G->ad_func_door_secret_move4);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:124
void ad_func_door_secret_move2 ()
{
	QCPP_ENTERF(11053, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest2, self.yaw_speed, ad_func_door_secret_move3);
	qc::ad_SUB_CalcMove(E(G->self)->dest2, E(G->self)->yaw_speed, G->ad_func_door_secret_move3);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:133
void ad_func_door_secret_move1 ()
{
	QCPP_ENTERF(11054, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 521998, E(G->self)->ltime + 1.0f);
	// self.think = ad_func_door_secret_move2;
	QSETI(G->self, fld::think, 522000, G->ad_func_door_secret_move2);
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:142
void ad_func_door_secret_use ()
{
	QCPP_ENTERF(11055, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state != ad_STATE_BOTTOM) return;
	if (E(G->self)->state != G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 522025, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 522027, 0.0f);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 522029, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.message = ad_string_null;
	QSETI(G->self, fld::message, 522031, G->ad_string_null);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// sound(self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 522042, E(G->self)->ltime + 0.100000001f);
	// ad_SUB_CalcMove(self.dest1, self.speed, ad_func_door_secret_move1);
	qc::ad_SUB_CalcMove(E(G->self)->dest1, E(G->self)->speed, G->ad_func_door_secret_move1);
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:170
void ad_func_door_secret_killed ()
{
	QCPP_ENTERF(11056, 4);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 522056, E(G->self)->max_health);
	// ad_func_door_secret_use ();
	qc::ad_func_door_secret_use();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:177
void ad_func_door_secret_on ()
{
	QCPP_ENTERF(11057, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 522068, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 522070, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 522072, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 522074, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 522079, glm::vec3(0.0f, 0.0f, 0.0f));
	// if ( self.spawnflags & ad_SECRET_OPEN_ONCE ) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state == ad_STATE_TOP) self.max_health = 0;
		if (E(G->self)->state == G->cVR_OffHand)
		{
			QSETF(G->self, fld::max_health, 522088, 0.0f);
		}
		// else {
		// setorigin(self, self.ad_dest0);
	}
	else
	{
		QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_dest0);
		// self.state = ad_STATE_BOTTOM;
		QSETF(G->self, fld::state, 522094, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 522096, G->ad_SUB_Null);
		// if (self.max_health > 0) {
	}
	if (E(G->self)->max_health > 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 522102, E(G->self)->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 522104, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:211
void ad_func_door_secret_off ()
{
	QCPP_ENTERF(11058, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 522111, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 522113, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 522115, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 522120, glm::vec3(0.0f, 0.0f, 0.0f));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, E(G->self)->volume, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 522128, 0.0f);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 522130, G->ad_SUB_Null);
	// if ( self.spawnflags & ad_SECRET_OPEN_ONCE ) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state == ad_STATE_TOP) setorigin(self, self.dest2);
		if (!(E(G->self)->state == G->cVR_OffHand)) goto s522148;
		QBUILTIN(qb::setorigin, G->self, E(G->self)->dest2);
		// };
		QCPP_LEAVE(); return;
	}
	// setorigin(self, self.ad_dest0);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522146, G->TRUE_);
	// };
s522148:
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:240
void ad_func_door_secret_disable ()
{
	QCPP_ENTERF(11059, 3);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 522149, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:247
void ad_func_door_secret_reset ()
{
	QCPP_ENTERF(11060, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// setorigin(self, self.ad_dest0);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522160, G->TRUE_);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 522162, 0.0f);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 522164, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 522168, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:265
void ad_func_door_secret_blocked ()
{
	QCPP_ENTERF(11061, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 0.5;
	QSETF(G->self, fld::ad_attack_finished, 522180, G->time + 0.5f);
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doorsecret.qc:274
void ad_func_door_secret ()
{
	QCPP_ENTERF(11062, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 522196, G->ad_SOUND_EMPTY);
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 522201, G->ad_SOUND_EMPTY);
	}
	// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise2, 522206, G->ad_SOUND_EMPTY);
	}
	// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise3, 522211, G->ad_SOUND_EMPTY);
	}
	// if (self.sounds == 0 || self.sounds == 3) {
	if (E(G->self)->sounds == 0.0f || E(G->self)->sounds == 3.0f)
	{
		// self.noise1 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise1, 522220, QSTR(56713, "doors/basesec2.wav"));
		// self.noise2 = "doors/basesec1.wav";
		QSETI(G->self, fld::noise2, 522222, QSTR(56712, "doors/basesec1.wav"));
		// self.noise3 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise3, 522224, QSTR(56713, "doors/basesec2.wav"));
		// else if (self.sounds == 1) {
	}
	else if (E(G->self)->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		QSETI(G->self, fld::noise1, 522230, QSTR(56708, "doors/latch2.wav"));
		// self.noise2 = "doors/winch2.wav";
		QSETI(G->self, fld::noise2, 522232, QSTR(56709, "doors/winch2.wav"));
		// self.noise3 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise3, 522234, QSTR(55537, "doors/drclos4.wav"));
		// else if (self.sounds == 2) {
	}
	else if (E(G->self)->sounds == 2.0f)
	{
		// self.noise1 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise1, 522240, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise2 = "doors/airdoor1.wav";
		QSETI(G->self, fld::noise2, 522242, QSTR(56710, "doors/airdoor1.wav"));
		// self.noise3 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise3, 522244, QSTR(56711, "doors/airdoor2.wav"));
	}
	// if (self.noise == "") self.noise = ad_SOUND_TALK;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 522249, G->ad_SOUND_TALK);
	}
	// if (self.ad_locksounds == 1) self.noise = "doors/rattle1.wav";
	switch (qcpp_case(E(G->self)->ad_locksounds))
	{
	case 1:
		QSETI(G->self, fld::noise, 522254, QSTR(68396, "doors/rattle1.wav"));
		// else if (self.ad_locksounds == 2) self.noise = "doors/rattle2.wav";
		break;
	case 2:
		QSETI(G->self, fld::noise, 522260, QSTR(68397, "doors/rattle2.wav"));
		// else if (self.ad_locksounds == 3) self.noise = "doors/rattle6.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 522266, QSTR(68398, "doors/rattle6.wav"));
		// else if (self.ad_locksounds == 13) self.noise = "misc/trigger1.wav";
		break;
	case 13:
		QSETI(G->self, fld::noise, 522272, QSTR(56846, "misc/trigger1.wav"));
		// else if (self.ad_locksounds == 14) self.noise = ad_SOUND_EMPTY;
		break;
	case 14:
		QSETI(G->self, fld::noise, 522278, G->ad_SOUND_EMPTY);
		// else if (self.ad_locksounds == 16) self.noise = "misc/secret3.wav";
		break;
	case 16:
		QSETI(G->self, fld::noise, 522284, QSTR(66953, "misc/secret3.wav"));
		// else if (self.ad_locksounds == 21) self.noise = "doors/rattle_tech1.wav";
		break;
	case 21:
		QSETI(G->self, fld::noise, 522290, QSTR(68399, "doors/rattle_tech1.wav"));
		// else if (self.ad_locksounds == 22) self.noise = "doors/rattle_tech2.wav";
		break;
	case 22:
		QSETI(G->self, fld::noise, 522296, QSTR(68400, "doors/rattle_tech2.wav"));
		// else if (self.ad_locksounds == 23) self.noise = "doors/rattle_tech3.wav";
		break;
	case 23:
		QSETI(G->self, fld::noise, 522302, QSTR(68401, "doors/rattle_tech3.wav"));
		// else if (self.ad_locksounds == 24) self.noise = "doors/rattle_tech4.wav";
		break;
	case 24:
		QSETI(G->self, fld::noise, 522308, QSTR(68402, "doors/rattle_tech4.wav"));
		break;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCSECDOOR;
	QSETF(G->self, fld::ad_classtype, 522320, G->ad_CT_FUNCSECDOOR);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 522322, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 522324, G->TRUE_);
	// self.mdl = self.model;
	t1 = QF(QCPP_ADDRESS(G->self, fld::mdl, 522327));
	QCPP_STOREP(QI(t1), E(G->self)->model);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 522330, E(G->self)->angles);
	// if (ad_CheckZeroVector(self.angles)) self.angles = '0 360 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::angles, 522336, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// ad_SetMovedir (); // Setup move direction base on angles
	qc::ad_SetMovedir();
	// if (world.model == "maps/e4m2.bsp") self.speed = 50;
	if (QCPP_SEQ(E(G->world)->model, QSTR(68416, "maps/e4m2.bsp")))
	{
		QSETF(G->self, fld::speed, 522342, 50.0f);
	}
	// if(self.speed <=0) self.speed = 50; // Movement speed (per phase)
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 522347, 50.0f);
	}
	// if(self.yaw_speed <=0) self.yaw_speed = self.speed;
	if (E(G->self)->yaw_speed <= 0.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::yaw_speed, 522353));
		QCPP_STOREP(QI(t1), QI(E(G->self)->speed));
	}
	// if (!self.wait) self.wait = 5;  // 5 seconds before closing
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 522357, 5.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 522361, 2.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522363, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 522365, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 522367, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.ad_dest0 = self.origin;
	QSETV3(G->self, fld::ad_dest0, 522373, E(G->self)->origin);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.message != "") self.touch = ad_func_door_secret_touch;
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::touch, 522393, G->ad_func_door_secret_touch);
	}
	// self.blocked = ad_func_door_secret_blocked;
	QSETI(G->self, fld::blocked, 522395, G->ad_func_door_secret_blocked);
	// if (self.targetname == "" && !(self.spawnflags & ad_SECRET_NO_SHOOT)) {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")) && !(float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.spawnflags = self.spawnflags | ad_SECRET_ALWAYS_SHOOT;
		QSETF(G->self, fld::spawnflags, 522407, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.spawnflags & ad_SECRET_ALWAYS_SHOOT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.health = self.max_health = 1;
		QSETF(G->self, fld::max_health, 522413, 1.0f);
		QSETF(G->self, fld::health, 522415, 1.0f);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 522417, G->TRUE_);
		// self.ad_th_die = ad_func_door_secret_killed;
		QSETI(G->self, fld::ad_th_die, 522419, G->ad_func_door_secret_killed);
	}
	// self.lip = 1 - (self.spawnflags & ad_SECRET_1ST_LEFT); // 1 or -1
	QSETF(G->self, fld::lip, 522424, 1.0f - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	// if (!self.t_width) {
	if (!QI(E(G->self)->t_width))
	{
		// if (self.spawnflags & ad_SECRET_1ST_DOWN) self. t_width = fabs(v_up * self.size);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_up, E(G->self)->size));
			QSETF(G->self, fld::t_width, 522435, F(OFS_RETURN));
			// else self. t_width = fabs(v_right * self.size);
		}
		else
		{
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_right, E(G->self)->size));
			QSETF(G->self, fld::t_width, 522441, F(OFS_RETURN));
			// if (self.spawnflags & ad_SECRET_1ST_DOWN) self.dest1 = self.origin - v_up * self.t_width;
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		v0 = E(G->self)->origin - (G->v_up * E(G->self)->t_width);
		QSETV3(G->self, fld::dest1, 522451, v0);
		// else self.dest1 = self.origin + v_right * (self.t_width * self.lip);
	}
	else
	{
		v0 = E(G->self)->origin + (G->v_right * (E(G->self)->t_width * E(G->self)->lip));
		QSETV3(G->self, fld::dest1, 522460, v0);
		// if (!self.t_length) self.t_length = fabs(self.movedir * self.size);
	}
	if (!QI(E(G->self)->t_length))
	{
		F(OFS_RETURN) = qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size));
		QSETF(G->self, fld::t_length, 522468, F(OFS_RETURN));
	}
	// self.dest2 = self.dest1 + self.movedir * self.t_length;
	v0 = E(G->self)->dest1 + (E(G->self)->movedir * E(G->self)->t_length);
	QSETV3(G->self, fld::dest2, 522475, v0);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 522480, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_door_secret_on;
	QSETI(G->self, fld::ad_estate_on, 522482, G->ad_func_door_secret_on);
	// self.ad_estate_off = ad_func_door_secret_off;
	QSETI(G->self, fld::ad_estate_off, 522484, G->ad_func_door_secret_off);
	// self.ad_estate_use = ad_func_door_secret_use;
	QSETI(G->self, fld::ad_estate_use, 522486, G->ad_func_door_secret_use);
	// self.ad_estate_reset = ad_func_door_secret_reset;
	QSETI(G->self, fld::ad_estate_reset, 522488, G->ad_func_door_secret_reset);
	// self.ad_estate_disable = ad_func_door_secret_disable;
	QSETI(G->self, fld::ad_estate_disable, 522490, G->ad_func_door_secret_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_door_secret_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_touch ();
	QCPP_DONEG();
}
void ad_func_door_secret_done ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_done ();
	QCPP_DONEG();
}
void ad_func_door_secret_move6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move6 ();
	QCPP_DONEG();
}
void ad_func_door_secret_move5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move5 ();
	QCPP_DONEG();
}
void ad_func_door_secret_move4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move4 ();
	QCPP_DONEG();
}
void ad_func_door_secret_move3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move3 ();
	QCPP_DONEG();
}
void ad_func_door_secret_move2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move2 ();
	QCPP_DONEG();
}
void ad_func_door_secret_move1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_move1 ();
	QCPP_DONEG();
}
void ad_func_door_secret_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_use ();
	QCPP_DONEG();
}
void ad_func_door_secret_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_killed ();
	QCPP_DONEG();
}
void ad_func_door_secret_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_on ();
	QCPP_DONEG();
}
void ad_func_door_secret_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_off ();
	QCPP_DONEG();
}
void ad_func_door_secret_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_disable ();
	QCPP_DONEG();
}
void ad_func_door_secret_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_reset ();
	QCPP_DONEG();
}
void ad_func_door_secret_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret_blocked ();
	QCPP_DONEG();
}
void ad_func_door_secret ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_secret ();
	QCPP_DONEG();
}
} // namespace qct
