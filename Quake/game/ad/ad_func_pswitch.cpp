// ad_func_pswitch.cpp -- the game code of QuakeC's ad/ad_func_pswitch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_func_pswitch.qc:57
void ad_func_pswitch_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_return);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.state == ad_STATE_DOWN) {
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_presstimersound < time) {
		if (self->ad_presstimersound < G->time)
		{
			// self.ad_presstimersound = time + 1;
			self.set (&qfields::ad_presstimersound, G->time + 1.0f);
			// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
		}
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// self.state = ad_STATE_MOVING;
		self.set (&qfields::state, G->AID_PLASMA_);
		// ad_SUB_CalcMove (self.pos1, self.speed, ad_func_pswitch_ready);
		qc::ad_SUB_CalcMove (self, self->pos1, self->speed, G->ad_func_pswitch_ready);
	}
	// };
}

// ad/ad_func_pswitch.qc:76
void ad_func_pswitch_finished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_finished);
	const Ent self = game::self ();
	// if (self.message != "") {
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		// msg_entity = self; (the message is everyone's)
		// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
		qc::WriteByte (to::everyone (), G->IID_CELLS_);
		// WriteString (ad_MSG_ALL, self.message);
		qc::WriteString (to::everyone (), self->message);
		// if (self.wait < 0) self.message = "";
		if (self->wait < 0.0f)
		{
			self.set (&qfields::message, qstr::empty);
		}
		// if (self.target != "") {
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// ad_trigger_strs(self.target, world);
		qc::ad_trigger_strs (self->target, G->world);
		// if (self.wait < 0) self.target = "";
		if (self->wait < 0.0f)
		{
			self.set (&qfields::target, qstr::empty);
		}
		// self.frame = 1;
	}
	self.set (&qfields::frame, 1.0f);
	// self.state = ad_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.think = ad_func_pswitch_return;
	self.set (&qfields::think, G->ad_func_pswitch_return);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// ad/ad_func_pswitch.qc:104
void ad_func_pswitch_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_MOVING) return;
	if (self->state == G->AID_PLASMA_)
	{
		return;
	}
	// if (self.state == ad_STATE_UP) {
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_presstimersound < time) {
		if (self->ad_presstimersound < G->time)
		{
			// self.ad_presstimersound = time + 1;
			self.set (&qfields::ad_presstimersound, G->time + 1.0f);
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
		}
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// self.state = ad_STATE_MOVING;
		self.set (&qfields::state, G->AID_PLASMA_);
		// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_pswitch_finished);
		qc::ad_SUB_CalcMove (self, self->pos2, self->speed, G->ad_func_pswitch_finished);
		// };
		return;
	}
	// else if (self.state == ad_STATE_DOWN) {
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.think = ad_func_pswitch_return;
		self.set (&qfields::think, G->ad_func_pswitch_return);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
	}
	// };
}

// ad/ad_func_pswitch.qc:132
void ad_func_pswitch_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_on);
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
	// setorigin(self, self.pos1);
	bi::setorigin (self, self->pos1);
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// };
}

// ad/ad_func_pswitch.qc:154
void ad_func_pswitch_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pswitch_off);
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
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// setorigin(self, self.pos1);
	bi::setorigin (self, self->pos1);
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// };
}

// ad/ad_func_pswitch.qc:173
void ad_func_pressureswitch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pressureswitch);
	float t0;
	int t1;
	glm::vec3 v0, v1;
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
	// if (self.sounds == 0) self.noise = "buttons/airbut1.wav";
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 0:
			game::self ().set (&qfields::noise, qstr::buttons_airbut1_wav);
			// else if (self.sounds == 1) self.noise = "buttons/switch21.wav";
			break;
		case 1:
			game::self ().set (&qfields::noise, qstr::buttons_switch21_wav);
			// else if (self.sounds == 2) self.noise = "buttons/switch02.wav";
			break;
		case 2:
			game::self ().set (&qfields::noise, qstr::buttons_switch02_wav);
			// else if (self.sounds == 3) self.noise = "buttons/switch04.wav";
			break;
		case 3:
			game::self ().set (&qfields::noise, qstr::buttons_switch04_wav);
			// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
			break;
		case 4:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (self.noise1 == "") self.noise1 = self.noise;
	if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
	{
		game::self ().set (&qfields::noise1, E (G->self)->noise);
	}
	// precache_sound (self.noise1);
	bi::precache_sound (E (G->self)->noise1);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// self.ad_classtype = ad_CT_FUNCPSWITCH;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCPSWITCH);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E (G->self)->model);
	// self.movedir = '0 0 -1';
	game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (!self.speed) self.speed = 40;
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	// if (!self.lip) self.lip = 4;
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 4.0f);
	}
	// self.state = ad_STATE_UP;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.health = self.max_health = 0;
	game::self ().set (&qfields::max_health, 0.0f);
	game::self ().set (&qfields::health, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.wait = -1;
	game::self ().set (&qfields::wait, -1.0f);
	// self.ad_presstype = self.ad_presstimersound = 0;
	game::self ().set (&qfields::ad_presstimersound, 0.0f);
	game::self ().set (&qfields::ad_presstype, 0.0f);
	// self.movetype = ad_MOVETYPE_PUSH;
	game::self ().set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// self.pos1 = self.origin;
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = E (G->self)->pos1;
	v1 = E (G->self)->movedir;
	v0 = v0 + (v1 * (qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)) - E (G->self)->lip));
	game::self ().set (&qfields::pos2, v0);
	// if (self.spawnflags & ad_BUTTON_STARTDIS && self.targetname == "") {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SEQ (E (G->self)->targetname, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// dprint("\b[PSWITCH]\b Starting DISABLED with no targetname!\n");
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 523321, QV (OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SEQ (E (G->self)->targetname, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// dprint("\b[PSWITCH]\b Starting OFF with no targetname!\n");
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 523341, QV (OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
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
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_pswitch_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_pswitch_on);
	// self.ad_estate_off = ad_func_pswitch_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_pswitch_off);
	// self.ad_estate_use = ad_func_pswitch_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_pswitch_use);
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
void ad_func_pswitch_ready ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_ready (game::self ());
	QCPP_DONEG ();
}
void ad_func_pswitch_return ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_return (game::self ());
	QCPP_DONEG ();
}
void ad_func_pswitch_finished ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_finished ();
	QCPP_DONEG ();
}
void ad_func_pswitch_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_use (game::self ());
	QCPP_DONEG ();
}
void ad_func_pswitch_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_pswitch_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pswitch_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_pressureswitch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_pressureswitch ();
	QCPP_DONEG ();
}
} // namespace qct
