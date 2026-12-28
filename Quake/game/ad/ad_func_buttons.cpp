// ad_func_buttons.cpp -- the game code of QuakeC's ad/ad_func_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int angles_y = 20;
constexpr int oldorigin = 13;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_button_angletarget = 11063;
constexpr int ad_func_button_final_setup = 11064;
constexpr int ad_func_button_done = 11065;
constexpr int ad_func_button_return = 11066;
constexpr int ad_func_button_wait = 11067;
constexpr int ad_func_button_fire = 11068;
constexpr int ad_func_button_use = 11069;
constexpr int ad_func_button_touch = 11070;
constexpr int ad_func_button_killed = 11071;
constexpr int ad_func_button_blocked = 11072;
constexpr int ad_func_button_on = 11073;
constexpr int ad_func_button_off = 11074;
constexpr int ad_func_button_disable = 11075;
constexpr int ad_func_button = 11076;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm buttons_airbut1_wav {56434}; // "buttons/airbut1.wav"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm buttons_switch04_wav {56437}; // "buttons/switch04.wav"
constexpr game::StrImm buttons_switch21_wav {56435}; // "buttons/switch21.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm starting_disabled_with_no_targetname_nl {68417}; // "........ Starting DISABLED with no targetname!\n"
constexpr game::StrImm starting_off_with_no_targetname_nl {68418}; // "........ Starting OFF with no targetname!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_buttons.qc:47
void ad_func_button_angletarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_angletarget);
	glm::vec3 v0;
	qc::ad_TargetMovedir (self, self, 1.0f);
	self.set (&qfields::dest2, self->oldorigin);
	if (self->height != 0.0f)
	{
		self.set (&qfields::dest2, self->dest2 - (self->size * 0.5f));
		self.set (&qfields::movedir, qbi::normalize (self->dest1 - self->dest2));
		v0 = self->pos1 + (self->movedir * self->height);
		self.set (&qfields::pos2, v0);
		return;
	}
	v0 = self->pos1 + (self->dest1 - self->dest2);
	self.set (&qfields::pos2, v0 + (self->size * 0.5f));
}

// ad/ad_func_buttons.qc:74
void ad_func_button_final_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_final_setup);
	if (QI (QCPP_SNE (E (G->self)->ad_angletarget, qstr::empty)))
	{
		qc::ad_func_door_angletarget (game::self ());
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BUTTON_STARTDIS) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_disable);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_LOWER) != 0.0f)
	{
		if (E (G->self)->ad_estate == 1.0f)
		{
			QCALLD (E (G->self)->ad_estate_on);
			return;
		}
		if (E (G->self)->ad_estate == 2.0f)
		{
			game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
			QCALLD (E (G->self)->ad_estate_off);
			return;
		}
		if (!(E (G->self)->ad_estate == 4.0f))
		{
			return;
		}
		QCALLD (E (G->self)->ad_estate_disable);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func_buttons.qc:105
void ad_func_button_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_done);
	// use normal textures
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if (self->health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// ad/ad_func_buttons.qc:115
void ad_func_button_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_return);
	self.set (&qfields::state, qk::STATE_DOWN);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->noise1.id ())
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
	}
	qc::ad_SUB_CalcMove (self, self->pos1, self->yaw_speed, game::Fn (fnum::ad_func_button_done));
}

// ad/ad_func_buttons.qc:129
void ad_func_button_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_wait);
	const Ent self = game::self ();
	self.set (&qfields::state, qk::STATE_TOP);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, self->ltime + self->wait);
	self.set (&qfields::think, game::Fn (fnum::ad_func_button_return));
	G->ad_activator = self->enemy;
	qc::ad_SUB_UseTargets ();
	// use alternate textures
	self.set (&qfields::frame, 1.0f);
}

