// ad_misc_model.cpp -- the game code of QuakeC's ad/ad_misc_model.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_misc_model.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int finalangle = 524;
constexpr int angles_y = 20;
constexpr int angles_x = 19;
constexpr int ad_framestart = 3544;
constexpr int skin = 31;
constexpr int ad_skinstart = 3546;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int origin_z = 12;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int pos1_y = 531;
constexpr int pos2_y = 534;
constexpr int finalangle_z = 526;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_misc_model_turning = 11222;
constexpr int ad_misc_model_findtarget = 11223;
constexpr int ad_misc_model_movetarget = 11224;
constexpr int ad_misc_model_loop = 11225;
constexpr int ad_misc_model_use = 11226;
constexpr int ad_misc_model_fade = 11227;
constexpr int ad_misc_model_loopreset = 11228;
constexpr int ad_misc_model_on = 11229;
constexpr int ad_misc_model_off = 11230;
constexpr int ad_misc_model_CheckRange = 11231;
constexpr int ad_misc_model_RandomRange = 11232;
constexpr int ad_misc_model = 11233;
constexpr int ad_misc_gtkmodel = 11234;
constexpr int ad_mapobject_custom = 11235;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm ambience_power_on_wav {68378}; // "ambience/power_on.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm maps_ad_sepulcher_bsp {68493}; // "maps/ad_sepulcher.bsp"
constexpr game::StrImm misc_laseroff_wav {68376}; // "misc/laseroff.wav"
constexpr game::StrImm misc_laseron_wav {68377}; // "misc/laseron.wav"
constexpr game::StrImm missing_model_to_load_nl {68492}; // "......... Missing model to load\n"
constexpr game::StrImm nl {68491}; // "\n....... "
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm stuck_at {68097}; // " stuck at ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_misc_model.qc:74
float ad_misc_model_turning (float ad_curr_ang, float ad_ideal_ang, float ad_turn_speed)
{
	const FnFrame frame (fnum::ad_misc_model_turning);
	ad_curr_ang = qbi::rint (ad_curr_ang);
	if (ad_curr_ang == 0.0f)
	{
		ad_curr_ang = 360.0f;
	}
	ad_ideal_ang = qbi::rint (ad_ideal_ang);
	if (ad_ideal_ang == 0.0f)
	{
		ad_ideal_ang = 360.0f;
	}
	if (ad_curr_ang == ad_ideal_ang)
	{
		return ad_curr_ang;
	}
	float ad_move_ang = ad_ideal_ang - ad_curr_ang;
	if (ad_ideal_ang > ad_curr_ang)
	{
		if (ad_move_ang >= 180.0f)
		{
			ad_move_ang = ad_move_ang - 360.0f;
		}
	}
	else if (ad_move_ang <= -180.0f)
	{
		ad_move_ang = ad_move_ang + 360.0f;
	}
	if (ad_move_ang > 0.0f)
	{
		if (ad_move_ang > ad_turn_speed)
		{
			ad_move_ang = ad_turn_speed;
		}
	}
	else if (ad_move_ang < (0.0f - ad_turn_speed))
	{
		ad_move_ang = 0.0f - ad_turn_speed;
	}
	float ad_ret_ang = qc::ad_anglemod (ad_curr_ang + ad_move_ang);
	return ad_ret_ang;
}

// ad/ad_misc_model.qc:111
void ad_misc_model_findtarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_findtarget);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->target));
		if (E (self->goalentity)->ad_classtype != qk::ad_CT_PATHCORNER)
		{
			self.set (&qfields::target, qstr::empty);
		}
		else
		{
			self.set (&qfields::dest1, E (self->goalentity)->origin - self->origin);
			self.set (&qfields::finalangle, qc::ad_vectormod (bi::vectoangles (self->dest1)));
			self.set (&qfields::t_length, qbi::vlen (self->dest1));
			self.set (&qfields::t_width, self->ad_movespeed * self->speed);
			self.set (&qfields::dest2, qbi::normalize (self->dest1) * self->t_length);
			self.set (&qfields::ad_dest3, self->dest2 * (1.0f / (self->t_length / self->t_width)));
			self.set (&qfields::count, 0.0f);
		}
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		self.set (&qfields::goalentity, G->world);
	}
}

