// ad_func_doorsecret.cpp -- the game code of QuakeC's ad/ad_func_doorsecret.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_func_doorsecret.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int mdl = 496;
constexpr int yaw_speed = 86;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_door_secret_touch = 11047;
constexpr int ad_func_door_secret_done = 11048;
constexpr int ad_func_door_secret_move6 = 11049;
constexpr int ad_func_door_secret_move5 = 11050;
constexpr int ad_func_door_secret_move4 = 11051;
constexpr int ad_func_door_secret_move3 = 11052;
constexpr int ad_func_door_secret_move2 = 11053;
constexpr int ad_func_door_secret_move1 = 11054;
constexpr int ad_func_door_secret_use = 11055;
constexpr int ad_func_door_secret_killed = 11056;
constexpr int ad_func_door_secret_on = 11057;
constexpr int ad_func_door_secret_off = 11058;
constexpr int ad_func_door_secret_disable = 11059;
constexpr int ad_func_door_secret_reset = 11060;
constexpr int ad_func_door_secret_blocked = 11061;
constexpr int ad_func_door_secret = 11062;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm doors_airdoor1_wav {56710}; // "doors/airdoor1.wav"
constexpr game::StrImm doors_airdoor2_wav {56711}; // "doors/airdoor2.wav"
constexpr game::StrImm doors_basesec1_wav {56712}; // "doors/basesec1.wav"
constexpr game::StrImm doors_basesec2_wav {56713}; // "doors/basesec2.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_latch2_wav {56708}; // "doors/latch2.wav"
constexpr game::StrImm doors_rattle1_wav {68396}; // "doors/rattle1.wav"
constexpr game::StrImm doors_rattle2_wav {68397}; // "doors/rattle2.wav"
constexpr game::StrImm doors_rattle6_wav {68398}; // "doors/rattle6.wav"
constexpr game::StrImm doors_rattle_tech1_wav {68399}; // "doors/rattle_tech1.wav"
constexpr game::StrImm doors_rattle_tech2_wav {68400}; // "doors/rattle_tech2.wav"
constexpr game::StrImm doors_rattle_tech3_wav {68401}; // "doors/rattle_tech3.wav"
constexpr game::StrImm doors_rattle_tech4_wav {68402}; // "doors/rattle_tech4.wav"
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm maps_e4m2_bsp {68416}; // "maps/e4m2.bsp"
constexpr game::StrImm misc_secret3_wav {66953}; // "misc/secret3.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_doorsecret.qc:57
void ad_func_door_secret_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_touch);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + 2;
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// if (self.message) {
	if (self->message.id ())
	{
		// ad_centerprint (other, self.message);
		qc::ad_centerprint (G->other, self->message);
		// sound (other, ad_CHAN_BODY, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound (G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self->noise, self->volume, G->TRUE_);
	}
	// };
}

// ad/ad_func_doorsecret.qc:74
void ad_func_door_secret_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_done);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.spawnflags & ad_SECRET_ALWAYS_SHOOT) self.takedamage = ad_DAMAGE_YES;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:84
void ad_func_door_secret_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move6);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.ad_dest0, self.speed, ad_func_door_secret_done);
	qc::ad_SUB_CalcMove (self, self->ad_dest0, self->speed, G->ad_func_door_secret_done);
	// };
}

// ad/ad_func_doorsecret.qc:93
void ad_func_door_secret_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move5);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = ad_func_door_secret_move6;
	self.set (&qfields::think, G->ad_func_door_secret_move6);
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:103
void ad_func_door_secret_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move4);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest1, self.yaw_speed, ad_func_door_secret_move5);
	qc::ad_SUB_CalcMove (self, self->dest1, self->yaw_speed, G->ad_func_door_secret_move5);
	// };
}

// ad/ad_func_doorsecret.qc:112
void ad_func_door_secret_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
	// if (!(self.spawnflags & ad_SECRET_OPEN_ONCE)) {
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_func_door_secret_move4;
		self.set (&qfields::think, G->ad_func_door_secret_move4);
	}
	// };
}

