// ad_func_insvolume.cpp -- the game code of QuakeC's ad/ad_func_insvolume.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "gview/ad/ad_func_insvolume.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_pos3 = 3075;
constexpr int ad_targetnumber = 3328;
constexpr int pos2 = 533;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_insvolume_check = 11084;
constexpr int ad_func_insvolume_add = 11085;
constexpr int ad_func_insvolume_touch = 11086;
constexpr int ad_func_insvolume_on = 11087;
constexpr int ad_func_insvolume_off = 11088;
constexpr int ad_func_insvolume_controller_think = 11089;
constexpr int ad_func_insvolume_controller_setup = 11090;
constexpr int ad_func_insidevolume = 11091;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm more_than_5_entities_touching_nl {68421}; // "........ More than 5 entities touching!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_insvolume.qc:35
float ad_func_insvolume_check (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_check);
	glm::vec3 ad_targ_mins, ad_targ_maxs;
	if (E (ad_targ)->ad_touching == G->world)
	{
		return 1.0f;
	}
	if (E (ad_targ)->ad_touching.ofs () != self->owner.ofs ())
	{
		return 1.0f;
	}
	if ((float)((int)E (ad_targ)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		ad_targ.set (&qfields::ad_touching, G->world);
		return 1.0f;
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if ((E (self->owner)->ad_no_deadbody == 1.0f) && (E (ad_targ)->health < 1.0f))
		{
			ad_targ.set (&qfields::ad_touching, G->world);
			return 1.0f;
		}
	}
	if (E (ad_targ)->ad_bsporigin != 0.0f)
	{
		int t0 = self->owner.ofs ();
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (ad_targ));
		QSETV3 (t0, fld::ad_pos3, 523415, QV (OFS_RETURN));
		ad_targ_mins = E (self->owner)->ad_pos3 - (E (ad_targ)->size * 0.5f);
		ad_targ_maxs = E (self->owner)->ad_pos3 + (E (ad_targ)->size * 0.5f);
	}
	else
	{
		QSETV3 (self->owner, fld::ad_pos3, 523430, E (ad_targ)->origin);
		ad_targ_mins = E (self->owner)->ad_pos3 + E (ad_targ)->mins;
		ad_targ_maxs = E (self->owner)->ad_pos3 + E (ad_targ)->maxs;
	}
	if ((ad_targ_maxs.x < E (self->owner)->dest1.x) || (ad_targ_maxs.y < E (self->owner)->dest1.y) ||
	    (ad_targ_maxs.z < E (self->owner)->dest1.z))
	{
		ad_targ.set (&qfields::ad_touching, G->world);
		self->owner.set (&qfields::ad_targetnumber, qk::ad_NEGATIVE);
		return 1.0f;
	}
	if ((ad_targ_mins.x > E (self->owner)->dest2.x) || (ad_targ_mins.y > E (self->owner)->dest2.y) ||
	    (ad_targ_mins.z > E (self->owner)->dest2.z))
	{
		ad_targ.set (&qfields::ad_touching, G->world);
		self->owner.set (&qfields::ad_targetnumber, qk::ad_NEGATIVE);
		return 1.0f;
	}
	if (ad_targ_mins.x < E (self->owner)->dest1.x)
	{
		return 0.0f;
	}
	if (ad_targ_mins.y < E (self->owner)->dest1.y)
	{
		return 0.0f;
	}
	if (ad_targ_mins.z < E (self->owner)->dest1.z)
	{
		return 0.0f;
	}
	if (ad_targ_maxs.x > E (self->owner)->dest2.x)
	{
		return 0.0f;
	}
	if (ad_targ_maxs.y > E (self->owner)->dest2.y)
	{
		return 0.0f;
	}
	if (ad_targ_maxs.z > E (self->owner)->dest2.z)
	{
		return 0.0f;
	}
	self->owner.set (&qfields::ad_targetnumber, 1.0f);
	return 0.0f;
}

// ad/ad_func_insvolume.qc:106
void ad_func_insvolume_add (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_add);
	if (self->ad_tno1 == G->world)
	{
		self.set (&qfields::ad_tno1, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		return;
	}
	if (self->ad_tno2 == G->world)
	{
		self.set (&qfields::ad_tno2, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		return;
	}
	if (self->ad_tno3 == G->world)
	{
		self.set (&qfields::ad_tno3, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		return;
	}
	if (self->ad_tno4 == G->world)
	{
		self.set (&qfields::ad_tno4, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		return;
	}
	if (self->ad_tno5 == G->world)
	{
		self.set (&qfields::ad_tno5, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		return;
	}
	if (self->ad_pain_finished < G->time)
	{
		self.set (&qfields::ad_pain_finished, G->time + 3.0f);
		bi::dprint (qstr::more_than_5_entities_touching_nl);
	}
}

// ad/ad_func_insvolume.qc:123
void ad_func_insvolume_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_touch);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->other)->ad_touching == self)
	{
		return;
	}
	if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
	{
		if (QI (QCPP_SNE (self->ad_message2, E (G->other)->targetname)))
		{
			return;
		}
	}
	self.set (&qfields::lefty, 0.0f);
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_FUNC_INSVOLPLAYER);
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT));
	}
	if (t0 && QF (t1))
	{
		self.set (&qfields::lefty, 1.0f);
	}
	else
	{
		t0 = (float)((int)self->spawnflags & (int)qk::ad_FUNC_INSVOLMONSTER);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER));
		}
		if (t0 && QF (t1))
		{
			if (self->ad_no_deadbody == 0.0f)
			{
				self.set (&qfields::lefty, 1.0f);
			}
			else
			{
				if ((self->ad_no_deadbody == 1.0f) && (E (G->other)->health > 0.0f))
				{
					self.set (&qfields::lefty, 1.0f);
				}
			}
		}
		else
		{
			t0 = (float)((int)self->spawnflags & (int)qk::ad_FUNC_INSVOLITEM);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->flags & (int)qk::FL_ITEM));
			}
			if (t0 && QF (t1))
			{
				self.set (&qfields::lefty, 1.0f);
			}
			else
			{
				if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_INSVOLPUSHABLE) &&
				    (E (G->other)->ad_classtype == qk::ad_CT_FUNCPUSHABLE))
				{
					self.set (&qfields::lefty, 1.0f);
				}
			}
		}
	}
	if (self->lefty == 0.0f)
	{
		return;
	}
	if (E (G->other)->ad_touching == G->world)
	{
		qc::ad_func_insvolume_add (self, G->other);
	}
}