// ad/ad_misc_model.qc:142
void ad_misc_model_movetarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_movetarget);
	const Ent self = game::self ();
	if (self->count >= self->t_length)
	{
		self.set (&qfields::ad_nodebuginfo, 1.0f);
		qc::ad_trigger_strs (game::Str (QI (E (self->goalentity)->ad_corner_event.bits ())), G->self);
		if (E (self->goalentity)->ad_corner_speed > 0.0f)
		{
			self.set (&qfields::ad_movespeed, E (self->goalentity)->ad_corner_speed);
		}
		if (E (self->goalentity)->wait < 0.0f)
		{
			self.set (&qfields::ad_corner_pause, 1.0f);
		}
		else
		{
			self.set (&qfields::ad_corner_pause, 0.0f);
		}
		self.set (&qfields::target, E (self->goalentity)->target);
		qc::ad_misc_model_findtarget (self);
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_ON);
	self.set (&qfields::count, self->count + self->t_width);
	self.set (&qfields::origin, self->origin + self->ad_dest3);
	bi::setorigin (G->self, self->origin);
	if (self->ad_faceangle > 0.0f)
	{
		float t90 = qc::ad_misc_model_turning (self->angles.y, self->finalangle.y, self->yaw_speed);
		QSETF (G->self, fld::angles_y, 529698, t90);
		float t91 = qc::ad_misc_model_turning (self->angles.x, self->finalangle.x, self->yaw_speed);
		QSETF (G->self, fld::angles_x, 529704, t91);
	}
}

// ad/ad_misc_model.qc:182
void ad_misc_model_loop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_loop);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((self->pos1.z == qk::ad_NEGATIVE) && (self->waitmin != 0.0f))
	{
		self.set (&qfields::frame, self->ad_framestart);
		QSETF (G->self, fld::ad_framestart, 529725, self->ad_framestart + self->lip);
		if (self->lip > 0.0f && self->ad_framestart > self->pos1.y)
		{
			self.set (&qfields::ad_framestart, self->pos1.x);
		}
		else
		{
			if (self->lip < 0.0f && self->ad_framestart < self->pos1.x)
			{
				self.set (&qfields::ad_framestart, self->pos1.y);
			}
		}
		if ((self->ad_framestart < self->pos1.x) || (self->ad_framestart > self->pos1.y))
		{
			QSETF (G->self, fld::ad_framestart, 529760, self->pos1.x);
		}
	}
	if ((self->pos2.z == qk::ad_NEGATIVE) && (self->ad_waitmin2 != 0.0f))
	{
		self.set (&qfields::skin, self->ad_skinstart);
		QSETF (G->self, fld::ad_skinstart, 529775, self->ad_skinstart + self->lip);
		if (self->lip > 0.0f && self->ad_skinstart > self->pos2.y)
		{
			self.set (&qfields::ad_skinstart, self->pos2.x);
		}
		else
		{
			if (self->lip < 0.0f && self->ad_skinstart < self->pos2.x)
			{
				self.set (&qfields::ad_skinstart, self->pos2.y);
			}
		}
		if ((self->ad_skinstart < self->pos2.x) || (self->ad_skinstart > self->pos2.y))
		{
			QSETF (G->self, fld::ad_skinstart, 529810, self->pos2.x);
		}
	}
	if (!qc::ad_CheckZeroVector (self->ad_rotateangles) && (self->ad_waitmin3 != 0.0f))
	{
		QSETV3 (G->self, fld::angles_x, 529823, self->angles + self->ad_rotateangles);
		QSETV (OFS_RETURN, qc::ad_vectormod (self->angles));
		QSETV3 (G->self, fld::angles_x, 529827, QV (OFS_RETURN));
	}
	if (self->waitmin > 0.0f)
	{
		QSETF (G->self, fld::waitmin, 529834, self->waitmin - 1.0f);
	}
	if (self->ad_waitmin2 > 0.0f)
	{
		QSETF (G->self, fld::ad_waitmin2, 529841, self->ad_waitmin2 - 1.0f);
	}
	if (self->ad_waitmin3 > 0.0f)
	{
		QSETF (G->self, fld::ad_waitmin3, 529848, self->ad_waitmin3 - 1.0f);
	}
	if ((self->waitmin == 0.0f) && (self->ad_waitmin2 == 0.0f) && (self->ad_waitmin3 == 0.0f))
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (QCPP_SNE (self->target, qstr::empty) && (self->ad_corner_pause == 0.0f))
	{
		if (!self->goalentity)
		{
			qc::ad_misc_model_findtarget (self);
		}
		else
		{
			qc::ad_misc_model_movetarget ();
		}
		if (self->ad_corner_pause == 0.0f)
		{
			self.set (&qfields::state, qk::ad_STATE_ON);
		}
	}
	if (self->state == qk::ad_STATE_ON)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_misc_model_loop));
		self.set (&qfields::nextthink, G->time + self->speed);
	}
}

