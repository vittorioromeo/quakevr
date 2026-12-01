// ad_func_insvolume.cpp -- the game code of QuakeC's ad/ad_func_insvolume.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "gview/ad/ad_func_insvolume.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_pos3 = 3075;
constexpr int ad_targetnumber = 3328;
constexpr int pos2 = 533;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int t0, t7;
	glm::vec3 ad_targ_mins, ad_targ_maxs;
	// if (ad_targ.ad_touching == world) return ad_TRUE;
	if (E (ad_targ)->ad_touching == G->world)
	{
		return G->TRUE_;
	}
	// if (ad_targ.ad_touching != self.owner) return ad_TRUE;
	t7 = self->owner.ofs ();
	if (E (ad_targ)->ad_touching.ofs () != t7)
	{
		return G->TRUE_;
	}
	// if (ad_targ.ad_estate & ad_ESTATE_BLOCK) { ad_targ.ad_touching = world; return ad_TRUE; }
	if ((float)((int)E (ad_targ)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		ad_targ.set (&qfields::ad_touching, G->world);
		return G->TRUE_;
	}
	// if (ad_targ.flags & ad_FL_MONSTER) {
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.owner.ad_no_deadbody == 1 && ad_targ.health < 1) {
		t0 = QI (E (self->owner)->ad_no_deadbody == 1.0f);
		if (t0)
		{
			t7 = QI (E (ad_targ)->health < 1.0f);
		}
		if (QF (t0) && QF (t7))
		{
			// ad_targ.ad_touching = world;
			ad_targ.set (&qfields::ad_touching, G->world);
			// return ad_TRUE;
			return G->TRUE_;
		}
		// if (ad_targ.ad_bsporigin) {
	}
	if (E (ad_targ)->ad_bsporigin != 0.0f)
	{
		// self.owner.ad_pos3 = ad_bmodel_origin(ad_targ);
		t0 = self->owner.ofs ();
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (ad_targ));
		t7 = QCPP_ADDRESS (t0, fld::ad_pos3, 523415);
		QCPP_STOREPV3 (t7, QV (OFS_RETURN));
		// ad_targ_mins = self.owner.ad_pos3 - (ad_targ.size*0.5);
		ad_targ_mins = E (self->owner)->ad_pos3 - (E (ad_targ)->size * 0.5f);
		// ad_targ_maxs = self.owner.ad_pos3 + (ad_targ.size*0.5);
		ad_targ_maxs = E (self->owner)->ad_pos3 + (E (ad_targ)->size * 0.5f);
		// else {
		// self.owner.ad_pos3 = ad_targ.origin;
	}
	else
	{
		t7 = QCPP_ADDRESS (self->owner, fld::ad_pos3, 523430);
		QCPP_STOREPV3 (t7, E (ad_targ)->origin);
		// ad_targ_mins = self.owner.ad_pos3 + ad_targ.mins;
		ad_targ_mins = E (self->owner)->ad_pos3 + E (ad_targ)->mins;
		// ad_targ_maxs = self.owner.ad_pos3 + ad_targ.maxs;
		ad_targ_maxs = E (self->owner)->ad_pos3 + E (ad_targ)->maxs;
		// if (ad_targ_maxs_x < self.owner.dest1_x || ad_targ_maxs_y < self.owner.dest1_y ||
	}
	t0 = QI (ad_targ_maxs.x < E (self->owner)->dest1.x);
	if (!t0)
	{
		t7 = QI (ad_targ_maxs.y < E (self->owner)->dest1.y);
	}
	t0 = QI (QF (t0) || QF (t7));
	if (!t0)
	{
		// ad_targ_maxs_z < self.owner.dest1_z) {
		t7 = QI (ad_targ_maxs.z < E (self->owner)->dest1.z);
	}
	if (QF (t0) || QF (t7))
	{
		// ad_targ.ad_touching = world;
		ad_targ.set (&qfields::ad_touching, G->world);
		// self.owner.ad_targetnumber = ad_NEGATIVE;
		self->owner.set (&qfields::ad_targetnumber, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// if (ad_targ_mins_x > self.owner.dest2_x || ad_targ_mins_y > self.owner.dest2_y ||
	t0 = QI (ad_targ_mins.x > E (self->owner)->dest2.x);
	if (!t0)
	{
		t7 = QI (ad_targ_mins.y > E (self->owner)->dest2.y);
	}
	t0 = QI (QF (t0) || QF (t7));
	if (!t0)
	{
		// ad_targ_mins_z > self.owner.dest2_z) {
		t7 = QI (ad_targ_mins.z > E (self->owner)->dest2.z);
	}
	if (QF (t0) || QF (t7))
	{
		// ad_targ.ad_touching = world;
		ad_targ.set (&qfields::ad_touching, G->world);
		// self.owner.ad_targetnumber = ad_NEGATIVE;
		self->owner.set (&qfields::ad_targetnumber, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// if (ad_targ_mins_x < self.owner.dest1_x) return ad_FALSE;
	if (ad_targ_mins.x < E (self->owner)->dest1.x)
	{
		return 0.0f;
	}
	// if (ad_targ_mins_y < self.owner.dest1_y) return ad_FALSE;
	if (ad_targ_mins.y < E (self->owner)->dest1.y)
	{
		return 0.0f;
	}
	// if (ad_targ_mins_z < self.owner.dest1_z) return ad_FALSE;
	if (ad_targ_mins.z < E (self->owner)->dest1.z)
	{
		return 0.0f;
	}
	// if (ad_targ_maxs_x > self.owner.dest2_x) return ad_FALSE;
	if (ad_targ_maxs.x > E (self->owner)->dest2.x)
	{
		return 0.0f;
	}
	// if (ad_targ_maxs_y > self.owner.dest2_y) return ad_FALSE;
	if (ad_targ_maxs.y > E (self->owner)->dest2.y)
	{
		return 0.0f;
	}
	// if (ad_targ_maxs_z > self.owner.dest2_z) return ad_FALSE;
	if (ad_targ_maxs.z > E (self->owner)->dest2.z)
	{
		return 0.0f;
	}
	// self.owner.ad_targetnumber = ad_TRUE;
	self->owner.set (&qfields::ad_targetnumber, G->TRUE_);
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_func_insvolume.qc:106
void ad_func_insvolume_add (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_add);
	// if (self.ad_tno1 == world) { self.ad_tno1 = ad_targ; ad_targ.ad_touching = self; }
	if (self->ad_tno1 == G->world)
	{
		self.set (&qfields::ad_tno1, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		// };
		return;
	}
	// else if (self.ad_tno2 == world) { self.ad_tno2 = ad_targ; ad_targ.ad_touching = self; }
	if (self->ad_tno2 == G->world)
	{
		self.set (&qfields::ad_tno2, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		// };
		return;
	}
	// else if (self.ad_tno3 == world) { self.ad_tno3 = ad_targ; ad_targ.ad_touching = self; }
	if (self->ad_tno3 == G->world)
	{
		self.set (&qfields::ad_tno3, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		// };
		return;
	}
	// else if (self.ad_tno4 == world) { self.ad_tno4 = ad_targ; ad_targ.ad_touching = self; }
	if (self->ad_tno4 == G->world)
	{
		self.set (&qfields::ad_tno4, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		// };
		return;
	}
	// else if (self.ad_tno5 == world) { self.ad_tno5 = ad_targ; ad_targ.ad_touching = self; }
	if (self->ad_tno5 == G->world)
	{
		self.set (&qfields::ad_tno5, ad_targ);
		ad_targ.set (&qfields::ad_touching, self);
		// };
		return;
	}
	// if (self.ad_pain_finished < time) {
	if (self->ad_pain_finished < G->time)
	{
		// self.ad_pain_finished = time + 3;
		self.set (&qfields::ad_pain_finished, G->time + 3.0f);
		// dprint("\b[INSVOL]\b More than 5 entities touching!\n");
		bi::dprint (qstr::more_than_5_entities_touching_nl);
	}
	// };
}

// ad/ad_func_insvolume.qc:123
void ad_func_insvolume_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_touch);
	float t0;
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (other.ad_touching == self) return;
	if (E (G->other)->ad_touching == self)
	{
		return;
	}
	// if (self.ad_message2 != "") {
	if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
	{
		// if (self.ad_message2 != other.targetname) return;
		if (QI (QCPP_SNE (self->ad_message2, E (G->other)->targetname)))
		{
			return;
		}
		// self.lefty = ad_FALSE;
	}
	self.set (&qfields::lefty, 0.0f);
	// if (self.spawnflags & ad_FUNC_INSVOLPLAYER && other.flags & ad_FL_CLIENT)
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_));
	}
	if (t0 && QF (t1))
	{
		// self.lefty = ad_TRUE;
		self.set (&qfields::lefty, G->TRUE_);
		// else if (self.spawnflags & ad_FUNC_INSVOLMONSTER && other.flags & ad_FL_MONSTER) {
	}
	else
	{
		t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 && QF (t1))
		{
			// if (self.ad_no_deadbody == 0) self.lefty = ad_TRUE;
			if (self->ad_no_deadbody == 0.0f)
			{
				self.set (&qfields::lefty, G->TRUE_);
				// else if (self.ad_no_deadbody == 1 && other.health > 0)
			}
			else
			{
				t0 = self->ad_no_deadbody == 1.0f;
				if (QI (t0))
				{
					t1 = QI (E (G->other)->health > 0.0f);
				}
				if (t0 && QF (t1))
				{
					// self.lefty = ad_TRUE;
					self.set (&qfields::lefty, G->TRUE_);
				}
				// else if (self.spawnflags & ad_FUNC_INSVOLITEM && other.flags & ad_FL_ITEM)
			}
		}
		else
		{
			t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
			}
			if (t0 && QF (t1))
			{
				// self.lefty = ad_TRUE;
				self.set (&qfields::lefty, G->TRUE_);
				// else if (self.spawnflags & ad_FUNC_INSVOLPUSHABLE && other.ad_classtype == ad_CT_FUNCPUSHABLE)
			}
			else
			{
				t0 = (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
				t1 = QI (t0 != 0.0f);
				if (t1)
				{
					t1 = QI (E (G->other)->ad_classtype == G->ad_CT_FUNCPUSHABLE);
				}
				if (t0 && QF (t1))
				{
					// self.lefty = ad_TRUE;
					self.set (&qfields::lefty, G->TRUE_);
				}
				// if (self.lefty == ad_FALSE) return;
			}
		}
	}
	if (self->lefty == G->cVR_OffHand)
	{
		return;
	}
	// if (other.ad_touching == world)
	if (E (G->other)->ad_touching == G->world)
	{
		// ad_func_insvolume_add(other);
		qc::ad_func_insvolume_add (self, G->other);
	}
	// };
}

// ad/ad_func_insvolume.qc:163
void ad_func_insvolume_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_on);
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
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// };
}

