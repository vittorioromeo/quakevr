// ad_hiprot.cpp -- the game code of QuakeC's ad/ad_hiprot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_hiprot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int angles = 19;
constexpr int ad_group = 3671;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SUB_NormalizeAngles = 9799;
constexpr int ad_hurt_setdamage = 9800;
constexpr int ad_info_rotate = 9801;
constexpr int ad_RotateTargets = 9802;
constexpr int ad_RotateTargetsFinal = 9803;
constexpr int ad_SetTargetOrigin = 9804;
constexpr int ad_LinkRotateTargets = 9805;
constexpr int ad_SetDamageOnTargets = 9806;
constexpr int ad_rotate_entity_think = 9807;
constexpr int ad_rotate_entity_use = 9808;
constexpr int ad_rotate_entity_firstthink = 9809;
constexpr int ad_func_rotate_entity = 9810;
constexpr int ad_path_rotate = 9811;
constexpr int ad_rotate_train_think = 9812;
constexpr int ad_rotate_train_use = 9813;
constexpr int ad_rotate_train_wait = 9814;
constexpr int ad_rotate_train_stop = 9815;
constexpr int ad_rotate_train_next = 9816;
constexpr int ad_rotate_train_find = 9817;
constexpr int ad_rotate_train = 9818;
constexpr int ad_func_rotate_train = 9819;
constexpr int ad_movewall_touch = 9820;
constexpr int ad_movewall_blocked = 9821;
constexpr int ad_movewall_think = 9822;
constexpr int ad_func_movewall = 9823;
constexpr int ad_rotate_object_move = 9824;
constexpr int ad_rotate_object = 9825;
constexpr int ad_rotate_door_think2 = 9826;
constexpr int ad_rotate_door_think = 9827;
constexpr int ad_rotate_door_reversedirection = 9828;
constexpr int ad_rotate_door_group_reversedirection = 9829;
constexpr int ad_rotate_door_use = 9830;
constexpr int ad_func_rotate_door = 9831;
constexpr int ad_SUB_Null = 9730;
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
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_movewall {62267}; // "func_movewall"
constexpr game::StrImm func_rotate_door {62274}; // "func_rotate_door"
constexpr game::StrImm info_rotate {66945}; // "info_rotate"
constexpr game::StrImm missing_target_nl {66944}; // "........... missing target!\n"
constexpr game::StrImm missing_target_nl_2 {66946}; // ".......... missing target!\n"
constexpr game::StrImm next_target_is_not_path_rotate {66940}; // "........... Next target is not path_rotate\n"
constexpr game::StrImm no_next_target_nl {66941}; // "........... No next target\n"
constexpr game::StrImm no_speed_is_defined_nl {66942}; // "........... No speed is defined!\n"
constexpr game::StrImm path_rotate {62269}; // "path_rotate"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm rotate_object {62266}; // "rotate_object"
constexpr game::StrImm rotate_train_not_supported_anymore_nl {66943}; // "........ rotate_train not supported anymore!\n"
constexpr game::StrImm trigger_hurt {62268}; // "trigger_hurt"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_hiprot.qc:93
glm::vec3 ad_SUB_NormalizeAngles (glm::vec3 ad_ang)
{
	const FnFrame frame (fnum::ad_SUB_NormalizeAngles);
	while (frame.turn () && (ad_ang.x > 360.0f))
	{
		ad_ang.x = ad_ang.x - 360.0f;
	}
	while (frame.turn () && (ad_ang.x < 0.0f))
	{
		ad_ang.x = ad_ang.x + 360.0f;
	}
	while (frame.turn () && (ad_ang.y > 360.0f))
	{
		ad_ang.y = ad_ang.y - 360.0f;
	}
	while (frame.turn () && (ad_ang.y < 0.0f))
	{
		ad_ang.y = ad_ang.y + 360.0f;
	}
	while (frame.turn () && (ad_ang.z > 360.0f))
	{
		ad_ang.z = ad_ang.z - 360.0f;
	}
	while (frame.turn () && (ad_ang.z < 0.0f))
	{
		ad_ang.z = ad_ang.z + 360.0f;
	}
	return ad_ang;
}