// ad/ad_misc_model.qc:250
void ad_misc_model_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_use);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) {
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_STARTOFF));
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF));
		qc::ad_entity_state_on ();
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	float ad_trigsound = 0.0f;
	game::self ().set (&qfields::ad_corner_pause, 0.0f);
	if (E (G->self)->pos1.z == qk::ad_NEGATIVE)
	{
		if (E (G->self)->ad_frameloop == qk::ad_MMLOOP_TOGGLE)
		{
			if (E (G->self)->state == qk::ad_STATE_ON)
			{
				game::self ().set (&qfields::waitmin, 0.0f);
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
				// Animation active
			}
			else
			{
				game::self ().set (&qfields::state, qk::ad_STATE_ON);
				// Constant loop
				game::self ().set (&qfields::waitmin, -1.0f);
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
			}
		}
		else if (E (G->self)->ad_frameloop == qk::ad_MMLOOP_CONSTANT)
		{
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Constant loop
			game::self ().set (&qfields::waitmin, -1.0f);
		}
		else if (E (G->self)->ad_frameloop == qk::ad_MMLOOP_TRIGGER)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop once
			game::self ().set (&qfields::waitmin, 1.0f);
		}
		else if (E (G->self)->ad_frameloop >= 1.0f)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop fixed amount
			QSETF (G->self, fld::waitmin, 529975, E (G->self)->ad_frameloop);
		}
	}
	if (E (G->self)->pos2.z == qk::ad_NEGATIVE)
	{
		if (E (G->self)->ad_skinloop == qk::ad_MMLOOP_TOGGLE)
		{
			if (E (G->self)->state == qk::ad_STATE_ON)
			{
				game::self ().set (&qfields::ad_waitmin2, 0.0f);
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
				// Animation active
			}
			else
			{
				game::self ().set (&qfields::state, qk::ad_STATE_ON);
				// Constant loop
				game::self ().set (&qfields::ad_waitmin2, -1.0f);
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
			}
		}
		else if (E (G->self)->ad_skinloop == qk::ad_MMLOOP_CONSTANT)
		{
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Constant loop
			game::self ().set (&qfields::ad_waitmin2, -1.0f);
		}
		else if (E (G->self)->ad_skinloop == qk::ad_MMLOOP_TRIGGER)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop once
			game::self ().set (&qfields::ad_waitmin2, 1.0f);
		}
		else if (E (G->self)->ad_skinloop >= 1.0f)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop fixed amount
			QSETF (G->self, fld::ad_waitmin2, 530036, E (G->self)->ad_skinloop);
		}
	}
	else
	{
		if ((E (G->self)->pos2.z > 0.0f) && (E (G->self)->skin != E (G->self)->pos2.z))
		{
			QSETF (G->self, fld::skin, 530048, E (G->self)->pos2.z);
		}
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->ad_rotateangles)))
	{
		if (E (G->self)->ad_rotateloop == qk::ad_MMLOOP_TOGGLE)
		{
			if (E (G->self)->state == qk::ad_STATE_ON)
			{
				game::self ().set (&qfields::ad_waitmin3, 0.0f);
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
				// Animation active
			}
			else
			{
				game::self ().set (&qfields::state, qk::ad_STATE_ON);
				// Constant loop
				game::self ().set (&qfields::ad_waitmin3, -1.0f);
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					qc::sound (G->self,
					           qk::CHAN_VOICE,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           qk::ATTN_NORM);
				}
			}
		}
		else if (E (G->self)->ad_rotateloop == qk::ad_MMLOOP_CONSTANT)
		{
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Constant loop
			game::self ().set (&qfields::ad_waitmin3, -1.0f);
		}
		else if (E (G->self)->ad_rotateloop == qk::ad_MMLOOP_TRIGGER)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop once
			game::self ().set (&qfields::ad_waitmin3, 1.0f);
		}
		else if (E (G->self)->ad_rotateloop >= 1.0f)
		{
			// Check for trigger sound
			ad_trigsound = 1.0f;
			// Animation active
			game::self ().set (&qfields::state, qk::ad_STATE_ON);
			// Loop fixed amount
			QSETF (G->self, fld::ad_waitmin3, 530110, E (G->self)->ad_rotateloop);
		}
	}
	if (E (G->self)->yaw_speed > 0.0f && E (G->self)->state == qk::ad_STATE_OFF)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_ON);
	}
	if (ad_trigsound == 1.0f && QCPP_SNE (E (G->self)->noise, qstr::empty))
	{
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	if (E (G->self)->state == qk::ad_STATE_ON)
	{
		qc::ad_misc_model_loop ();
	}
}

