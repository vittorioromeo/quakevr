// ad_pushable.cpp -- the game code of QuakeC's ad/ad_pushable.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_pushable.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int oldorigin = 13;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int movedir_z = 98;
constexpr int ad_move_state = 3402;
constexpr int ad_move_state_y = 3403;
constexpr int nextthink = 46;
constexpr int ad_pain_finished = 3035;
constexpr int ad_idletimer = 3504;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_pushable_push = 10003;
constexpr int ad_func_pushable_solid = 10004;
constexpr int ad_func_pushable_movement = 10005;
constexpr int ad_func_pushable_touch = 10006;
constexpr int ad_func_pushable_pain = 10007;
constexpr int ad_func_pushable_death = 10008;
constexpr int ad_pushable_controller_think = 10009;
constexpr int ad_func_pushable_controller_setup = 10010;
constexpr int ad_func_pushable_use = 10011;
constexpr int ad_func_pushable_reset = 10012;
constexpr int ad_func_pushable_off = 10013;
constexpr int ad_func_pushable_on = 10014;
constexpr int ad_func_pushable = 10015;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_pushable.qc:93
void ad_func_pushable_push (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_push);
	// Default monster move type
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// Discrete movement stepping
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	// Can be moved by player
	self.set (&qfields::state, qk::ad_STATE_PUSH);
}

// ad/ad_pushable.qc:101
void ad_func_pushable_solid (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_solid);
	// Blocks projectiles
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// Square bounding box
	self.set (&qfields::solid, qk::SOLID_BSP);
	// No world interaction
	self.set (&qfields::state, qk::ad_STATE_SOLID);
	// Reset touch flag
	self.set (&qfields::ad_inpain, 0.0f);
}

// ad/ad_pushable.qc:110
void ad_func_pushable_movement (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_movement);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (qveq (self->oldorigin, self->origin) && !self->ad_inpain)
	{
		return;
	}
	self.set (&qfields::oldorigin, self->origin);
	self.set (&qfields::ad_inpain, 0.0f);
	if ((self->ad_attack_finished < G->time) && (self->state == qk::ad_STATE_PUSH))
	{
		self.set (&qfields::ad_attack_finished, (G->time + self->waitmin) + (qbi::random () * self->waitmin));
		self.set (&qfields::lefty, self->ad_meleeattack);
		while (frame.turn () && (self->lefty == self->ad_meleeattack))
		{
			self.set (&qfields::lefty, qbi::rint (qbi::random () * 3.0f));
		}
		self.set (&qfields::ad_meleeattack, self->lefty);
		if (self->ad_meleeattack == 1.0f)
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise1, 1.0f, qk::ATTN_NORM);
		}
		else if (self->ad_meleeattack == 2.0f)
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise2, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise3, 1.0f, qk::ATTN_NORM);
		}
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	QSETF (self, fld::velocity_x, 458538, self->ad_finaldest.x * self->speed);
	QSETF (self, fld::velocity_y, 458543, self->ad_finaldest.y * self->speed);
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_PUSH_NOFLRCHECK)))
	{
		bi::makevectors (self->finalangle);
		self.set (&qfields::movedir, qbi::normalize (G->v_forward));
		QSETF (self, fld::movedir_z, 458554, 0.0f);
		self.set (&qfields::ad_bbmins, self->origin + self->mins);
		self.set (&qfields::ad_bbmaxs, self->origin + self->maxs);
		self.set (&qfields::ad_move_state, self->ad_bbmins);
		QSETF (self, fld::ad_move_state, 458573, self->ad_move_state.x + (self->size.x * 0.5f));
		QSETF (self, fld::ad_move_state_y, 458579, self->ad_move_state.y + (self->size.y * 0.5f));
		bi::traceline (self->ad_move_state, self->ad_move_state + glm::vec3 (0.0f, 0.0f, -1024.0f), 0.0f, self);
		self.set (&qfields::t_length, qbi::fabs (G->trace_endpos.z - self->ad_move_state.z));
		if (self->t_length > 0.0f)
		{
			QSETV3 (self, fld::velocity_x, 458601, self->velocity + (self->movedir * self->t_width));
			self.set (&qfields::think, game::Fn (fnum::ad_func_pushable_movement));
			self.set (&qfields::nextthink, G->time + 0.0500000007f);
		}
	}
}

