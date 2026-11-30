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
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_func_doorsecret.qc:57
void ad_func_door_secret_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_touch, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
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
		qc::ad_centerprint(G->other.ofs (), QI(self->message.bits ()));
		// sound (other, ad_CHAN_BODY, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), self->volume, G->TRUE_);
	}
	// };
}

// ad/ad_func_doorsecret.qc:74
void ad_func_door_secret_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_done, 5);
	const Ent self = game::self ();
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:84
void ad_func_door_secret_move6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move6, 3);
	const Ent self = game::self ();
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.ad_dest0, self.speed, ad_func_door_secret_done);
	qc::ad_SUB_CalcMove(self->ad_dest0, self->speed, G->ad_func_door_secret_done.num ());
	// };
}

// ad/ad_func_doorsecret.qc:93
void ad_func_door_secret_move5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move5, 3);
	const Ent self = game::self ();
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:103
void ad_func_door_secret_move4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move4, 3);
	const Ent self = game::self ();
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest1, self.yaw_speed, ad_func_door_secret_move5);
	qc::ad_SUB_CalcMove(self->dest1, self->yaw_speed, G->ad_func_door_secret_move5.num ());
	// };
}

// ad/ad_func_doorsecret.qc:112
void ad_func_door_secret_move3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move3, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
	// if (!(self.spawnflags & ad_SECRET_OPEN_ONCE)) {
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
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
void ad_func_door_secret_move2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move2, 3);
	const Ent self = game::self ();
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
	// ad_SUB_CalcMove(self.dest2, self.yaw_speed, ad_func_door_secret_move3);
	qc::ad_SUB_CalcMove(self->dest2, self->yaw_speed, G->ad_func_door_secret_move3.num ());
	// };
}

// ad/ad_func_doorsecret.qc:133
void ad_func_door_secret_move1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move1, 3);
	const Ent self = game::self ();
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:142
void ad_func_door_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state != ad_STATE_BOTTOM) return;
	if (E(G->self)->state != G->TRUE_)
	{
		return;
	}
	// self.state = ad_STATE_UP;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.message = ad_string_null;
	game::self ().set (&qfields::message, G->ad_string_null);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// sound(self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise1.bits ()), E(G->self)->volume, G->TRUE_);
	// self.nextthink = self.ltime + 0.1;
	game::self ().set (&qfields::nextthink, E(G->self)->ltime + 0.100000001f);
	// ad_SUB_CalcMove(self.dest1, self.speed, ad_func_door_secret_move1);
	qc::ad_SUB_CalcMove(E(G->self)->dest1, E(G->self)->speed, G->ad_func_door_secret_move1.num ());
	// sound(self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise2.bits ()), E(G->self)->volume, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:170
void ad_func_door_secret_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_killed, 4);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E(G->self)->max_health);
	// ad_func_door_secret_use ();
	qc::ad_func_door_secret_use();
	// };
}

// ad/ad_func_doorsecret.qc:177
void ad_func_door_secret_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_on, 3);
	const Ent self = game::self ();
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
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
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
		QBUILTIN(qb::setorigin, G->self, self->ad_dest0);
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
void ad_func_door_secret_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_off, 3);
	const Ent self = game::self ();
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
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, self->volume, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// if ( self.spawnflags & ad_SECRET_OPEN_ONCE ) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state == ad_STATE_TOP) setorigin(self, self.dest2);
		if (!(self->state == G->cVR_OffHand)) goto s522148;
		QBUILTIN(qb::setorigin, G->self, self->dest2);
		// };
		return;
	}
	// setorigin(self, self.ad_dest0);
	QBUILTIN(qb::setorigin, G->self, self->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// };
s522148:
}