// ad/ad_misc_model.qc:404
void ad_misc_model_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_fade);
	self->owner.set (&qfields::alpha, (G->time - E (self->owner)->ltime) / self->ad_alphastart);
	if (E (self->owner)->alpha > 1.0f)
	{
		self->owner.set (&qfields::alpha, 1.0f);
		return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_misc_model.qc:415
void ad_misc_model_loopreset (Ent self)
{
	const FnFrame frame (fnum::ad_misc_model_loopreset);
	self.set (&qfields::ad_waitmin3, 0.0f);
	self.set (&qfields::ad_waitmin2, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
}

// ad/ad_misc_model.qc:422
void ad_misc_model_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_on);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MOVEMENT) != 0.0f)
	{
		qc::ad_spawn_marker (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), 3.0f);
	}
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_misc_model_on));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		game::self ().set (&qfields::delay, 0.0f);
		return;
	}
	if ((E (G->self)->ad_alphastart >= 1.0f) && E (G->self)->ad_attachment.bits ())
	{
		// Starting value (can't be zero)
		game::self ().set (&qfields::alpha, 0.00999999978f);
		Ent (E (G->self)->ad_attachment).set (&qfields::think, game::Fn (fnum::ad_misc_model_fade));
		Ent (E (G->self)->ad_attachment).set (&qfields::nextthink, G->time + 0.00999999978f);
		Ent (E (G->self)->ad_attachment).set (&qfields::ad_alphastart, E (G->self)->ad_alphastart);
		// Setup local timer
		game::self ().set (&qfields::ltime, G->time);
		// Only ONCE
		game::self ().set (&qfields::ad_alphastart, 0.0f);
	}
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	bi::setmodel (G->self, E (G->self)->mdl);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_COLLISION) != 0.0f)
	{
		game::self ().set (&qfields::solid, qk::SOLID_BBOX);
		if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
		{
			bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
		}
		else
		{
			bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		}
	}
	else
	{
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	bi::setorigin (G->self, E (G->self)->oldorigin + E (G->self)->view_ofs);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MOVEMENT) != 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
		game::self ().set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (G->self, fld::origin_z, 530258, E (G->self)->origin.z + 6.0f);
		if (!QI (bi::droptofloor ()))
		{
			game::dprint (qstr::nl, E (G->self)->mdl, qstr::stuck_at, E (G->self)->origin, qstr::nl_2);
			qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
			bi::remove (G->self);
			return;
		}
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	}
	qc::ad_misc_model_loopreset (game::self ());
	float ad_checkanim = 0.0f;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MDLSETUP) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MDLSETUP));
		if (E (G->self)->state == qk::ad_STATE_ON)
		{
			ad_checkanim = 1.0f;
			if (E (G->self)->ad_frameloop == qk::ad_MMLOOP_TOGGLE)
			{
				game::self ().set (&qfields::state, qk::ad_STATE_OFF);
			}
			else if (E (G->self)->ad_skinloop == qk::ad_MMLOOP_TOGGLE)
			{
				game::self ().set (&qfields::state, qk::ad_STATE_OFF);
			}
			else if (E (G->self)->ad_rotateloop == qk::ad_MMLOOP_TOGGLE)
			{
				game::self ().set (&qfields::state, qk::ad_STATE_OFF);
			}
		}
	}
	else if (E (G->self)->aflag == 1.0f)
	{
		ad_checkanim = 1.0f;
	}
	if (E (G->self)->yaw_speed > 0.0f)
	{
		ad_checkanim = 1.0f;
	}
	if (ad_checkanim == 1.0f)
	{
		qc::ad_misc_model_use ();
		return;
	}
	if (E (G->self)->pos1.z < 0.0f)
	{
		game::self ().set (&qfields::frame, E (G->self)->pos1.x);
	}
	else
	{
		game::self ().set (&qfields::frame, E (G->self)->pos1.z);
	}
	if (E (G->self)->pos2.z < 0.0f)
	{
		game::self ().set (&qfields::skin, E (G->self)->pos2.x);
		return;
	}
	game::self ().set (&qfields::skin, E (G->self)->pos2.z);
}