// ad/ad_func_buttons.qc:144
void ad_func_button_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_fire);
	glm::vec3 v0;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->state == qk::STATE_UP || self->state == qk::STATE_TOP)
	{
		return;
	}
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_angletarget));
		self.set (&qfields::dest1, qc::ad_bmodel_origin (self));
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest2, qc::ad_bmodel_origin (self->ad_movetarget));
		}
		else
		{
			v0 = E (self->ad_movetarget)->origin;
			self.set (&qfields::dest2, v0);
		}
		v0 = self->pos1 + (self->dest2 - self->dest1);
		self.set (&qfields::pos2, v0 + (self->size * 0.5f));
	}
	self.set (&qfields::state, qk::STATE_UP);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_button_wait));
}

// ad/ad_func_buttons.qc:168
void ad_func_button_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::enemy, G->other);
	qc::ad_func_button_fire (game::self ());
}

// ad/ad_func_buttons.qc:184
void ad_func_button_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_touch);
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	self.set (&qfields::enemy, G->other);
	qc::ad_func_button_fire (self);
}

// ad/ad_func_buttons.qc:194
void ad_func_button_killed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_killed);
	self.set (&qfields::enemy, G->ad_damage_attacker);
	self.set (&qfields::health, self->max_health);
	// wil be reset upon return
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::ad_func_button_fire (self);
}

// ad/ad_func_buttons.qc:204
void ad_func_button_blocked ()
{
	const FnFrame frame (fnum::ad_func_button_blocked);
}

// ad/ad_func_buttons.qc:208
void ad_func_button_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->mdl);
	bi::setorigin (self, self->pos1);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::frame, 0.0f);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_func_button_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// ad/ad_func_buttons.qc:236
void ad_func_button_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), self->volume, qk::ATTN_NORM);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	bi::setorigin (self, self->pos1);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::frame, 0.0f);
}

// ad/ad_func_buttons.qc:256
void ad_func_button_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_disable);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::frame, 1.0f);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_button_wait));
}

// ad/ad_func_buttons.qc:267
void ad_func_button ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 0:
			game::self ().set (&qfields::noise, qstr::buttons_airbut1_wav);
			break;
		case 1:
			game::self ().set (&qfields::noise, qstr::buttons_switch21_wav);
			break;
		case 2:
			game::self ().set (&qfields::noise, qstr::buttons_switch02_wav);
			break;
		case 3:
			game::self ().set (&qfields::noise, qstr::buttons_switch04_wav);
			break;
		case 4:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
	}
	bi::precache_sound (E (G->self)->noise);
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCBUTTON);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::mdl, E (G->self)->model);
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 522872, 360.0f);
	}
	// Setup move direction base on angles
	qc::ad_SetMovedir (game::self ());
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, E (G->self)->speed);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 4.0f);
	}
	game::self ().set (&qfields::state, qk::STATE_BOTTOM);
	game::self ().set (&qfields::solid, qk::SOLID_BSP);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setorigin (G->self, E (G->self)->origin);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 522913, QV (OFS_RETURN));
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (E (G->self)->height > 0.0f)
	{
		game::self ().set (&qfields::pos2, E (G->self)->pos1 + (E (G->self)->movedir * E (G->self)->height));
	}
	else
	{
		glm::vec3 v0 = E (G->self)->pos1;
		glm::vec3 v1 = E (G->self)->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)) - E (G->self)->lip));
		game::self ().set (&qfields::pos2, v0);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BUTTON_STARTDIS) &&
	    QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) && QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	if (E (G->self)->health != 0.0f)
	{
		game::self ().set (&qfields::max_health, E (G->self)->health);
		game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_func_button_killed));
		game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	else
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_button_touch));
		qc::VR_AD_ButtonSpawned (game::self ());
	}
	game::self ().set (&qfields::blocked, game::Fn (fnum::ad_func_button_blocked));
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_button_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_button_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_button_use));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_button_disable));
	if (QI (QCPP_SNE (E (G->self)->ad_angletarget, qstr::empty)))
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_func_button_final_setup));
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
		return;
	}
	qc::ad_func_button_final_setup ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
