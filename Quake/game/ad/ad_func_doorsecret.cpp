// ad_func_doorsecret.cpp -- the game code of QuakeC's ad/ad_func_doorsecret.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int mdl = 496;
constexpr int yaw_speed = 86;
} // namespace fld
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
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
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	if (self->message.id ())
	{
		qc::ad_centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, self->noise, self->volume, qk::ATTN_NORM);
	}
}

// ad/ad_func_doorsecret.qc:74
void ad_func_door_secret_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_done);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_SECRET_ALWAYS_SHOOT) != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
}

// ad/ad_func_doorsecret.qc:84
void ad_func_door_secret_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move6);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->ad_dest0, self->speed, game::Fn (fnum::ad_func_door_secret_done));
}

// ad/ad_func_doorsecret.qc:93
void ad_func_door_secret_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move5);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_func_door_secret_move6));
	qc::sound (self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
}

// ad/ad_func_doorsecret.qc:103
void ad_func_door_secret_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move4);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->dest1, self->yaw_speed, game::Fn (fnum::ad_func_door_secret_move5));
}

// ad/ad_func_doorsecret.qc:112
void ad_func_door_secret_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move3);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
	if (!QI ((float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE)))
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		self.set (&qfields::think, game::Fn (fnum::ad_func_door_secret_move4));
	}
}

// ad/ad_func_doorsecret.qc:124
void ad_func_door_secret_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move2);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->dest2, self->yaw_speed, game::Fn (fnum::ad_func_door_secret_move3));
}

// ad/ad_func_doorsecret.qc:133
void ad_func_door_secret_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_move1);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_func_door_secret_move2));
	qc::sound (self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
}

// ad/ad_func_doorsecret.qc:142
void ad_func_door_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->state != qk::STATE_BOTTOM)
	{
		return;
	}
	game::self ().set (&qfields::state, qk::STATE_UP);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::message, G->ad_string_null);
	qc::ad_SUB_UseTargets ();
	qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
	qc::ad_SUB_CalcMove (game::self (), E (G->self)->dest1, E (G->self)->speed, game::Fn (fnum::ad_func_door_secret_move1));
	qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise2.bits ())), E (G->self)->volume, qk::ATTN_NORM);
}

// ad/ad_func_doorsecret.qc:170
void ad_func_door_secret_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_killed);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::ad_func_door_secret_use ();
}

// ad/ad_func_doorsecret.qc:177
void ad_func_door_secret_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->mdl);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if ((float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE) != 0.0f)
	{
		if (self->state == qk::STATE_TOP)
		{
			self.set (&qfields::max_health, 0.0f);
		}
	}
	else
	{
		bi::setorigin (self, self->ad_dest0);
		self.set (&qfields::state, qk::STATE_BOTTOM);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	}
	if (self->max_health > 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// ad/ad_func_doorsecret.qc:211
void ad_func_door_secret_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), self->volume, qk::ATTN_NORM);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	if ((float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE) != 0.0f)
	{
		if (!(self->state == qk::STATE_TOP))
		{
			return;
		}
		bi::setorigin (self, self->dest2);
		return;
	}
	bi::setorigin (self, self->ad_dest0);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// ad/ad_func_doorsecret.qc:240
void ad_func_door_secret_disable (Ent self)
{
	const FnFrame frame (fnum::ad_func_door_secret_disable);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
}

// ad/ad_func_doorsecret.qc:247
void ad_func_door_secret_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_reset);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		return;
	}
	bi::setorigin (G->self, E (G->self)->ad_dest0);
	game::self ().set (&qfields::state, qk::STATE_BOTTOM);
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	QCALLD (E (G->self)->ad_estate_on);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_func_doorsecret.qc:265
void ad_func_door_secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret_blocked);
	if (E (G->self)->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
}