// ad/ad_misc_model.qc:525
void ad_misc_model_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_off);
	// Switch off entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// Switch off animations
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// Reset loop counter
	qc::ad_misc_model_loopreset (self);
	// hide bmodel surface
	self.set (&qfields::model, G->ad_string_null);
	// Create baseline
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MISC_MDLSETUP));
}

// ad/ad_misc_model.qc:540
float ad_misc_model_CheckRange (float ad_minrange, float ad_maxrange, float ad_checker)
{
	const FnFrame frame (fnum::ad_misc_model_CheckRange);
	float ad_retrange;
	if (ad_minrange == ad_maxrange)
	{
		return ad_minrange;
	}
	if (ad_maxrange < ad_minrange)
	{
		return ad_maxrange;
	}
	if (ad_checker < ad_minrange)
	{
		ad_retrange = ad_minrange;
		return ad_retrange;
	}
	if (ad_checker > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
		return ad_retrange;
	}
	ad_retrange = ad_checker;
	return ad_retrange;
}

// ad/ad_misc_model.qc:557
float ad_misc_model_RandomRange (float ad_minrange, float ad_maxrange)
{
	const FnFrame frame (fnum::ad_misc_model_RandomRange);
	if (ad_minrange == ad_maxrange)
	{
		return ad_minrange;
	}
	if (ad_maxrange < ad_minrange)
	{
		return ad_maxrange;
	}
	float ad_fullrange = ad_maxrange - ad_minrange;
	float ad_retrange = ad_minrange + (qbi::random () * ad_fullrange);
	ad_retrange = qbi::rint (qbi::fabs (ad_retrange));
	if (ad_retrange < ad_minrange)
	{
		ad_retrange = ad_minrange;
		return ad_retrange;
	}
	if (ad_retrange > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
	}
	return ad_retrange;
}

