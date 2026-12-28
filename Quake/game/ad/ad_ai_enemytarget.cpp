// ad_ai_enemytarget.cpp -- the game code of QuakeC's ad/ad_ai_enemytarget.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "gview/ad/ad_ai_enemytarget.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int view_ofs_z = 64;
constexpr int ad_classtype = 3226;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SUB_takedEnemyTarget = 10091;
constexpr int ad_SUB_flagsEnemyTarget = 10092;
constexpr int ad_SUB_angEnemyTarget = 10093;
constexpr int ad_SUB_healthEnemyTarget = 10094;
constexpr int ad_SUB_orgEnemyTarget = 10095;
constexpr int ad_SUB_entEnemyTarget = 10096;
constexpr int ad_SUB_switchEnemyTarget = 10098;
constexpr int ad_SUB_removeEnemyTarget = 10099;
constexpr int ad_SUB_updateEnemyTarget = 10100;
constexpr int ad_SUB_setupEnemyTarget = 10101;
constexpr int ad_SUB_Remove = 9731;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_enemytarget.qc:24
float ad_SUB_takedEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_takedEnemyTarget);
	if (!self->enemy)
	{
		return -1.0f;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return E (E (self->enemy)->enemy)->takedamage;
		}
		return E (self->enemy)->takedamage;
	}
	return E (self->enemy)->takedamage;
}

// ad/ad_ai_enemytarget.qc:37
float ad_SUB_flagsEnemyTarget (Ent self, float ad_bitflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_flagsEnemyTarget);
	if (!self->enemy)
	{
		return -1.0f;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return (float)((int)E (E (self->enemy)->enemy)->flags & (int)ad_bitflag);
		}
		return (float)((int)E (self->enemy)->flags & (int)ad_bitflag);
	}
	return (float)((int)E (self->enemy)->flags & (int)ad_bitflag);
}

// ad/ad_ai_enemytarget.qc:50
glm::vec3 ad_SUB_angEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_angEnemyTarget);
	if (!self->enemy)
	{
		return qk::VEC_ORIGIN;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return E (E (self->enemy)->enemy)->angles;
		}
		return E (self->enemy)->angles;
	}
	return E (self->enemy)->angles;
}

// ad/ad_ai_enemytarget.qc:63
float ad_SUB_healthEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_healthEnemyTarget);
	if (!self->enemy)
	{
		return -1.0f;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return E (E (self->enemy)->enemy)->health;
		}
		return E (self->enemy)->health;
	}
	return E (self->enemy)->health;
}

// ad/ad_ai_enemytarget.qc:76
glm::vec3 ad_SUB_orgEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_orgEnemyTarget);
	if (!self->enemy)
	{
		return qk::VEC_ORIGIN;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return E (E (self->enemy)->enemy)->origin;
		}
		return E (self->enemy)->origin;
	}
	return E (self->enemy)->origin;
}

// ad/ad_ai_enemytarget.qc:89
Ent ad_SUB_entEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_entEnemyTarget);
	if (!self->enemy)
	{
		return G->world;
	}
	if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		if (E (self->enemy)->state == qk::ad_STATE_ON)
		{
			return E (self->enemy)->enemy;
		}
		return self->enemy;
	}
	return self->enemy;
}

// ad/ad_ai_enemytarget.qc:116
void ad_SUB_switchEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_switchEnemyTarget);
	if (E (self->ad_enemytarget)->ad_classtype != qk::ad_CT_ENEMYTARGET)
	{
		return;
	}
	self->ad_enemytarget.set (&qfields::state, qk::ad_STATE_OFF);
	self.set (&qfields::enemy, E (self->ad_enemytarget)->enemy);
	self.set (&qfields::ad_enemytargetlock, G->time + 2.0f);
}

// ad/ad_ai_enemytarget.qc:130
void ad_SUB_removeEnemyTarget (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_removeEnemyTarget);
	if (E (E (ad_targ)->ad_enemytarget)->ad_classtype != qk::ad_CT_ENEMYTARGET)
	{
		return;
	}
	E (ad_targ)->ad_enemytarget.set (&qfields::state, qk::ad_STATE_OFF);
	E (ad_targ)->ad_enemytarget.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	E (ad_targ)->ad_enemytarget.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_ai_enemytarget.qc:140