// ad/ad_func_doorsecret.qc:124
void ad_func_door_secret_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move2);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest2, self.yaw_speed, ad_func_door_secret_move3);
	qc::ad_SUB_CalcMove (self, self->dest2, self->yaw_speed, G->ad_func_door_secret_move3);
	// };
}

// ad/ad_func_doorsecret.qc:133
void ad_func_door_secret_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move1);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = ad_func_door_secret_move2;
	self.set (&qfields::think, G->ad_func_door_secret_move2);
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:142
void ad_func_door_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state != ad_STATE_BOTTOM) return;
	if (E (G->self)->state != G->TRUE_)
	{
		return;
	}
	// self.state = ad_STATE_UP;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.message = ad_string_null;
	game::self ().set (&qfields::message, G->ad_string_null);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// sound(self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, G->TRUE_);
	// self.nextthink = self.ltime + 0.1;
	game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
	// ad_SUB_CalcMove(self.dest1, self.speed, ad_func_door_secret_move1);
	qc::ad_SUB_CalcMove (game::self (), E (G->self)->dest1, E (G->self)->speed, G->ad_func_door_secret_move1);
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise2.bits ())), E (G->self)->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:170
void ad_func_door_secret_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_killed);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// ad_func_door_secret_use ();
	qc::ad_func_door_secret_use ();
	// };
}

// ad/ad_func_doorsecret.qc:177
void ad_func_door_secret_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_on);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if ( self.spawnflags & ad_SECRET_OPEN_ONCE ) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state == ad_STATE_TOP) self.max_health = 0;
		if (self->state == G->cVR_OffHand)
		{
			self.set (&qfields::max_health, 0.0f);
		}
		// else {
		// setorigin(self, self.ad_dest0);
	}
	else
	{
		bi::setorigin (self, self->ad_dest0);
		// self.state = ad_STATE_BOTTOM;
		self.set (&qfields::state, G->TRUE_);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// if (self.max_health > 0) {
	}
	if (self->max_health > 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// };
}