// ad/ad_hiprot.qc:106
void ad_hurt_setdamage (Ent ad_ent, float ad_amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hurt_setdamage);
	ad_ent.set (&qfields::dmg, ad_amount);
	if (!QI (ad_amount))
	{
		ad_ent.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		ad_ent.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	ad_ent.set (&qfields::nextthink, -1.0f);
}

// ad/ad_hiprot.qc:166
void ad_info_rotate ()
{
	const FnFrame frame (fnum::ad_info_rotate);
}

// ad/ad_hiprot.qc:178
void ad_RotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotateTargets);
	glm::vec3 ad_vx, ad_vy, ad_vz, ad_org;
	bi::makevectors (self->angles);
	int ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ad_ent)
	{
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_SETORIGIN)
		{
			ad_org = E (ad_ent)->oldorigin;
			ad_vx = G->v_forward * ad_org.x;
			ad_vy = G->v_right * ad_org.y;
			ad_vy = ad_vy * -1.0f;
			ad_vz = G->v_up * ad_org.z;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
		}
		else if (E (ad_ent)->ad_rotate_type == qk::OBJECT_ROTATE)
		{
			Ent (ad_ent).set (&qfields::angles, self->angles);
			ad_org = E (ad_ent)->oldorigin;
			ad_vx = G->v_forward * ad_org.x;
			ad_vy = G->v_right * ad_org.y;
			ad_vy = ad_vy * -1.0f;
			ad_vz = G->v_up * ad_org.z;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
		}
		else
		{
			ad_org = E (ad_ent)->oldorigin;
			ad_vx = G->v_forward * ad_org.x;
			ad_vy = G->v_right * ad_org.y;
			ad_vy = ad_vy * -1.0f;
			ad_vz = G->v_up * ad_org.z;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			glm::vec3 v0 = self->origin - self->oldorigin;
			Ent (ad_ent).set (&qfields::ad_neworigin, v0 + (E (ad_ent)->ad_neworigin - E (ad_ent)->oldorigin));
			Ent (ad_ent).set (&qfields::velocity, (E (ad_ent)->ad_neworigin - E (ad_ent)->origin) * 25.0f);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
}

// ad/ad_hiprot.qc:224
void ad_RotateTargetsFinal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotateTargetsFinal);
	int ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ad_ent)
	{
		Ent (ad_ent).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_ROTATE)
		{
			Ent (ad_ent).set (&qfields::angles, self->angles);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
}

// ad/ad_hiprot.qc:237
void ad_SetTargetOrigin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetTargetOrigin);
	int ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ad_ent)
	{
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_MOVEWALL)
		{
			glm::vec3 v0 = self->origin - self->oldorigin;
			bi::setorigin (Ent (ad_ent), v0 + (E (ad_ent)->ad_neworigin - E (ad_ent)->oldorigin));
		}
		else
		{
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
}

// ad/ad_hiprot.qc:255
void ad_LinkRotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LinkRotateTargets);
	self.set (&qfields::oldorigin, self->origin);
	int ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ad_ent)
	{
		if (QCPP_SEQ (E (ad_ent)->classname, qstr::rotate_object))
		{
			Ent (ad_ent).set (&qfields::ad_rotate_type, qk::OBJECT_ROTATE);
			Ent (ad_ent).set (&qfields::oldorigin, E (ad_ent)->origin - self->oldorigin);
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->origin - self->oldorigin);
			Ent (ad_ent).set (&qfields::owner, self);
		}
		else if (QCPP_SEQ (E (ad_ent)->classname, qstr::func_movewall))
		{
			Ent (ad_ent).set (&qfields::ad_rotate_type, qk::OBJECT_MOVEWALL);
			glm::vec3 ad_tempvec = (E (ad_ent)->absmin + E (ad_ent)->absmax) * 0.5f;
			Ent (ad_ent).set (&qfields::oldorigin, ad_tempvec - self->oldorigin);
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->oldorigin);
			Ent (ad_ent).set (&qfields::owner, self);
		}
		else
		{
			Ent (ad_ent).set (&qfields::ad_rotate_type, qk::OBJECT_SETORIGIN);
			Ent (ad_ent).set (&qfields::oldorigin, E (ad_ent)->origin - self->oldorigin);
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->origin - self->oldorigin);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
}

