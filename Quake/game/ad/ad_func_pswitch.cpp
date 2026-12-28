// ad_func_pswitch.cpp -- the game code of QuakeC's ad/ad_func_pswitch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_func_pswitch.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int oldorigin = 13;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_pswitch_ready = 11077;
constexpr int ad_func_pswitch_return = 11078;
constexpr int ad_func_pswitch_finished = 11079;
constexpr int ad_func_pswitch_use = 11080;
constexpr int ad_func_pswitch_on = 11081;
constexpr int ad_func_pswitch_off = 11082;
constexpr int ad_func_pressureswitch = 11083;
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
constexpr game::StrImm starting_disabled_with_no_targetname_nl {68419}; // "......... Starting DISABLED with no targetname!\n"
constexpr game::StrImm starting_off_with_no_targetname_nl {68420}; // "......... Starting OFF with no targetname!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_pswitch.qc:47
void ad_func_pswitch_ready (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_ready);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::state, qk::STATE_UP);
}

// ad/ad_func_pswitch.qc:57
void ad_func_pswitch_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_return);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	if (self->state == qk::STATE_DOWN)
	{
		if (self->ad_presstimersound < G->time)
		{
			self.set (&qfields::ad_presstimersound, G->time + 1.0f);
			qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
		}
		self.set (&qfields::ltime, G->time);
		self.set (&qfields::state, qk::ad_STATE_MOVING);
		qc::ad_SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::ad_func_pswitch_ready));
	}
}

// ad/ad_func_pswitch.qc:76
void ad_func_pswitch_finished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_finished);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		// msg_entity = self; (the message is everyone's)
		qc::WriteByte (to::everyone (), qk::ad_SVC_CENTERPRINT);
		qc::WriteString (to::everyone (), self->message);
		if (self->wait < 0.0f)
		{
			self.set (&qfields::message, qstr::empty);
		}
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, G->world);
		if (self->wait < 0.0f)
		{
			self.set (&qfields::target, qstr::empty);
		}
	}
	self.set (&qfields::frame, 1.0f);
	self.set (&qfields::state, qk::STATE_DOWN);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_pswitch_return));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// ad/ad_func_pswitch.qc:104
void ad_func_pswitch_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->state == qk::ad_STATE_MOVING)
	{
		return;
	}
	if (self->state == qk::STATE_UP)
	{
		if (self->ad_presstimersound < G->time)
		{
			self.set (&qfields::ad_presstimersound, G->time + 1.0f);
			qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
		}
		self.set (&qfields::ltime, G->time);
		self.set (&qfields::state, qk::ad_STATE_MOVING);
		qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_pswitch_finished));
		return;
	}
	if (self->state == qk::STATE_DOWN)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_func_pswitch_return));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
	}
}

// ad/ad_func_pswitch.qc:132
void ad_func_pswitch_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_on);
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
	self.set (&qfields::state, qk::STATE_UP);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::frame, 0.0f);
}

// ad/ad_func_pswitch.qc:154
void ad_func_pswitch_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	bi::setorigin (self, self->pos1);
	self.set (&qfields::state, qk::STATE_UP);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::frame, 0.0f);
}

// ad/ad_func_pswitch.qc:173
void ad_func_pressureswitch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pressureswitch);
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
	if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
	{
		game::self ().set (&qfields::noise1, E (G->self)->noise);
	}
	bi::precache_sound (E (G->self)->noise1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCPSWITCH);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::mdl, E (G->self)->model);
	game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 4.0f);
	}
	game::self ().set (&qfields::state, qk::STATE_UP);
	game::self ().set (&qfields::max_health, 0.0f);
	game::self ().set (&qfields::health, 0.0f);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::wait, -1.0f);
	game::self ().set (&qfields::ad_presstimersound, 0.0f);
	game::self ().set (&qfields::ad_presstype, 0.0f);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
	game::self ().set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (G->self, E (G->self)->mdl);
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	glm::vec3 v0 = E (G->self)->pos1;
	glm::vec3 v1 = E (G->self)->movedir;
	v0 = v0 + (v1 * (qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)) - E (G->self)->lip));
	game::self ().set (&qfields::pos2, v0);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BUTTON_STARTDIS) &&
	    QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 523321, QV (OFS_RETURN));
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) && QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 523341, QV (OFS_RETURN));
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_pswitch_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_pswitch_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_pswitch_use));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