// ad/ad_func_doorsecret.qc:274
void ad_func_door_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_secret);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	if (QCPP_SEQ (E (G->self)->noise2, qstr::empty))
	{
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	if (QCPP_SEQ (E (G->self)->noise3, qstr::empty))
	{
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
	}
	if (E (G->self)->sounds == 0.0f || E (G->self)->sounds == 3.0f)
	{
		game::self ().set (&qfields::noise1, qstr::doors_basesec2_wav);
		game::self ().set (&qfields::noise2, qstr::doors_basesec1_wav);
		game::self ().set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	else if (E (G->self)->sounds == 1.0f)
	{
		game::self ().set (&qfields::noise1, qstr::doors_latch2_wav);
		game::self ().set (&qfields::noise2, qstr::doors_winch2_wav);
		game::self ().set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	else if (E (G->self)->sounds == 2.0f)
	{
		game::self ().set (&qfields::noise1, qstr::doors_airdoor2_wav);
		game::self ().set (&qfields::noise2, qstr::doors_airdoor1_wav);
		game::self ().set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	switch (qcpp_case (E (G->self)->ad_locksounds))
	{
		case 1:
			game::self ().set (&qfields::noise, qstr::doors_rattle1_wav);
			break;
		case 2:
			game::self ().set (&qfields::noise, qstr::doors_rattle2_wav);
			break;
		case 3:
			game::self ().set (&qfields::noise, qstr::doors_rattle6_wav);
			break;
		case 13:
			game::self ().set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
		case 14:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
		case 16:
			game::self ().set (&qfields::noise, qstr::misc_secret3_wav);
			break;
		case 21:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech1_wav);
			break;
		case 22:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech2_wav);
			break;
		case 23:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech3_wav);
			break;
		case 24:
			game::self ().set (&qfields::noise, qstr::doors_rattle_tech4_wav);
			break;
	}
	bi::precache_sound (E (G->self)->noise);
	bi::precache_sound (E (G->self)->noise1);
	bi::precache_sound (E (G->self)->noise2);
	bi::precache_sound (E (G->self)->noise3);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCSECDOOR);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	float t1 = QF (QCPP_ADDRESS (G->self, fld::mdl, 522327));
	QCPP_STOREP (QI (t1), E (G->self)->model);
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	if (qc::ad_CheckZeroVector (E (G->self)->angles) != 0.0f)
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	// Setup move direction base on angles
	qc::ad_SetMovedir (game::self ());
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_e4m2_bsp))
	{
		game::self ().set (&qfields::speed, 50.0f);
	}
	// Movement speed (per phase)
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 50.0f);
	}
	if (E (G->self)->yaw_speed <= 0.0f)
	{
		QSETF (G->self, fld::yaw_speed, 522353, E (G->self)->speed);
	}
	// 5 seconds before closing
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 5.0f);
	}
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 2.0f);
	}
	game::self ().set (&qfields::state, qk::STATE_BOTTOM);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
	game::self ().set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (G->self, E (G->self)->mdl);
	game::self ().set (&qfields::ad_dest0, E (G->self)->origin);
	bi::setorigin (G->self, E (G->self)->origin);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_door_secret_touch));
	}
	game::self ().set (&qfields::blocked, game::Fn (fnum::ad_func_door_secret_blocked));
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty) && !(float)((int)E (G->self)->spawnflags & (int)qk::SECRET_NO_SHOOT))
	{
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_SECRET_ALWAYS_SHOOT));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_SECRET_ALWAYS_SHOOT) != 0.0f)
	{
		game::self ().set (&qfields::max_health, 1.0f);
		game::self ().set (&qfields::health, 1.0f);
		game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
		game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_func_door_secret_killed));
	}
	// 1 or -1
	game::self ().set (&qfields::lip, 1.0f - (float)((int)E (G->self)->spawnflags & (int)qk::SECRET_1ST_LEFT));
	if (!QI (E (G->self)->t_width))
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::SECRET_1ST_DOWN) != 0.0f)
		{
			game::self ().set (&qfields::t_width, qbi::fabs (qdot (G->v_up, E (G->self)->size)));
		}
		else
		{
			game::self ().set (&qfields::t_width, qbi::fabs (qdot (G->v_right, E (G->self)->size)));
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::SECRET_1ST_DOWN) != 0.0f)
	{
		game::self ().set (&qfields::dest1, E (G->self)->origin - (G->v_up * E (G->self)->t_width));
	}
	else
	{
		game::self ().set (&qfields::dest1, E (G->self)->origin + (G->v_right * (E (G->self)->t_width * E (G->self)->lip)));
	}
	if (!QI (E (G->self)->t_length))
	{
		game::self ().set (&qfields::t_length, qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)));
	}
	game::self ().set (&qfields::dest2, E (G->self)->dest1 + (E (G->self)->movedir * E (G->self)->t_length));
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_door_secret_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_door_secret_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_door_secret_use));
	game::self ().set (&qfields::ad_estate_reset, game::Fn (fnum::ad_func_door_secret_reset));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_door_secret_disable));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