// ad/ad_hiprot.qc:286
void ad_SetDamageOnTargets (Ent self, float ad_amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetDamageOnTargets);
	int ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && ad_ent)
	{
		if (QCPP_SEQ (E (ad_ent)->classname, qstr::trigger_hurt))
		{
			qc::ad_hurt_setdamage (Ent (ad_ent), ad_amount);
		}
		else if (QCPP_SEQ (E (ad_ent)->classname, qstr::func_movewall))
		{
			Ent (ad_ent).set (&qfields::dmg, ad_amount);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
}

// ad/ad_hiprot.qc:302
void ad_rotate_entity_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_think);
	float ad_t = G->time - self->ltime;
	self.set (&qfields::ltime, G->time);
	if (self->state == qk::ad_RSTATE_SPEEDINGUP)
	{
		self.set (&qfields::count, self->count + (self->cnt * ad_t));
		if (self->count > 1.0f)
		{
			self.set (&qfields::count, 1.0f);
		}
		ad_t = ad_t * self->count;
	}
	else if (self->state == qk::ad_RSTATE_SLOWINGDOWN)
	{
		self.set (&qfields::count, self->count - (self->cnt * ad_t));
		if (self->count < 0.0f)
		{
			qc::ad_RotateTargetsFinal (self);
			self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
			self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
			return;
		}
		ad_t = ad_t * self->count;
	}
	self.set (&qfields::angles, self->angles + (self->rotate * ad_t));
	self.set (&qfields::angles, qc::ad_SUB_NormalizeAngles (self->angles));
	qc::ad_RotateTargets (self);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// ad/ad_hiprot.qc:336
void ad_rotate_entity_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_use);
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::ad_RSTATE_ACTIVE)
	{
		if (!((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_TOGGLE) != 0.0f))
		{
			return;
		}
		if (self->speed != 0.0f)
		{
			self.set (&qfields::count, 1.0f);
			self.set (&qfields::state, qk::ad_RSTATE_SLOWINGDOWN);
			return;
		}
		self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
		return;
	}
	if (self->state == qk::ad_RSTATE_INACTIVE)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_rotate_entity_think));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		self.set (&qfields::ltime, G->time);
		if (self->speed != 0.0f)
		{
			self.set (&qfields::count, 0.0f);
			self.set (&qfields::state, qk::ad_RSTATE_SPEEDINGUP);
			return;
		}
		self.set (&qfields::state, qk::ad_RSTATE_ACTIVE);
		return;
	}
	if (self->state == qk::ad_RSTATE_SPEEDINGUP)
	{
		if (!((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_TOGGLE) != 0.0f))
		{
			return;
		}
		self.set (&qfields::state, qk::ad_RSTATE_SLOWINGDOWN);
		return;
	}
	self.set (&qfields::state, qk::ad_RSTATE_SPEEDINGUP);
}

// ad/ad_hiprot.qc:376
void ad_rotate_entity_firstthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_firstthink);
	qc::ad_LinkRotateTargets (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_START_ON) != 0.0f)
	{
		self.set (&qfields::state, qk::ad_RSTATE_ACTIVE);
		self.set (&qfields::think, game::Fn (fnum::ad_rotate_entity_think));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		self.set (&qfields::ltime, G->time);
	}
	else
	{
		self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	}
	self.set (&qfields::use, game::Fn (fnum::ad_rotate_entity_use));
}

// ad/ad_hiprot.qc:407
void ad_func_rotate_entity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_entity);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (self->speed != 0.0f)
	{
		self.set (&qfields::cnt, 1.0f / self->speed);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_rotate_entity_firstthink));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ltime, G->time);
}