// ad/ad_pushable.qc:180
void ad_func_pushable_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_touch);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_FUNCPUSHABLE && E (G->other)->state == qk::ad_STATE_PUSH)
	{
		qc::ad_func_pushable_solid (self);
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	self.set (&qfields::ad_inpain, 1.0f);
	QSETF (self, fld::ad_pain_finished, 458630, G->time + 0.5f);
	if (QCPP_SNE (self->ad_message2, qstr::empty) && (self->ad_idletimer < G->time))
	{
		if (self->wait > 0.0f)
		{
			QSETF (self, fld::ad_idletimer, 458644, G->time + self->wait);
		}
		qc::ad_centerprint (G->other, self->ad_message2);
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_message2, qstr::empty);
		}
	}
	if (self->ad_oldenemy != G->other || self->ad_meleetimer < G->time)
	{
		self.set (&qfields::ad_oldenemy, G->other);
		self.set (&qfields::dest1, E (self->ad_oldenemy)->origin);
		self.set (&qfields::dest2, E (self->ad_oldenemy)->view_ofs);
		self.set (&qfields::ad_meleetimer, G->time + 0.00999999978f);
	}
	self.set (&qfields::finalangle, E (self->ad_oldenemy)->angles);
	self.set (&qfields::ad_finaldest, E (self->ad_oldenemy)->velocity);
	self.set (&qfields::ad_pos3, self->dest1 - self->dest2);
	self.set (&qfields::ad_bbmins, self->origin + self->mins);
	self.set (&qfields::ad_bbmaxs, self->origin + self->maxs);
	if (self->ad_pos3.z >= self->ad_bbmaxs.z)
	{
		// Stop the bmodel interacting with player
		qc::ad_func_pushable_solid (self);
		return;
	}
	// bmodel can be moved (again)
	qc::ad_func_pushable_push (self);
	// Move the pushable block
	qc::ad_func_pushable_movement (self);
}

// ad/ad_pushable.qc:249
void ad_func_pushable_pain (Ent self, Ent ad_inflictor, Ent, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_pain);
	float ad_loop_count = F (77147); // (read before written on a path: the VM's slot)
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_PUSH_DAMAGE)))
	{
		self.set (&qfields::health, qk::ad_MEGADEATH);
		return;
	}
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	bi::makevectors (E (ad_inflictor)->angles);
	glm::vec3 ad_vel = (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 2.0f;
	while (frame.turn () && (ad_loop_count < 4.0f))
	{
		bi::particle (E (ad_inflictor)->origin,
		              ad_vel * 0.100000001f,
		              self->ad_bleedcolour + qbi::rint (qbi::random () * 7.0f),
		              ad_damage);
		ad_loop_count = ad_loop_count + 1.0f;
	}
}

// ad/ad_pushable.qc:270
void ad_func_pushable_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_death);
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PUSH_DAMAGE)))
	{
		game::self ().set (&qfields::health, qk::ad_MEGADEATH);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 458750, QV (OFS_RETURN));
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		game::self ().set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->self)->ad_target2));
		if (E (E (G->self)->enemy)->ad_classtype == qk::ad_CT_FUNCBREAKSPN)
		{
			Ent (E (G->self)->enemy).set (&qfields::origin, E (G->self)->oldorigin);
			bi::setorigin (E (G->self)->enemy, E (E (G->self)->enemy)->origin);
			Ent (E (G->self)->enemy).set (&qfields::ad_brkvol, E (G->self)->size);
			qc::ad_trigger_ent (Ent (QI (E (G->self)->enemy.bits ())), Ent (QI (E (G->self)->ad_activate.bits ())));
		}
	}
	if (E (G->self)->ad_death_dmg > 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->oldorigin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->oldorigin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->oldorigin.z);
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_SMALL, E (G->self)->oldorigin, game::Str (G->ad_SOUND_REXP3));
		qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, qk::ad_DAMAGEALL);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_deathtarget, qstr::empty)))
	{
		qc::ad_trigger_strs (game::Str (QI (E (G->self)->ad_deathtarget.bits ())),
		                     Ent (QI (E (G->self)->ad_activate.bits ())));
	}
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		qc::ad_trigger_strs (game::Str (QI (E (G->self)->target.bits ())), Ent (QI (E (G->self)->ad_activate.bits ())));
	}
	float t0 = (float)((int)E (E (G->self)->ad_activate)->flags & (int)qk::FL_CLIENT);
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SNE (E (G->self)->message, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		qc::ad_centerprint (Ent (QI (E (G->self)->ad_activate.bits ())), game::Str (QI (E (G->self)->message.bits ())));
	}
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::message, qstr::empty);
		game::self ().set (&qfields::ad_deathtarget, qstr::empty);
		game::self ().set (&qfields::target, qstr::empty);
	}
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::ad_move_state, 458843, QV (OFS_RETURN));
	bi::traceline (E (G->self)->ad_move_state, E (G->self)->ad_move_state + glm::vec3 (0.0f, 0.0f, 1024.0f), 0.0f, G->self);
	if ((G->trace_ent != G->self) && (E (G->trace_ent)->ad_classtype == qk::ad_CT_FUNCPUSHABLE))
	{
		qc::ad_trigger_ent (G->trace_ent, G->self);
	}
	QCALLD (E (G->self)->ad_estate_off);
}