void ad_SUB_updateEnemyTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_updateEnemyTarget);
	if (E (self->owner)->health < 1.0f)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
		return;
	}
	if (self->state == qk::ad_STATE_ON)
	{
		if ((self->waitmin < G->time) && (self->wait > 0.0f))
		{
			int t0 = QI (G->time + self->wait);
			F (OFS_RETURN) = qbi::random ();
			self.set (&qfields::waitmin, QF (t0) + (F (OFS_RETURN) * self->wait));
			F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (self).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (467262, 2, game::entrySelf<qc::ad_range_distance>);
			self.set (&qfields::ad_enemydist, F (OFS_RETURN));
			if (self->ad_enemydist < qk::ad_MONAI_ABOVEMELEE)
			{
				QSETF (self, fld::view_ofs_z, 467269, self->height);
			}
			else
			{
				QSETI (self, fld::view_ofs_z, 467279, QI ((self->height * 0.25f) + ((self->height * 0.75f) * qbi::random ())));
			}
		}
		self.set (&qfields::lip, bi::pointcontents (E (self->enemy)->origin + self->view_ofs));
		if ((self->lip == qk::CONTENT_SOLID) || (self->lip == qk::CONTENT_SKY))
		{
			bi::traceline (E (self->enemy)->origin, E (self->enemy)->origin + self->view_ofs, 1.0f, self);
			bi::setorigin (self, G->trace_endpos);
		}
		else
		{
			bi::setorigin (self, E (self->enemy)->origin + self->view_ofs);
		}
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_updateEnemyTarget));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_ai_enemytarget.qc:179
float ad_SUB_setupEnemyTarget (Ent self, Ent ad_targ, float ad_zoffset, float ad_rndtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_setupEnemyTarget);
	if (E (ad_targ)->movetype == qk::MOVETYPE_FLY)
	{
		return 0.0f;
	}
	if (self->ad_enemytargetlock > G->time)
	{
		if (!self->ad_enemytarget)
		{
			return 0.0f;
		}
		self->ad_enemytarget.set (&qfields::state, qk::ad_STATE_OFF);
		self.set (&qfields::enemy, E (self->ad_enemytarget)->enemy);
		return 0.0f;
	}
	if (!self->ad_enemytarget)
	{
		self.set (&qfields::ad_enemytarget, bi::spawn ());
		self->ad_enemytarget.set (&qfields::owner, self);
		QSETF (self->ad_enemytarget, fld::ad_classtype, 467349, qk::ad_CT_ENEMYTARGET);
		if ((G->ad_developer > 0.0f) && !qc::ad_query_configflag (qk::ad_SVR_DEVHELPER))
		{
			self->ad_enemytarget.set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
			self->ad_enemytarget.set (&qfields::skin, qk::ad_SPNMARK_PURPLE);
			bi::setmodel (self->ad_enemytarget, E (self->ad_enemytarget)->mdl);
		}
		bi::setsize (self->ad_enemytarget, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_enemytarget.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_enemytarget.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_enemytarget.set (&qfields::health, qk::ad_LARGE_TIMER);
		self->ad_enemytarget.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		self->ad_enemytarget.set (&qfields::wait, 0.0f);
	}
	else if (self->ad_bossflag != 0.0f)
	{
		self->ad_enemytarget.set (&qfields::wait, 0.0f);
	}
	else
	{
		self->ad_enemytarget.set (&qfields::wait, ad_rndtimer);
	}
	self->ad_enemytarget.set (&qfields::state, qk::ad_STATE_ON);
	float t0 = self->ad_enemytarget.bits ();
	QSETF (self->ad_enemytarget, fld::view_ofs_z, 467407, ad_zoffset);
	Ent (QI (t0)).set (&qfields::height, ad_zoffset);
	self->ad_enemytarget.set (&qfields::enemy, ad_targ);
	self->ad_enemytarget.set (&qfields::think, game::Fn (fnum::ad_SUB_updateEnemyTarget));
	self->ad_enemytarget.set (&qfields::nextthink, G->time + 0.100000001f);
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