// ad/ad_misc_model.qc:577
void ad_misc_model ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model);
	if (QCPP_SNOT (E (G->self)->mdl))
	{
		bi::dprint (qstr::missing_model_to_load_nl);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 5.0f);
	}
	qc::ad_trigger_bmodel_sounds (game::self ());
	if (E (G->self)->ad_locksounds == 1.0f)
	{
		game::self ().set (&qfields::noise1, qstr::misc_laseron_wav);
		game::self ().set (&qfields::noise2, qstr::misc_laseroff_wav);
	}
	else if (E (G->self)->ad_locksounds == 2.0f)
	{
		game::self ().set (&qfields::noise1, qstr::ambience_power_on_wav);
		game::self ().set (&qfields::noise2, qstr::ambience_power_off_wav);
	}
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCMODEL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// No world interaction
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Store for later
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (E (G->self)->state == 0.0f)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_ON);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (E (G->self)->frame > 0.0f)
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (G->self, fld::pos1_z, 530483, E (G->self)->frame);
	}
	if (E (G->self)->skin > 0.0f)
	{
		game::self ().set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (G->self, fld::pos2_z, 530491, E (G->self)->skin);
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->mangle)))
	{
		QSETV3 (G->self, fld::angles_x, 530498, E (G->self)->mangle);
	}
	if ((E (G->self)->angles.y < 0.0f) || (E (G->self)->ideal_yaw > 0.0f))
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->self, fld::angles_y, 530510, F (OFS_RETURN));
	}
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_ad_sepulcher_bsp))
	{
		if ((G->ad_engine == qk::ad_ENG_DPEXT) && (G->ad_ext_ftepart == 0.0f))
		{
			bi::remove (G->self);
			return;
		}
		if (G->ad_engine == qk::ad_ENG_FITZ)
		{
			bi::remove (G->self);
			return;
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC) != 0.0f)
	{
		bi::setmodel (G->self, E (G->self)->mdl);
		if (E (G->self)->pos1.z < 0.0f)
		{
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
		}
		else
		{
			game::self ().set (&qfields::frame, E (G->self)->pos1.z);
		}
		if (E (G->self)->pos2.z < 0.0f)
		{
			game::self ().set (&qfields::frame, E (G->self)->pos2.x);
		}
		else
		{
			game::self ().set (&qfields::skin, E (G->self)->pos2.z);
		}
		bi::makestatic (G->self);
		return;
	}
	game::self ().set (&qfields::aflag, 0.0f);
	if (E (G->self)->pos1.x != E (G->self)->pos1.y)
	{
		if (E (G->self)->pos1.x > E (G->self)->pos1.y)
		{
			game::self ().set (&qfields::ad_frame_box, E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1, 530574, E (G->self)->pos1.y);
			QSETF (G->self, fld::pos1_y, 530577, E (G->self)->ad_frame_box);
		}
		if (E (G->self)->pos1.z == 0.0f)
		{
			if (E (G->self)->pos1.x < 0.0f)
			{
				QSETF (G->self, fld::pos1, 530585, 0.0f);
			}
			F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos1.x, E (G->self)->pos1.y);
			QSETF (G->self, fld::pos1_z, 530590, F (OFS_RETURN));
		}
		else
		{
			QSETF (G->self, fld::pos1_z, 530593, qk::ad_NEGATIVE);
			game::self ().set (&qfields::aflag, 1.0f);
			if (E (G->self)->ad_framestart == 0.0f)
			{
				game::self ().set (&qfields::ad_framestart, E (G->self)->pos1.x);
			}
			else if (E (G->self)->ad_framestart < 0.0f)
			{
				F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos1.x, E (G->self)->pos1.y);
				game::self ().set (&qfields::ad_framestart, F (OFS_RETURN));
			}
			else
			{
				F (OFS_RETURN) = qc::ad_misc_model_CheckRange (E (G->self)->pos1.x, E (G->self)->pos1.y, E (G->self)->ad_framestart);
				game::self ().set (&qfields::ad_framestart, F (OFS_RETURN));
			}
		}
	}
	else if (E (G->self)->pos1.z < 1.0f)
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (E (G->self)->pos2.x != E (G->self)->pos2.y)
	{
		if (E (G->self)->pos2.x > E (G->self)->pos2.y)
		{
			game::self ().set (&qfields::ad_frame_box, E (G->self)->pos2.x);
			QSETF (G->self, fld::pos2, 530637, E (G->self)->pos2.y);
			QSETF (G->self, fld::pos2_y, 530640, E (G->self)->ad_frame_box);
		}
		if (E (G->self)->pos2.z == 0.0f)
		{
			if (E (G->self)->pos2.x < 0.0f)
			{
				QSETF (G->self, fld::pos2, 530648, 0.0f);
			}
			F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos2.x, E (G->self)->pos2.y);
			QSETF (G->self, fld::pos2_z, 530653, F (OFS_RETURN));
		}
		else
		{
			QSETF (G->self, fld::pos2_z, 530656, qk::ad_NEGATIVE);
			game::self ().set (&qfields::aflag, 1.0f);
			if (E (G->self)->ad_skinstart == 0.0f)
			{
				game::self ().set (&qfields::ad_skinstart, E (G->self)->pos2.x);
			}
			else if (E (G->self)->ad_skinstart < 0.0f)
			{
				F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos2.x, E (G->self)->pos2.y);
				game::self ().set (&qfields::ad_skinstart, F (OFS_RETURN));
			}
			else
			{
				F (OFS_RETURN) = qc::ad_misc_model_CheckRange (E (G->self)->pos2.x, E (G->self)->pos2.y, E (G->self)->ad_skinstart);
				game::self ().set (&qfields::ad_skinstart, F (OFS_RETURN));
			}
		}
	}
	else if (E (G->self)->pos2.z < 1.0f)
	{
		game::self ().set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->ad_rotateangles)))
	{
		game::self ().set (&qfields::aflag, 1.0f);
	}
	if (E (G->self)->aflag == 1.0f)
	{
		if (E (G->self)->speed < 0.0500000007f)
		{
			game::self ().set (&qfields::speed, 0.100000001f);
		}
		// Randomly pick
		if (E (G->self)->lip <= -2.0f)
		{
			game::self ().set (&qfields::lip, -2.0f);
			// Def = forward (1)
		}
		else if (E (G->self)->lip >= 0.0f)
		{
			game::self ().set (&qfields::lip, 1.0f);
		}
		if (E (G->self)->lip == -2.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::lip, qk::ad_NEGATIVE);
			}
			else
			{
				game::self ().set (&qfields::lip, 1.0f);
			}
		}
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_MISC_MDLSETUP));
		if (E (G->self)->ad_frameloop < -2.0f)
		{
			game::self ().set (&qfields::ad_frameloop, qk::ad_MMLOOP_CONSTANT);
		}
		else
		{
			game::self ().set (&qfields::ad_frameloop, qbi::rint (E (G->self)->ad_frameloop));
		}
		if (E (G->self)->ad_skinloop < -2.0f)
		{
			game::self ().set (&qfields::ad_skinloop, qk::ad_MMLOOP_CONSTANT);
		}
		else
		{
			game::self ().set (&qfields::ad_skinloop, qbi::rint (E (G->self)->ad_skinloop));
		}
		if (E (G->self)->ad_rotateloop < -2.0f)
		{
			game::self ().set (&qfields::ad_rotateloop, qk::ad_MMLOOP_CONSTANT);
		}
		else
		{
			game::self ().set (&qfields::ad_rotateloop, qbi::rint (E (G->self)->ad_rotateloop));
		}
		game::self ().set (&qfields::frame, E (G->self)->ad_framestart);
		game::self ().set (&qfields::skin, E (G->self)->ad_skinstart);
	}
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		if (E (G->self)->yaw_speed < 1.0f)
		{
			game::self ().set (&qfields::yaw_speed, 15.0f);
		}
		if (E (G->self)->ad_movespeed < 1.0f)
		{
			game::self ().set (&qfields::ad_movespeed, 50.0f);
		}
		game::self ().set (&qfields::delay, 0.100000001f);
		if (E (G->self)->speed < 0.0500000007f)
		{
			game::self ().set (&qfields::speed, 0.100000001f);
		}
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MOVEMENT));
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC));
	}
	else
	{
		game::self ().set (&qfields::yaw_speed, 0.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_MOVEMENT) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC));
		if (E (G->self)->delay <= 0.0f)
		{
			game::self ().set (&qfields::delay, 0.200000003f);
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_DROPTOFLOOR) != 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
		game::self ().set (&qfields::solid, qk::SOLID_BBOX);
		bi::setmodel (G->self, E (G->self)->mdl);
		if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
		{
			bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		}
		else
		{
			bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		}
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (qc::ad_CheckZeroVector (E (G->self)->ad_facevector) != 0.0f)
		{
			game::self ().set (&qfields::ad_facevector, glm::vec3 (-90.0f, 0.0f, 0.0f));
		}
		bi::traceline (E (G->self)->origin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 1024.0f), 0.0f, G->self);
		QSETF (G->self, fld::origin_z, 530855, E (G->self)->origin.z + 6.0f);
		bi::droptofloor ();
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
		if (E (G->self)->ad_normalangle > 0.0f)
		{
			bi::vectoangles (G->trace_plane_normal);
			QSETV3 (G->self, fld::finalangle, 530866, QV (OFS_RETURN));
			F (OFS_RETURN) = qc::ad_anglemod (E (G->self)->angles.y + 180.0f);
			QSETF (G->self, fld::finalangle_z, 530871, F (OFS_RETURN));
			QSETF (G->self, fld::finalangle, 530875, 0.0f - E (G->self)->finalangle.x);
			bi::makevectors (E (G->self)->finalangle);
			bi::vectoangles (G->v_up);
			QSETV3 (G->self, fld::angles_x, 530881, QV (OFS_RETURN));
		}
	}
	if (E (G->self)->ad_alphastart >= 1.0f)
	{
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
		Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
		Ent (E (G->self)->ad_attachment).set (&qfields::origin, E (G->self)->origin);
		game::self ().set (&qfields::alpha, 0.00999999978f);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	if (E (G->self)->aflag == 1.0f)
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_misc_model_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_model_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_model_off));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc_model.qc:854
void ad_misc_gtkmodel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gtkmodel);
	qc::ad_misc_model ();
}

// ad/ad_misc_model.qc:856
void ad_mapobject_custom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_custom);
	game::self ().set (&qfields::mdl, E (G->self)->model);
	qc::ad_misc_model ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