// ad/ad_hiprot.qc:454
void ad_path_rotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_rotate);
	if (self->noise.id ())
	{
		bi::precache_sound (self->noise);
	}
	if (self->noise1.id ())
	{
		bi::precache_sound (self->noise1);
	}
}

// ad/ad_hiprot.qc:461
void ad_rotate_train_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_think);
	float ad_t = G->time - E (G->self)->ltime;
	game::self ().set (&qfields::ltime, G->time);
	if (E (G->self)->ad_endtime && (G->time >= E (G->self)->ad_endtime))
	{
		game::self ().set (&qfields::ad_endtime, 0.0f);
		if (E (G->self)->state == qk::ad_RSTATE_MOVE)
		{
			bi::setorigin (G->self, E (G->self)->ad_finaldest);
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (E (G->self)->ad_think1)
		{
			QCALLD (E (G->self)->ad_think1);
		}
	}
	else
	{
		float ad_timeelapsed = (G->time - E (G->self)->cnt) * E (G->self)->ad_duration;
		if (ad_timeelapsed > 1.0f)
		{
			ad_timeelapsed = 1.0f;
		}
		bi::setorigin (G->self, E (G->self)->dest1 + (E (G->self)->dest2 * ad_timeelapsed));
	}
	game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->rotate * ad_t));
	QSETV (OFS_RETURN, qc::ad_SUB_NormalizeAngles (E (G->self)->angles));
	QSETV3 (G->self, fld::angles, 446759, QV (OFS_RETURN));
	qc::ad_RotateTargets (game::self ());
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
}

// ad/ad_hiprot.qc:492
void ad_rotate_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_use);
	if (E (G->self)->ad_think1 != game::Fn (fnum::ad_rotate_train_find))
	{
		// already activated
		if (qvne (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			return;
		}
		if (E (G->self)->ad_think1)
		{
			QCALLD (E (G->self)->ad_think1);
		}
	}
}

// ad/ad_hiprot.qc:501
void ad_rotate_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_wait);
	// self.state = ad_RSTATE_WAIT;
	self.set (&qfields::state, 0.0f);
	if (E (self->goalentity)->noise.id ())
	{
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	self.set (&qfields::ad_endtime, self->ltime + E (self->goalentity)->wait);
	self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_next));
}

// ad/ad_hiprot.qc:522
void ad_rotate_train_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_stop);
	self.set (&qfields::state, qk::ad_RSTATE_STOP);
	if (E (self->goalentity)->noise.id ())
	{
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	self.set (&qfields::dmg, 0.0f);
	self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_next));
}