// ad/ad_func_insvolume.qc:178
void ad_func_insvolume_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_off);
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
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
}

// ad/ad_func_insvolume.qc:190
void ad_func_insvolume_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_controller_think);
	const Ent self = game::self ();
	int t0, t1;
	// self.think = ad_func_insvolume_controller_think;
	self.set (&qfields::think, G->ad_func_insvolume_controller_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.owner.ad_targetnumber = ad_FALSE;
	t1 = QCPP_ADDRESS (self->owner, fld::ad_targetnumber, 523690);
	QCPP_STOREP (t1, I (616));
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (self->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.owner.ad_tno1 != world || self.owner.ad_tno2 != world ||
	t0 = QI (E (self->owner)->ad_tno1 != G->world);
	if (!t0)
	{
		t1 = QI (E (self->owner)->ad_tno2 != G->world);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// self.owner.ad_tno3 != world || self.owner.ad_tno4 != world ||
		t1 = QI (E (self->owner)->ad_tno3 != G->world);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (self->owner)->ad_tno4 != G->world);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// self.owner.ad_tno5 != world) {
		t1 = QI (E (self->owner)->ad_tno5 != G->world);
	}
	if (QF (t0) || QF (t1))
	{
		// if (ad_func_insvolume_check(self.owner.ad_tno1) == ad_TRUE) self.owner.ad_tno1 = world;
		F (OFS_RETURN) = qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno1.bits ())));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			self->owner.set (&qfields::ad_tno1, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno2) == ad_TRUE) self.owner.ad_tno2 = world;
		F (OFS_RETURN) = qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno2.bits ())));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			self->owner.set (&qfields::ad_tno2, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno3) == ad_TRUE) self.owner.ad_tno3 = world;
		F (OFS_RETURN) = qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno3.bits ())));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			self->owner.set (&qfields::ad_tno3, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno4) == ad_TRUE) self.owner.ad_tno4 = world;
		F (OFS_RETURN) = qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno4.bits ())));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			self->owner.set (&qfields::ad_tno4, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno5) == ad_TRUE) self.owner.ad_tno5 = world;
		F (OFS_RETURN) = qc::ad_func_insvolume_check (self, Ent (QI (E (self->owner)->ad_tno5.bits ())));
		if (F (OFS_RETURN) == G->TRUE_)
		{
			self->owner.set (&qfields::ad_tno5, G->world);
		}
		// if (self.owner.ad_targetnumber == ad_TRUE) {
		if (E (self->owner)->ad_targetnumber == G->TRUE_)
		{
			// if (self.owner.target != "") {
			if (!QI (QCPP_SNE (E (self->owner)->target, qstr::empty)))
			{
				return;
			}
			// ad_trigger_strs(self.owner.target, self.owner);
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->target.bits ())), self->owner);
			// if (self.owner.wait < 0) self.owner.target = "";
			if (!(E (self->owner)->wait < 0.0f))
			{
				return;
			}
			self->owner.set (&qfields::target, qstr::empty);
			// };
			return;
		}
		// else if (self.owner.ad_targetnumber == ad_NEGATIVE) {
		if (E (self->owner)->ad_targetnumber == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.owner.message != "") {
			if (!QI (QCPP_SNE (E (self->owner)->message, qstr::empty)))
			{
				return;
			}
			// ad_trigger_strs(self.owner.message, self.owner);
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->message.bits ())), self->owner);
			// if (self.owner.wait < 0) self.owner.message = "";
			if (!(E (self->owner)->wait < 0.0f))
			{
				return;
			}
			self->owner.set (&qfields::message, qstr::empty);
			// };
			return;
		}
		// if (self.owner.ad_target2 != "") {
		if (QI (QCPP_SNE (E (self->owner)->ad_target2, qstr::empty)))
		{
			// ad_trigger_strs(self.owner.ad_target2, self.owner);
			qc::ad_trigger_strs (game::Str (QI (E (self->owner)->ad_target2.bits ())), self->owner);
		}
		// };
	}
}