// ad/ad_func_doorsecret.qc:240
void ad_func_door_secret_disable ()
{
	const FnFrame frame (fnum::ad_func_door_secret_disable, 3);
	const Ent self = game::self ();
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// ad/ad_func_doorsecret.qc:247
void ad_func_door_secret_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_reset, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// setorigin(self, self.ad_dest0);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_dest0);
	// self.state = ad_STATE_BOTTOM;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.ad_estate = ad_ESTATE_OFF;
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_func_doorsecret.qc:265
void ad_func_door_secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_blocked, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_finished = time + 0.5;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->TRUE_);
	// };
}

// ad/ad_func_doorsecret.qc:274
void ad_func_door_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.sounds == 0 || self.sounds == 3) {
	if (E(G->self)->sounds == 0.0f || E(G->self)->sounds == 3.0f)
	{
		// self.noise1 = "doors/basesec2.wav";
		game::self ().set (&qfields::noise1, game::Str (QSTR(56713, "doors/basesec2.wav")));
		// self.noise2 = "doors/basesec1.wav";
		game::self ().set (&qfields::noise2, game::Str (QSTR(56712, "doors/basesec1.wav")));
		// self.noise3 = "doors/basesec2.wav";
		game::self ().set (&qfields::noise3, game::Str (QSTR(56713, "doors/basesec2.wav")));
		// else if (self.sounds == 1) {
	}
	else if (E(G->self)->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		game::self ().set (&qfields::noise1, game::Str (QSTR(56708, "doors/latch2.wav")));
		// self.noise2 = "doors/winch2.wav";
		game::self ().set (&qfields::noise2, game::Str (QSTR(56709, "doors/winch2.wav")));
		// self.noise3 = "doors/drclos4.wav";
		game::self ().set (&qfields::noise3, game::Str (QSTR(55537, "doors/drclos4.wav")));
		// else if (self.sounds == 2) {
	}
	else if (E(G->self)->sounds == 2.0f)
	{
		// self.noise1 = "doors/airdoor2.wav";
		game::self ().set (&qfields::noise1, game::Str (QSTR(56711, "doors/airdoor2.wav")));
		// self.noise2 = "doors/airdoor1.wav";
		game::self ().set (&qfields::noise2, game::Str (QSTR(56710, "doors/airdoor1.wav")));
		// self.noise3 = "doors/airdoor2.wav";
		game::self ().set (&qfields::noise3, game::Str (QSTR(56711, "doors/airdoor2.wav")));
	}
	// if (self.noise == "") self.noise = ad_SOUND_TALK;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	// if (self.ad_locksounds == 1) self.noise = "doors/rattle1.wav";
	switch (qcpp_case(E(G->self)->ad_locksounds))
	{
	case 1:
		game::self ().set (&qfields::noise, game::Str (QSTR(68396, "doors/rattle1.wav")));
		// else if (self.ad_locksounds == 2) self.noise = "doors/rattle2.wav";
		break;
	case 2:
		game::self ().set (&qfields::noise, game::Str (QSTR(68397, "doors/rattle2.wav")));
		// else if (self.ad_locksounds == 3) self.noise = "doors/rattle6.wav";
		break;
	case 3:
		game::self ().set (&qfields::noise, game::Str (QSTR(68398, "doors/rattle6.wav")));
		// else if (self.ad_locksounds == 13) self.noise = "misc/trigger1.wav";
		break;
	case 13:
		game::self ().set (&qfields::noise, game::Str (QSTR(56846, "misc/trigger1.wav")));
		// else if (self.ad_locksounds == 14) self.noise = ad_SOUND_EMPTY;
		break;
	case 14:
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		// else if (self.ad_locksounds == 16) self.noise = "misc/secret3.wav";
		break;
	case 16:
		game::self ().set (&qfields::noise, game::Str (QSTR(66953, "misc/secret3.wav")));
		// else if (self.ad_locksounds == 21) self.noise = "doors/rattle_tech1.wav";
		break;
	case 21:
		game::self ().set (&qfields::noise, game::Str (QSTR(68399, "doors/rattle_tech1.wav")));
		// else if (self.ad_locksounds == 22) self.noise = "doors/rattle_tech2.wav";
		break;
	case 22:
		game::self ().set (&qfields::noise, game::Str (QSTR(68400, "doors/rattle_tech2.wav")));
		// else if (self.ad_locksounds == 23) self.noise = "doors/rattle_tech3.wav";
		break;
	case 23:
		game::self ().set (&qfields::noise, game::Str (QSTR(68401, "doors/rattle_tech3.wav")));
		// else if (self.ad_locksounds == 24) self.noise = "doors/rattle_tech4.wav";
		break;
	case 24:
		game::self ().set (&qfields::noise, game::Str (QSTR(68402, "doors/rattle_tech4.wav")));
		break;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, E(G->self)->noise3.bits ());
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCSECDOOR;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCSECDOOR);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	t1 = QF(QCPP_ADDRESS(G->self, fld::mdl, 522327));
	QCPP_STOREP(QI(t1), E(G->self)->model);
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E(G->self)->angles);
	// if (ad_CheckZeroVector(self.angles)) self.angles = '0 360 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::angles, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// ad_SetMovedir (); // Setup move direction base on angles
	qc::ad_SetMovedir();
	// if (world.model == "maps/e4m2.bsp") self.speed = 50;
	if (QCPP_SEQ(E(G->world)->model, QSTR(68416, "maps/e4m2.bsp")))
	{
		game::self ().set (&qfields::speed, 50.0f);
	}
	// if(self.speed <=0) self.speed = 50; // Movement speed (per phase)
	if (E(G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 50.0f);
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
		game::self ().set (&qfields::wait, 5.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI(E(G->self)->dmg))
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
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// self.ad_dest0 = self.origin;
	game::self ().set (&qfields::ad_dest0, E(G->self)->origin);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.message != "") self.touch = ad_func_door_secret_touch;
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::touch, G->ad_func_door_secret_touch);
	}
	// self.blocked = ad_func_door_secret_blocked;
	game::self ().set (&qfields::blocked, G->ad_func_door_secret_blocked);
	// if (self.targetname == "" && !(self.spawnflags & ad_SECRET_NO_SHOOT)) {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")) && !(float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.spawnflags = self.spawnflags | ad_SECRET_ALWAYS_SHOOT;
		game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.spawnflags & ad_SECRET_ALWAYS_SHOOT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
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
	game::self ().set (&qfields::lip, 1.0f - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	// if (!self.t_width) {
	if (!QI(E(G->self)->t_width))
	{
		// if (self.spawnflags & ad_SECRET_1ST_DOWN) self. t_width = fabs(v_up * self.size);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_up, E(G->self)->size));
			game::self ().set (&qfields::t_width, F(OFS_RETURN));
			// else self. t_width = fabs(v_right * self.size);
		}
		else
		{
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_right, E(G->self)->size));
			game::self ().set (&qfields::t_width, F(OFS_RETURN));
			// if (self.spawnflags & ad_SECRET_1ST_DOWN) self.dest1 = self.origin - v_up * self.t_width;
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		v0 = E(G->self)->origin - (G->v_up * E(G->self)->t_width);
		game::self ().set (&qfields::dest1, v0);
		// else self.dest1 = self.origin + v_right * (self.t_width * self.lip);
	}
	else
	{
		v0 = E(G->self)->origin + (G->v_right * (E(G->self)->t_width * E(G->self)->lip));
		game::self ().set (&qfields::dest1, v0);
		// if (!self.t_length) self.t_length = fabs(self.movedir * self.size);
	}
	if (!QI(E(G->self)->t_length))
	{
		F(OFS_RETURN) = qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size));
		game::self ().set (&qfields::t_length, F(OFS_RETURN));
	}
	// self.dest2 = self.dest1 + self.movedir * self.t_length;
	v0 = E(G->self)->dest1 + (E(G->self)->movedir * E(G->self)->t_length);
	game::self ().set (&qfields::dest2, v0);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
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
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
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