// ad/ad_hiprot.qc:542
void ad_rotate_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_next);
	const Ent self = game::self ();
	float ad_traveltime;
	self.set (&qfields::state, qk::ad_RSTATE_NEXT);
	int ad_current = self->goalentity.ofs ();
	int ad_targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	if (QI (QCPP_SNE (E (ad_targ)->classname, qstr::path_rotate)))
	{
		bi::dprint (qstr::next_target_is_not_path_rotate);
	}
	if (E (self->goalentity)->noise1.id ())
	{
		self.set (&qfields::noise1, E (self->goalentity)->noise1);
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::goalentity, Ent (ad_targ));
	self.set (&qfields::path, E (ad_targ)->target);
	if (QCPP_SNOT (self->path))
	{
		bi::dprint (qstr::no_next_target_nl);
	}
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_STOP) != 0.0f)
	{
		self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_stop));
	}
	else if (E (ad_targ)->wait != 0.0f)
	{
		self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_wait));
	}
	else
	{
		self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_next));
	}
	if (E (ad_current)->event.id ())
	{
		int ad_temp = self->target.id ();
		self.set (&qfields::target, E (ad_current)->event);
		self.set (&qfields::message, E (ad_current)->message);
		qc::ad_SUB_UseTargets ();
		self.set (&qfields::target, game::Str (ad_temp));
		self.set (&qfields::message, G->ad_string_null);
	}
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, self->finalangle);
	}
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_ROTATION) != 0.0f)
	{
		self.set (&qfields::rotate, E (ad_current)->rotate);
	}
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_DAMAGE) != 0.0f)
	{
		self.set (&qfields::dmg, E (ad_current)->dmg);
	}
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_SET_DAMAGE) != 0.0f)
	{
		qc::ad_SetDamageOnTargets (self, E (ad_current)->dmg);
	}
	if (E (ad_current)->speed == -1.0f)
	{
		bi::setorigin (G->self, E (ad_targ)->origin);
		self.set (&qfields::ad_endtime, self->ltime + 0.00999999978f);
		qc::ad_SetTargetOrigin (self);
		if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (ad_targ)->angles);
		}
		// 1 / duration
		self.set (&qfields::ad_duration, 1.0f);
		// start time
		self.set (&qfields::cnt, G->time);
		// delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// original position
		self.set (&qfields::dest1, self->origin);
		self.set (&qfields::ad_finaldest, self->origin);
		return;
	}
	self.set (&qfields::state, qk::ad_RSTATE_MOVE);
	self.set (&qfields::ad_finaldest, E (ad_targ)->origin);
	if (qveq (self->ad_finaldest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
		// 1 / duration
		self.set (&qfields::ad_duration, 1.0f);
		// start time
		self.set (&qfields::cnt, G->time);
		// delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// original position
		self.set (&qfields::dest1, self->origin);
		self.set (&qfields::ad_finaldest, self->origin);
		return;
	}
	glm::vec3 ad_vdestdelta = self->ad_finaldest - self->origin;
	float ad_len = qbi::vlen (ad_vdestdelta);
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_MOVETIME) != 0.0f)
	{
		ad_traveltime = E (ad_current)->speed;
	}
	else
	{
		if (E (ad_current)->speed > 0.0f)
		{
			self.set (&qfields::speed, E (ad_current)->speed);
		}
		if (!QI (self->speed))
		{
			bi::dprint (qstr::no_speed_is_defined_nl);
		}
		ad_traveltime = ad_len / self->speed;
	}
	if (ad_traveltime < 0.100000001f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
		if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (ad_targ)->angles);
		}
		return;
	}
	float ad_div = 1.0f / ad_traveltime;
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		self.set (&qfields::finalangle, qc::ad_SUB_NormalizeAngles (E (ad_targ)->angles));
		self.set (&qfields::rotate, (E (ad_targ)->angles - self->angles) * ad_div);
	}
	self.set (&qfields::ad_endtime, self->ltime + ad_traveltime);
	self.set (&qfields::velocity, ad_vdestdelta * ad_div);
	// 1 / duration
	self.set (&qfields::ad_duration, ad_div);
	// start time
	self.set (&qfields::cnt, G->time);
	// delta
	self.set (&qfields::dest2, ad_vdestdelta);
	// original position
	self.set (&qfields::dest1, self->origin);
}

// ad/ad_hiprot.qc:661
void ad_rotate_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_find);
	self.set (&qfields::state, qk::ad_RSTATE_FIND);
	qc::ad_LinkRotateTargets (self);
	int ad_targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	if (QI (QCPP_SNE (E (ad_targ)->classname, qstr::path_rotate)))
	{
		bi::dprint (qstr::next_target_is_not_path_rotate);
	}
	self.set (&qfields::goalentity, Ent (ad_targ));
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		self.set (&qfields::angles, E (ad_targ)->angles);
		self.set (&qfields::finalangle, qc::ad_SUB_NormalizeAngles (E (ad_targ)->angles));
	}
	self.set (&qfields::path, E (ad_targ)->target);
	bi::setorigin (self, E (ad_targ)->origin);
	qc::ad_SetTargetOrigin (self);
	qc::ad_RotateTargetsFinal (self);
	self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_next));
	if (QCPP_SNOT (self->targetname))
	{
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
	}
	else
	{
		self.set (&qfields::ad_endtime, 0.0f);
		// 1 / duration
	}
	self.set (&qfields::ad_duration, 1.0f);
	// start time
	self.set (&qfields::cnt, G->time);
	// delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// original position
	self.set (&qfields::dest1, self->origin);
}