// ad/ad_func_insvolume.qc:238
void ad_func_insvolume_controller_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insvolume_controller_setup);
	int t1;
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
	}
	// self.ad_attachment.owner = self;
	self->ad_attachment.set (&qfields::owner, self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	self->ad_attachment.set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	self->ad_attachment.set (&qfields::movetype, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	self->ad_attachment.set (&qfields::solid, 0.0f);
	// self.oldorigin = ad_bmodel_origin(self);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	// setorigin(self.ad_attachment, self.oldorigin + '0 0 32');
	bi::setorigin (self->ad_attachment, self->oldorigin + glm::vec3 (0.0f, 0.0f, 32.0f));
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.think = ad_func_insvolume_controller_think;
	self->ad_attachment.set (&qfields::think, G->ad_func_insvolume_controller_think);
	// self.ad_attachment.nextthink = time + 0.1 + self.delay;
	t1 = QI ((G->time + 0.100000001f) + self->delay);
	self->ad_attachment.set (&qfields::nextthink, QF (t1));
	// };
}

// ad/ad_func_insvolume.qc:260
void ad_func_insidevolume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_insidevolume);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.angles = '0 0 0'; self.movedir = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_classtype = ad_CT_FUNCINSVOLUME;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCINSVOLUME);
	// self.ad_nodebuginfo = ad_TRUE;
	game::self ().set (&qfields::ad_nodebuginfo, G->TRUE_);
	// ad_InitTrigger ();
	qc::ad_InitTrigger (game::self ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	// self.pos1 = self.size * 0.5;
	game::self ().set (&qfields::pos1, E (G->self)->size * 0.5f);
	// self.pos2 = ad_bmodel_origin(self);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::pos2, 523874, QV (OFS_RETURN));
	// self.dest1 = self.pos2 - self.pos1;
	game::self ().set (&qfields::dest1, E (G->self)->pos2 - E (G->self)->pos1);
	// self.dest2 = self.pos2 + self.pos1;
	game::self ().set (&qfields::dest2, E (G->self)->pos2 + E (G->self)->pos1);
	// self.health = self.max_health = 0;
	game::self ().set (&qfields::max_health, 0.0f);
	game::self ().set (&qfields::health, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// if (self.delay < 0) self.delay = 0;
	if (E (G->self)->delay < 0.0f)
	{
		game::self ().set (&qfields::delay, 0.0f);
	}
	// self.ad_tno1 = self.ad_tno2 = self.ad_tno3 = self.ad_tno4 = self.ad_tno5 = world;
	game::self ().set (&qfields::ad_tno5, G->world);
	game::self ().set (&qfields::ad_tno4, G->world);
	game::self ().set (&qfields::ad_tno3, G->world);
	game::self ().set (&qfields::ad_tno2, G->world);
	game::self ().set (&qfields::ad_tno1, G->world);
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
	// self.ad_estate_on = ad_func_insvolume_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_insvolume_on);
	// self.ad_estate_off = ad_func_insvolume_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_insvolume_off);
	// self.touch = ad_func_insvolume_touch;
	game::self ().set (&qfields::touch, G->ad_func_insvolume_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// else self.ad_estate_on();
	}
	else
	{
		QCALLD (E (G->self)->ad_estate_on);
		// self.think = ad_func_insvolume_controller_setup;
	}
	game::self ().set (&qfields::think, G->ad_func_insvolume_controller_setup);
	// self.nextthink = time + 0.2;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_insvolume_check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_func_insvolume_check (game::self (), Ent (I (OFS_PARM0)));
}
void ad_func_insvolume_add ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_add (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_func_insvolume_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_touch (game::self ());
	QCPP_DONEG ();
}
void ad_func_insvolume_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_insvolume_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_insvolume_controller_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_controller_think ();
	QCPP_DONEG ();
}
void ad_func_insvolume_controller_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insvolume_controller_setup (game::self ());
	QCPP_DONEG ();
}
void ad_func_insidevolume ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_insidevolume ();
	QCPP_DONEG ();
}
} // namespace qct