// ad/ad_pushable.qc:338
void ad_pushable_controller_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pushable_controller_think);
	self.set (&qfields::think, game::Fn (fnum::ad_pushable_controller_think));
	QSETF (self, fld::nextthink, 458867, G->time + 0.100000001f);
	if ((float)((int)E (self->owner)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((E (self->owner)->ad_pain_finished > G->time) && (E (self->owner)->state == qk::ad_STATE_PUSH))
	{
		if (!(E (self->owner)->alpha > E (self->owner)->ad_waitmin2))
		{
			return;
		}
		self->owner.set (&qfields::alpha, E (self->owner)->alpha - 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		self.set (&qfields::nextthink, G->time + 0.00999999978f);
		return;
	}
	if (E (self->owner)->alpha < 1.0f)
	{
		self->owner.set (&qfields::alpha, E (self->owner)->alpha + 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		self.set (&qfields::nextthink, G->time + 0.00999999978f);
	}
}

// ad/ad_pushable.qc:365
void ad_func_pushable_controller_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_controller_setup);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
	}
	self->ad_attachment.set (&qfields::owner, self);
	self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	int t0 = self->ad_attachment.ofs ();
	Ent (t0).set (&qfields::origin, qc::ad_bmodel_origin (self));
	bi::setorigin (self->ad_attachment, E (self->ad_attachment)->origin);
	bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_pushable_controller_think));
	self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_pushable.qc:388
void ad_func_pushable_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_use);
	if (E (G->self)->ad_estate == qk::ad_ESTATE_OFF)
	{
		qc::ad_entity_state_on ();
		return;
	}
	qc::ad_func_pushable_push (game::self ());
	game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	QSETF (G->self, fld::velocity_z, 458965, E (G->self)->t_width);
}

// ad/ad_pushable.qc:402
void ad_func_pushable_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_reset);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		return;
	}
	bi::setorigin (G->self, qk::VEC_ORIGIN);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETV3 (G->self, fld::velocity_x, 458978, glm::vec3 (0.0f, 0.0f, 0.0f));
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_pushable.qc:415
void ad_func_pushable_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
}

// ad/ad_pushable.qc:429
void ad_func_pushable_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	qc::ad_func_pushable_push (self);
	bi::setmodel (self, self->mdl);
	if (!self->ad_attachment)
	{
		qc::ad_func_pushable_controller_setup (self);
	}
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::health, self->max_health);
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_PUSH_FLOATING)))
	{
		QSETF (self, fld::origin_z, 459028, self->origin.z + 4.0f);
		self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
		return;
	}
	qc::ad_func_pushable_solid (self);
}

// ad/ad_pushable.qc:460
void ad_func_pushable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	if (E (G->self)->style < qk::ad_PTYPE_ROCK || E (G->self)->style > qk::ad_PTYPE_CUSTOM)
	{
		game::self ().set (&qfields::style, qk::ad_PTYPE_ROCK);
	}
	if (E (G->self)->style == qk::ad_PTYPE_WOOD)
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_WOOD1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_WOOD2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_WOOD3));
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 112.0f);
		}
	}
	else if (E (G->self)->style == qk::ad_PTYPE_GLASS)
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_GLASS1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_GLASS2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_GLASS3));
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 96.0f);
		}
	}
	else if (E (G->self)->style == qk::ad_PTYPE_METAL)
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_METAL1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_METAL2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_METAL3));
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
	}
	else if (E (G->self)->style == qk::ad_PTYPE_BRICK)
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_BRICK1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_BRICK2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_BRICK3));
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
	}
	else if (E (G->self)->style == qk::ad_PTYPE_CUSTOM)
	{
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
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 1.0f);
		}
	}
	else
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_ROCK1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_ROCK2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_ROCK3));
		if (E (G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
	}
	bi::precache_sound (E (G->self)->noise1);
	bi::precache_sound (E (G->self)->noise2);
	bi::precache_sound (E (G->self)->noise3);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCPUSHABLE);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_BREAKABLE);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::mdl, E (G->self)->model);
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 0.5f);
	}
	game::self ().set (&qfields::waitmin, E (G->self)->waitmin * 0.5f);
	game::self ().set (&qfields::state, qk::ad_STATE_PUSH);
	game::self ().set (&qfields::ad_pain_finished, -1.0f);
	if (!QI (E (G->self)->ad_waitmin2))
	{
		game::self ().set (&qfields::ad_waitmin2, 0.600000024f);
	}
	game::self ().set (&qfields::alpha, 1.0f);
	game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_func_pushable_pain));
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_func_pushable_death));
	if (E (G->self)->health <= 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PUSH_DAMAGE) != 0.0f)
		{
			game::self ().set (&qfields::health, 1.0f);
		}
		else
		{
			game::self ().set (&qfields::health, qk::ad_MEGADEATH);
		}
	}
	game::self ().set (&qfields::max_health, E (G->self)->health);
	qc::ad_func_pushable_solid (game::self ());
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setorigin (G->self, qk::VEC_ORIGIN);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	game::self ().set (&qfields::t_width, qbi::rint ((E (G->self)->size.x + E (G->self)->size.y) * 0.5f));
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_pushable_use));
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_pushable_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_pushable_off));
	game::self ().set (&qfields::ad_estate_reset, game::Fn (fnum::ad_func_pushable_reset));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_pushable_touch));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