// ad/ad_hiprot.qc:718
void ad_rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train);
	bi::dprint (qstr::rotate_train_not_supported_anymore_nl);
}

// ad/ad_hiprot.qc:724
void ad_func_rotate_train (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_train);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target))
	{
		bi::dprint (qstr::missing_target_nl);
	}
	if (QCPP_SNOT (self->noise))
	{
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		}
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise, qstr::plats_train2_wav);
		}
	}
	if (QCPP_SNOT (self->noise1))
	{
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise1, qstr::plats_train1_wav);
		}
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (self->noise1);
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::use, game::Fn (fnum::ad_rotate_train_use));
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::ltime, G->time);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_rotate_train_think));
	self.set (&qfields::ad_think1, game::Fn (fnum::ad_rotate_train_find));
	self.set (&qfields::state, qk::ad_RSTATE_FIND);
	// 1 / duration
	self.set (&qfields::ad_duration, 1.0f);
	// start time
	self.set (&qfields::cnt, 0.100000001f);
	// delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// original position
	self.set (&qfields::dest1, self->origin);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
}

// ad/ad_hiprot.qc:773
void ad_movewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_touch);
	if (G->time < E (E (G->self)->owner)->ad_attack_finished)
	{
		return;
	}
	if (E (G->self)->dmg != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
		return;
	}
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg, qk::ad_DAMARMOR);
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	}
}

// ad/ad_hiprot.qc:788
void ad_movewall_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_blocked);
	if (G->time < E (E (G->self)->owner)->ad_attack_finished)
	{
		return;
	}
	Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::func_rotate_door))
	{
		const SelfScope selfScope (E (G->self)->owner);
		qc::ad_rotate_door_group_reversedirection ();
	}
	if (E (G->self)->dmg != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
		return;
	}
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg, qk::ad_DAMARMOR);
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	}
}

// ad/ad_hiprot.qc:814
void ad_movewall_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_think);
	self.set (&qfields::ltime, G->time);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// ad/ad_hiprot.qc:838
void ad_func_movewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_movewall);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	if ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_NONBLOCKING) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::blocked, game::Fn (fnum::ad_movewall_blocked));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_TOUCH) != 0.0f)
	{
		self.set (&qfields::touch, game::Fn (fnum::ad_movewall_touch));
	}
	bi::setmodel (self, self->model);
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_VISIBLE)))
	{
		self.set (&qfields::model, G->ad_string_null);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_movewall_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::ltime, G->time);
}

// ad/ad_hiprot.qc:880
void ad_rotate_object_move (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_object_move);
	int ad_ent = bi::find (G->world, fld::targetname, self->ad_target2).ofs ();
	if (QCPP_SEQ (E (ad_ent)->classname, qstr::info_rotate))
	{
		self.set (&qfields::oldorigin, E (ad_ent)->origin);
		bi::setorigin (self, self->oldorigin);
	}
}

// ad/ad_hiprot.qc:893
void ad_rotate_object (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_object);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::classname, qstr::rotate_object);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, 1.0f);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_rotate_object_move));
		self.set (&qfields::nextthink, G->time + 1.0f);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_hiprot.qc:913
void ad_rotate_door_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_think2);
	[[maybe_unused]] float ad_t;
	ad_t = G->time - E (G->self)->ltime;
	game::self ().set (&qfields::ltime, G->time);
	game::self ().set (&qfields::frame, 1.0f - E (G->self)->frame);
	game::self ().set (&qfields::angles, E (G->self)->ad_dest);
	if (E (G->self)->state == qk::ad_RSTATE_OPENING)
	{
		game::self ().set (&qfields::state, qk::ad_RSTATE_OPEN);
	}
	else
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_DOOR_STAYOPEN) != 0.0f)
		{
			qc::ad_rotate_door_group_reversedirection ();
			return;
		}
		game::self ().set (&qfields::state, qk::ad_RSTATE_CLOSED);
	}
	qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	qc::ad_RotateTargetsFinal (game::self ());
}

