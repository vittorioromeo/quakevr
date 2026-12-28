// ad_ai_minions.cpp -- the game code of QuakeC's ad/ad_ai_minions.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad_mon_spider.h"
#include "decls/ad_mon_voreling.h"
#include "gview/ad/ad_ai_minions.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_setup_minionsupport = 10206;
constexpr int ad_update_minioncount = 10207;
constexpr int ad_query_minionactive = 10208;
constexpr int ad_delete_minionspace = 10209;
constexpr int ad_touch_minionspace = 10210;
constexpr int ad_setup_minionspace = 10211;
constexpr int ad_test_minionspace = 10212;
constexpr int ad_find_minionspace = 10213;
constexpr int ad_Explode_Egg = 10214;
constexpr int ad_Hatch_Egg = 10215;
constexpr int ad_Create_Egg = 10216;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_minions.qc:35
void ad_setup_minionsupport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_minionsupport);
	self.set (&qfields::ad_minion_active, 1.0f);
	self.set (&qfields::ad_minion_count, 0.0f);
	self.set (&qfields::ad_minion_trigger, 0.0f);
	if (!QI (self->ad_minion_maxcount))
	{
		self.set (&qfields::ad_minion_maxcount, qk::ad_MIN_MAXACTIVE);
	}
	if (!QI (self->ad_minion_maxtrigger))
	{
		self.set (&qfields::ad_minion_maxtrigger, qk::ad_MIN_MAXTRIGGER);
	}
	if (!QI (self->ad_minion_baseattack))
	{
		self.set (&qfields::ad_minion_baseattack, 1.0f);
	}
	if (!QI (self->ad_minion_throwspeed))
	{
		self.set (&qfields::ad_minion_throwspeed, qk::ad_MIN_THROWSPD);
	}
	if (!QI (self->ad_minion_throwextra))
	{
		self.set (&qfields::ad_minion_throwextra, qk::ad_MIN_THROWRND);
	}
	if (!QI (self->ad_minion_throwside))
	{
		self.set (&qfields::ad_minion_throwside, qk::ad_MIN_THROWSIDE);
	}
}

// ad/ad_ai_minions.qc:56
void ad_update_minioncount (Ent ad_msource, float ad_countupd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_minioncount);
	if (!QI (E (ad_msource)->ad_minion_active))
	{
		return;
	}
	ad_msource.set (&qfields::ad_minion_count, E (ad_msource)->ad_minion_count + ad_countupd);
	if (E (ad_msource)->ad_minion_count < 0.0f)
	{
		ad_msource.set (&qfields::ad_minion_count, 0.0f);
	}
	if (E (ad_msource)->ad_minion_count > E (ad_msource)->ad_minion_maxcount)
	{
		ad_msource.set (&qfields::ad_minion_count, E (ad_msource)->ad_minion_maxcount);
	}
	if (ad_countupd > 0.0f)
	{
		ad_msource.set (&qfields::ad_minion_trigger, E (ad_msource)->ad_minion_trigger + ad_countupd);
		if (E (ad_msource)->ad_minion_trigger >= E (ad_msource)->ad_minion_maxtrigger)
		{
			ad_msource.set (&qfields::ad_minion_trigger, 0.0f);
			if (QI (QCPP_SNE (E (ad_msource)->ad_miniontarget, qstr::empty)))
			{
				qc::ad_trigger_strs (E (ad_msource)->ad_miniontarget, ad_msource);
			}
		}
	}
}

// ad/ad_ai_minions.qc:81
float ad_query_minionactive (Ent ad_msource)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_minionactive);
	if (!QI (E (ad_msource)->ad_minion_active))
	{
		return qk::ad_NEGATIVE;
	}
	if (E (ad_msource)->ad_minion_count < E (ad_msource)->ad_minion_maxcount)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_minions.qc:93
void ad_delete_minionspace (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_delete_minionspace);
	if (self->ad_minion_test)
	{
		qc::ad_entity_remove (self->ad_minion_test, 0.100000001f);
	}
}

// ad/ad_ai_minions.qc:94
void ad_touch_minionspace (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_touch_minionspace);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::aflag, 1.0f);
	}
}

// ad/ad_ai_minions.qc:100
void ad_setup_minionspace (Ent self, glm::vec3 ad_org, glm::vec3 ad_minspace, glm::vec3 ad_maxspace)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_minionspace);
	if (!self->ad_minion_test)
	{
		self.set (&qfields::ad_minion_test, bi::spawn ());
	}
	self->ad_minion_test.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_minion_test.set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setmodel (self->ad_minion_test, Str (G->ad_MODEL_EMPTY));
	int t0 = self->ad_minion_test.ofs ();
	self->ad_minion_test.set (&qfields::frame, 0.0f);
	Ent (t0).set (&qfields::skin, 0.0f);
	self->ad_minion_test.set (&qfields::flags, 0.0f);
	bi::setorigin (self->ad_minion_test, ad_org);
	bi::setsize (self->ad_minion_test, ad_minspace, ad_maxspace);
	self->ad_minion_test.set (&qfields::touch, game::Fn (fnum::ad_touch_minionspace));
	self->ad_minion_test.set (&qfields::aflag, 0.0f);
}