// ad/ad_func_insvolume.qc:163
void ad_func_insvolume_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
}

// ad/ad_func_insvolume.qc:178
void ad_func_insvolume_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
}

// ad/ad_func_insvolume.qc:190
void ad_func_insvolume_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_controller_think);
	const Ent self = game::self ();
	self.set (&qfields::think, game::Fn (fnum::ad_func_insvolume_controller_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	QSETI (self->owner, fld::ad_targetnumber, 523690, I (616));
	if ((float)((int)E (self->owner)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((E (self->owner)->ad_tno1 != G->world) || (E (self->owner)->ad_tno2 != G->world) ||
	    (E (self->owner)->ad_tno3 != G->world) || (E (self->owner)->ad_tno4 != G->world) ||
	    (E (self->owner)->ad_tno5 != G->world))
	{
		if (qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno1.bits ()))) == 1.0f)
		{
			self->owner.set (&qfields::ad_tno1, G->world);
		}
		if (qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno2.bits ()))) == 1.0f)
		{
			self->owner.set (&qfields::ad_tno2, G->world);
		}
		if (qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno3.bits ()))) == 1.0f)
		{
			self->owner.set (&qfields::ad_tno3, G->world);
		}
		if (qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno4.bits ()))) == 1.0f)
		{
			self->owner.set (&qfields::ad_tno4, G->world);
		}
		if (qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno5.bits ()))) == 1.0f)
		{
			self->owner.set (&qfields::ad_tno5, G->world);
		}
		if (E (self->owner)->ad_targetnumber == 1.0f)
		{
			if (!QI (QCPP_SNE (E (self->owner)->target, qstr::empty)))
			{
				return;
			}
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->target.bits ())), self->owner);
			if (!(E (self->owner)->wait < 0.0f))
			{
				return;
			}
			self->owner.set (&qfields::target, qstr::empty);
			return;
		}
		if (E (self->owner)->ad_targetnumber == qk::ad_NEGATIVE)
		{
			if (!QI (QCPP_SNE (E (self->owner)->message, qstr::empty)))
			{
				return;
			}
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->message.bits ())), self->owner);
			if (!(E (self->owner)->wait < 0.0f))
			{
				return;
			}
			self->owner.set (&qfields::message, qstr::empty);
			return;
		}
		if (QI (QCPP_SNE (E (self->owner)->ad_target2, qstr::empty)))
		{
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->ad_target2.bits ())), self->owner);
		}
	}
}

// ad/ad_func_insvolume.qc:238
void ad_func_insvolume_controller_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_controller_setup);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
	}
	self->ad_attachment.set (&qfields::owner, self);
	self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	bi::setorigin (self->ad_attachment, self->oldorigin + glm::vec3 (0.0f, 0.0f, 32.0f));
	bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_func_insvolume_controller_think));
	self->ad_attachment.set (&qfields::nextthink, (G->time + 0.100000001f) + self->delay);
}

// ad/ad_func_insvolume.qc:260
void ad_func_insidevolume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insidevolume);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCINSVOLUME);
	game::self ().set (&qfields::ad_nodebuginfo, 1.0f);
	qc::ad_InitTrigger (game::self ());
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	game::self ().set (&qfields::pos1, E (G->self)->size * 0.5f);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::pos2, 523874, QV (OFS_RETURN));
	game::self ().set (&qfields::dest1, E (G->self)->pos2 - E (G->self)->pos1);
	game::self ().set (&qfields::dest2, E (G->self)->pos2 + E (G->self)->pos1);
	game::self ().set (&qfields::max_health, 0.0f);
	game::self ().set (&qfields::health, 0.0f);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	if (E (G->self)->delay < 0.0f)
	{
		game::self ().set (&qfields::delay, 0.0f);
	}
	game::self ().set (&qfields::ad_tno5, G->world);
	game::self ().set (&qfields::ad_tno4, G->world);
	game::self ().set (&qfields::ad_tno3, G->world);
	game::self ().set (&qfields::ad_tno2, G->world);
	game::self ().set (&qfields::ad_tno1, G->world);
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
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_insvolume_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_insvolume_off));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_insvolume_touch));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
	}
	else
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_insvolume_controller_setup));
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