// ad/ad_func_doorsecret.qc:211
void ad_func_door_secret_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_off);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), self->volume, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// if ( self.spawnflags & ad_SECRET_OPEN_ONCE ) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state == ad_STATE_TOP) setorigin(self, self.dest2);
		if (!(self->state == G->cVR_OffHand))
		{
			return;
		}
		bi::setorigin (self, self->dest2);
		// };
		return;
	}
	// setorigin(self, self.ad_dest0);
	bi::setorigin (self, self->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:240
void ad_func_door_secret_disable (Ent self)
{
	const FnFrame frame (fnum::ad_func_door_secret_disable);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// ad/ad_func_doorsecret.qc:247
void ad_func_door_secret_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_reset);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// setorigin(self, self.ad_dest0);
	bi::setorigin (G->self, E (G->self)->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.ad_estate = ad_ESTATE_OFF;
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_func_doorsecret.qc:265
void ad_func_door_secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_blocked);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E (G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_finished = time + 0.5;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:274
void ad_func_door_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
	if (QCPP_SEQ (E (G->self)->noise2, qstr::empty))
	{
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
	if (QCPP_SEQ (E (G->self)->noise3, qstr::empty))
	{
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.sounds == 0 || self.sounds == 3) {
	if (E (G->self)->sounds == 0.0f || E (G->self)->sounds == 3.0f)
	{
		// self.noise1 = "doors/basesec2.wav";
		game::self ().set (&qfields::noise1, qstr::doors_basesec2_wav);
		// self.noise2 = "doors/basesec1.wav";
		game::self ().set (&qfields::noise2, qstr::doors_basesec1_wav);
		// self.noise3 = "doors/basesec2.wav";
		game::self ().set (&qfields::noise3, qstr::doors_basesec2_wav);
		// else if (self.sounds == 1) {
	}
	else if (E (G->self)->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		game::self ().set (&qfields::noise1, qstr::doors_latch2_wav);
		// self.noise2 = "doors/winch2.wav";
		game::self ().set (&qfields::noise2, qstr::doors_winch2_wav);
		// self.noise3 = "doors/drclos4.wav";
		game::self ().set (&qfields::noise3, qstr::doors_drclos4_wav);
		// else if (self.sounds == 2) {
	}
	else if (E (G->self)->sounds == 2.0f)
	{
		// self.noise1 = "doors/airdoor2.wav";
		game::self ().set (&qfields::noise1, qstr::doors_airdoor2_wav);
		// self.noise2 = "doors/airdoor1.wav";
		game::self ().set (&qfields::noise2, qstr::doors_airdoor1_wav);
		// self.noise3 = "doors/airdoor2.wav";
		game::self ().set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	// if (self.noise == "") self.noise = ad_SOUND_TALK;
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	// if (self.ad_locksounds == 1) self.noise = "doors/rattle1.wav";
	switch (qcpp_case (E (G->self)->ad_locksounds))
	{
		case 1:
			game::self ().set (&qfields::noise, qstr::doors_rattle1_wav);
			// else if (self.ad_locksounds == 2) self.noise = "doors/rattle2.wav";
			break;
		case 2:
			game::self ().set (&qfields::noise, qstr::doors_rattle2_wav);
			// else if (self.ad_locksounds == 3) self.noise = "doors/rattle6.wav";
			break;
		case 3:
			game::self ().set (&qfields::noise, qstr::doors_rattle6_wav);
			// else if (self.ad_locksounds == 13) self.noise = "misc/trigger1.wav";
			break;
		case 13:
			game::self ().set (&qfields::noise, qstr::misc_trigger1_wav);
			// else if (self.ad_locksounds == 14) self.noise = ad_SOUND_EMPTY;
			break;
		case 14:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			// else if (self.ad_locksounds == 16) self.noise = "misc/secret3.wav";
			break;
		case 16:
			game::self ().set (&qfields::noise, qstr::misc_secret3_wav);
			// else if (self.ad_locksounds == 21) self.noise = "doors/rattle_tech1.wav";
			break;
		case 21:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech1_wav);
			// else if (self.ad_locksounds == 22) self.noise = "doors/rattle_tech2.wav";
			break;
		case 22:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech2_wav);
			// else if (self.ad_locksounds == 23) self.noise = "doors/rattle_tech3.wav";
			break;
		case 23:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech3_wav);
			// else if (self.ad_locksounds == 24) self.noise = "doors/rattle_tech4.wav";
			break;
		case 24:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech4_wav);
			break;
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// precache_sound (self.noise1);
	bi::precache_sound (E (G->self)->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (E (G->self)->noise2);
	// precache_sound (self.noise3);
	bi::precache_sound (E (G->self)->noise3);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// self.ad_classtype = ad_CT_FUNCSECDOOR;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCSECDOOR);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	t1 = QF (QCPP_ADDRESS (G->self, fld::mdl, 522327));
	QCPP_STOREP (QI (t1), E (G->self)->model);
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	// if (ad_CheckZeroVector(self.angles)) self.angles = '0 360 0';
	t0 = qc::ad_CheckZeroVector (E (G->self)->angles) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	// ad_SetMovedir (); // Setup move direction base on angles
	qc::ad_SetMovedir (game::self ());
	// if (world.model == "maps/e4m2.bsp") self.speed = 50;
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_e4m2_bsp))
	{
		game::self ().set (&qfields::speed, 50.0f);
	}
	// if(self.speed <=0) self.speed = 50; // Movement speed (per phase)
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 50.0f);
	}
	// if(self.yaw_speed <=0) self.yaw_speed = self.speed;
	if (E (G->self)->yaw_speed <= 0.0f)
	{
		t1 = QF (QCPP_ADDRESS (G->self, fld::yaw_speed, 522353));
		QCPP_STOREP (QI (t1), QI (E (G->self)->speed));
	}
	// if (!self.wait) self.wait = 5;  // 5 seconds before closing
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 5.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 2.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	game::self ().set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// self.ad_dest0 = self.origin;
	game::self ().set (&qfields::ad_dest0, E (G->self)->origin);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, E (G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.message != "") self.touch = ad_func_door_secret_touch;
	if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
	{
		game::self ().set (&qfields::touch, G->ad_func_door_secret_touch);
	}
	// self.blocked = ad_func_door_secret_blocked;
	game::self ().set (&qfields::blocked, G->ad_func_door_secret_blocked);
	// if (self.targetname == "" && !(self.spawnflags & ad_SECRET_NO_SHOOT)) {
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty) && !(float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.spawnflags = self.spawnflags | ad_SECRET_ALWAYS_SHOOT;
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.spawnflags & ad_SECRET_ALWAYS_SHOOT) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.health = self.max_health = 1;
		game::self ().set (&qfields::max_health, 1.0f);
		game::self ().set (&qfields::health, 1.0f);
		// self.takedamage = ad_DAMAGE_YES;
		game::self ().set (&qfields::takedamage, G->TRUE_);
		// self.ad_th_die = ad_func_door_secret_killed;
		game::self ().set (&qfields::ad_th_die, G->ad_func_door_secret_killed);
	}
	// self.lip = 1 - (self.spawnflags & ad_SECRET_1ST_LEFT); // 1 or -1
	game::self ().set (&qfields::lip, 1.0f - (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	// if (!self.t_width) {
	if (!QI (E (G->self)->t_width))
	{
		// if (self.spawnflags & ad_SECRET_1ST_DOWN) self. t_width = fabs(v_up * self.size);
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			game::self ().set (&qfields::t_width, qbi::fabs (qdot (G->v_up, E (G->self)->size)));
			// else self. t_width = fabs(v_right * self.size);
		}
		else
		{
			game::self ().set (&qfields::t_width, qbi::fabs (qdot (G->v_right, E (G->self)->size)));
			// if (self.spawnflags & ad_SECRET_1ST_DOWN) self.dest1 = self.origin - v_up * self.t_width;
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		v0 = E (G->self)->origin - (G->v_up * E (G->self)->t_width);
		game::self ().set (&qfields::dest1, v0);
		// else self.dest1 = self.origin + v_right * (self.t_width * self.lip);
	}
	else
	{
		v0 = E (G->self)->origin + (G->v_right * (E (G->self)->t_width * E (G->self)->lip));
		game::self ().set (&qfields::dest1, v0);
		// if (!self.t_length) self.t_length = fabs(self.movedir * self.size);
	}
	if (!QI (E (G->self)->t_length))
	{
		game::self ().set (&qfields::t_length, qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)));
	}
	// self.dest2 = self.dest1 + self.movedir * self.t_length;
	v0 = E (G->self)->dest1 + (E (G->self)->movedir * E (G->self)->t_length);
	game::self ().set (&qfields::dest2, v0);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_door_secret_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_door_secret_on);
	// self.ad_estate_off = ad_func_door_secret_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_door_secret_off);
	// self.ad_estate_use = ad_func_door_secret_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_door_secret_use);
	// self.ad_estate_reset = ad_func_door_secret_reset;
	game::self ().set (&qfields::ad_estate_reset, G->ad_func_door_secret_reset);
	// self.ad_estate_disable = ad_func_door_secret_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_func_door_secret_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_door_secret_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_touch (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_done ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_done (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move6 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move5 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move4 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move3 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move2 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_move1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_move1 (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_use ();
	QCPP_DONEG ();
}
void ad_func_door_secret_killed ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_killed ();
	QCPP_DONEG ();
}
void ad_func_door_secret_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_disable (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_secret_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_reset ();
	QCPP_DONEG ();
}
void ad_func_door_secret_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret_blocked ();
	QCPP_DONEG ();
}
void ad_func_door_secret ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_secret ();
	QCPP_DONEG ();
}
} // namespace qct