// ad/ad_ai_minions.qc:119
float ad_test_minionspace (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_minionspace);
	if (!self->ad_minion_test)
	{
		return 0.0f;
	}
	if (bi::pointcontents (E (self->ad_minion_test)->origin) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	if (bi::pointcontents (E (self->ad_minion_test)->origin + glm::vec3 (-16.0f, -16.0f, -24.0f)) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	if (bi::pointcontents (E (self->ad_minion_test)->origin + glm::vec3 (16.0f, 16.0f, 40.0f)) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	self->ad_minion_test.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (E (self->ad_minion_test)->aflag == 1.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_ai_minions.qc:138
float ad_find_minionspace (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_find_minionspace);
	if (bi::pointcontents (ad_org) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	if (bi::pointcontents (ad_org + glm::vec3 (-16.0f, -16.0f, -24.0f)) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	if (bi::pointcontents (ad_org + glm::vec3 (16.0f, 16.0f, 40.0f)) != qk::CONTENT_EMPTY)
	{
		return 0.0f;
	}
	float ad_foundclient = 1.0f;
	RadiusList inRange (ad_org, qk::ad_MONAI_RANGESUMMON);
	int ad_minstuff = inRange.next ();
	while (frame.turn () && ad_minstuff)
	{
		if ((float)((int)E (ad_minstuff)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			ad_foundclient = 0.0f;
			ad_minstuff = G->world.ofs ();
		}
		ad_minstuff = inRange.next ();
	}
	return ad_foundclient;
}

// ad/ad_ai_minions.qc:173
void ad_Explode_Egg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Explode_Egg);
	bi::setmodel (self, qstr::empty);
	if (self->ad_classgroup == qk::ad_CT_MONWRAITH)
	{
		self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_WSHELL));
	}
	else if (self->ad_classgroup == qk::ad_CT_MONSHAL)
	{
		self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_SSHELL));
	}
	self.set (&qfields::ad_gib1frame, 9.0f);
	self.set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	qc::ad_ThrowGib (self, 11.0f, qbi::rint (2.0f + (qbi::random () * 4.0f)));
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_ai_minions.qc:192
void ad_Hatch_Egg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Hatch_Egg);
	const Ent self = game::self ();
	if (self->state == qk::ad_STATE_DISABLED)
	{
		return;
	}
	if (self->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (!QI (self->ad_gibbed))
	{
		self.set (&qfields::ad_gibbed, 1.0f);
		self.set (&qfields::ad_attack_finished, G->time + 6.0f);
	}
	if (self->ad_attack_finished < G->time)
	{
		self.set (&qfields::state, qk::ad_STATE_DISABLED);
		self.set (&qfields::think, game::Fn (fnum::ad_Explode_Egg));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setsize (G->self, qk::ad_VEC_HULLT_MIN, qk::ad_VEC_HULLT_MAX);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::oldorigin, self->origin);
	QSETF (G->self, fld::origin_z, 473321, self->origin.z + 8.0f);
	bi::droptofloor ();
	if (!qc::ad_walkmove (self, 0.0f, 0.0f) || (bi::pointcontents (self->origin) == qk::CONTENT_SOLID))
	{
		self.set (&qfields::origin, self->oldorigin);
		self.set (&qfields::think, game::Fn (fnum::ad_Hatch_Egg));
		self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		// turn off again
		self.set (&qfields::solid, qk::SOLID_NOT);
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_DISABLED);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 128.0f), self->origin - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->world);
	self.set (&qfields::oldorigin, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 32.0f));
	if (E (self->owner)->ad_classtype == qk::ad_CT_MONWRAITH)
	{
		if ((float)((int)E (self->owner)->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS) != 0.0f)
		{
			qc::ad_minion_scorpion (self->oldorigin, self->enemy);
		}
		else
		{
			qc::ad_minion_spider (self->oldorigin, self->enemy);
		}
	}
	else if (E (self->owner)->ad_classtype == qk::ad_CT_MONSHAL)
	{
		qc::ad_minion_voreling (self->oldorigin, self->enemy);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Explode_Egg));
	self.set (&qfields::nextthink, G->time + 0.400000006f);
}

// ad/ad_ai_minions.qc:259
void ad_Create_Egg (Ent self, glm::vec3 ad_eggofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Create_Egg);
	if (self->health < 1.0f)
	{
		return;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_eggofs);
	float ad_egg_speed = self->ad_minion_throwspeed + (qbi::random () * self->ad_minion_throwextra);
	v0 = G->v_forward * ad_egg_speed;
	float t91 = qc::ad_crandom ();
	glm::vec3 ad_dir = v0 + (G->v_right * (t91 * self->ad_minion_throwside));
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_MEGG);
	qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