// ad/ad_hiprot.qc:940
void ad_rotate_door_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_think);
	float ad_t = G->time - self->ltime;
	self.set (&qfields::ltime, G->time);
	if (G->time < self->ad_endtime)
	{
		self.set (&qfields::angles, self->angles + (self->rotate * ad_t));
		qc::ad_RotateTargets (self);
	}
	else
	{
		self.set (&qfields::angles, self->ad_dest);
		qc::ad_RotateTargets (self);
		self.set (&qfields::think, game::Fn (fnum::ad_rotate_door_think2));
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_hiprot.qc:961
void ad_rotate_door_reversedirection (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_reversedirection);
	glm::vec3 ad_start;
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::ad_RSTATE_CLOSING)
	{
		ad_start = self->dest1;
		self.set (&qfields::ad_dest, self->dest2);
		self.set (&qfields::state, qk::ad_RSTATE_OPENING);
	}
	else
	{
		ad_start = self->dest2;
		self.set (&qfields::ad_dest, self->dest1);
		self.set (&qfields::state, qk::ad_RSTATE_CLOSING);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::rotate, (self->ad_dest - ad_start) * (1.0f / self->speed));
	self.set (&qfields::think, game::Fn (fnum::ad_rotate_door_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::ad_endtime, (G->time + self->speed) - (self->ad_endtime - G->time));
	self.set (&qfields::ltime, G->time);
}

// ad/ad_hiprot.qc:989
void ad_rotate_door_group_reversedirection ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_group_reversedirection);
	if (E (G->self)->ad_group.id ())
	{
		int ad_name = E (G->self)->ad_group.id ();
		G->self = Ent (bi::find (G->world, fld::ad_group, Str (ad_name)).ofs ());
		while (frame.turn ())
		{
			if (!G->self)
			{
				return;
			}
			qc::ad_rotate_door_reversedirection (game::self ());
			G->self = Ent (bi::find (G->self, fld::ad_group, Str (ad_name)).ofs ());
		}
	}
	qc::ad_rotate_door_reversedirection (game::self ());
}

// ad/ad_hiprot.qc:1006
void ad_rotate_door_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_use);
	glm::vec3 ad_start;
	if (self->state != qk::ad_RSTATE_OPEN && self->state != qk::ad_RSTATE_CLOSED)
	{
		return;
	}
	if (!QI (self->cnt))
	{
		self.set (&qfields::cnt, 1.0f);
		qc::ad_LinkRotateTargets (self);
	}
	self.set (&qfields::frame, 1.0f - self->frame);
	if (self->state == qk::ad_RSTATE_CLOSED)
	{
		ad_start = self->dest1;
		self.set (&qfields::ad_dest, self->dest2);
		self.set (&qfields::state, qk::ad_RSTATE_OPENING);
	}
	else
	{
		ad_start = self->dest2;
		self.set (&qfields::ad_dest, self->dest1);
		self.set (&qfields::state, qk::ad_RSTATE_CLOSING);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	glm::vec3 v0 = (self->ad_dest - ad_start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	self.set (&qfields::think, game::Fn (fnum::ad_rotate_door_think));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::ad_endtime, G->time + self->speed);
	self.set (&qfields::ltime, G->time);
}

// ad/ad_hiprot.qc:1056
void ad_func_rotate_door (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_door);
	if (QCPP_SNOT (self->target))
	{
		bi::dprint (qstr::missing_target_nl_2);
	}
	self.set (&qfields::dest1, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::dest2, self->angles);
	self.set (&qfields::angles, self->dest1);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 2.0f);
	}
	self.set (&qfields::cnt, 0.0f);
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	else if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	if (self->sounds == 2.0f)
	{
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	if (self->sounds == 3.0f)
	{
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	if (self->sounds == 4.0f)
	{
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		self.set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
	}
	bi::precache_sound (self->noise1);
	bi::precache_sound (self->noise2);
	bi::precache_sound (self->noise3);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::state, qk::ad_RSTATE_CLOSED);
	self.set (&qfields::use, game::Fn (fnum::ad_rotate_door_use));
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
