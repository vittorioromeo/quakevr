// ad_func_plats.cpp -- the game code of QuakeC's ad/ad_func_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_plats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int mdl = 496;
constexpr int oldorigin = 13;
constexpr int origin_z = 12;
constexpr int mins_z = 35;
constexpr int maxs_z = 38;
constexpr int pos2_z = 535;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_plat_hit_bottom = 11092;
constexpr int ad_func_plat_go_down = 11093;
constexpr int ad_func_plat_hit_top = 11094;
constexpr int ad_func_plat_go_up = 11095;
constexpr int ad_func_plat_trigger_touch = 11096;
constexpr int ad_func_plat_trigger_spawn = 11097;
constexpr int ad_func_plat_use = 11098;
constexpr int ad_func_plat_on = 11099;
constexpr int ad_func_plat_off = 11100;
constexpr int ad_func_plat_disable = 11101;
constexpr int ad_func_plat_blocked = 11102;
constexpr int ad_func_plat = 11103;
constexpr int ad_plat_hit_bottom = 11104;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm starting_disabled_with_no_targetname_nl {68422}; // "...... Starting DISABLED with no targetname!\n"
constexpr game::StrImm starting_off_with_no_targetname_nl {68423}; // "...... Starting OFF with no targetname!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_plats.qc:45
void ad_func_plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_hit_bottom);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
}

// ad/ad_func_plats.qc:53
void ad_func_plat_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_go_down);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_plat_hit_bottom));
}

// ad/ad_func_plats.qc:62
void ad_func_plat_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_hit_top);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_TOP);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
	self.set (&qfields::think, game::Fn (fnum::ad_func_plat_go_down));
	self.set (&qfields::nextthink, self->ltime + 3.0f);
}

// ad/ad_func_plats.qc:72
void ad_func_plat_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_go_up);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_UP);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::ad_func_plat_hit_top));
}

// ad/ad_func_plats.qc:81
void ad_func_plat_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_trigger_touch);
	if ((float)((int)E (E (G->self)->owner)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (E (G->self)->owner)->state == qk::ad_STATE_DISABLED)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->self = E (G->self)->owner;
	if (E (G->self)->state == qk::STATE_BOTTOM)
	{
		qc::ad_func_plat_go_up (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_TOP)
	{
		// delay going down
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 1.0f);
	}
}

// ad/ad_func_plats.qc:96
void ad_func_plat_trigger_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_trigger_spawn);
	int ad_trigger = bi::spawn ().ofs ();
	Ent (ad_trigger).set (&qfields::owner, self);
	Ent (ad_trigger).set (&qfields::touch, game::Fn (fnum::ad_func_plat_trigger_touch));
	Ent (ad_trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	glm::vec3 ad_tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	glm::vec3 ad_tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_PLAT_MIN_TRIGGER) != 0.0f)
	{
		ad_tmin.z = ad_tmin.z - (self->height + 8.0f);
	}
	else
	{
		ad_tmin.z = ad_tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		ad_tmax.z = ad_tmin.z + 8.0f;
	}
	if (self->size.x <= 50.0f)
	{
		ad_tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		ad_tmax.x = ad_tmin.x + 1.0f;
	}
	if (self->size.y <= 50.0f)
	{
		ad_tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		ad_tmax.y = ad_tmin.y + 1.0f;
	}
	bi::setsize (Ent (ad_trigger), ad_tmin, ad_tmax);
}

// ad/ad_func_plats.qc:133
void ad_func_plat_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_STATE_DISABLED)
	{
		qc::ad_func_plat_go_down (game::self ());
	}
}

// ad/ad_func_plats.qc:145
void ad_func_plat_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->mdl);
	if (self->state != qk::ad_STATE_DISABLED)
	{
		bi::setorigin (self, self->pos2);
		self.set (&qfields::state, qk::STATE_BOTTOM);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_PLAT_STARTDIS) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_PLAT_STARTDIS));
		if (self->state == qk::ad_STATE_DISABLED)
		{
			qc::ad_func_plat_go_down (self);
		}
	}
}

// ad/ad_func_plats.qc:174
void ad_func_plat_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), self->volume, qk::ATTN_NORM);
	if (self->state != qk::ad_STATE_DISABLED)
	{
		bi::setorigin (self, self->pos2);
		self.set (&qfields::state, qk::STATE_BOTTOM);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	}
}

// ad/ad_func_plats.qc:196
void ad_func_plat_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_disable);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
}

// ad/ad_func_plats.qc:203
void ad_func_plat_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_blocked);
	qc::VR_AD_ShaftBlocked (G->other);
	qc::ad_T_Damage (G->other, G->self, G->self, 1.0f, qk::ad_DAMARMOR);
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::ad_func_plat_go_down (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::ad_func_plat_go_up (game::self ());
	}
}

// ad/ad_func_plats.qc:213
void ad_func_plat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 2.0f);
	}
	if (E (G->self)->sounds == 1.0f)
	{
		game::self ().set (&qfields::noise, qstr::plats_plat1_wav);
		game::self ().set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	else if (E (G->self)->sounds == 2.0f)
	{
		game::self ().set (&qfields::noise, qstr::plats_medplat1_wav);
		game::self ().set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	else
	{
		if (QCPP_SEQ (E (G->self)->noise, qstr::empty) || E (G->self)->sounds == 4.0f)
		{
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		}
		if (QCPP_SEQ (E (G->self)->noise1, qstr::empty) || E (G->self)->sounds == 4.0f)
		{
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
	}
	bi::precache_sound (E (G->self)->noise);
	bi::precache_sound (E (G->self)->noise1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCPLAT);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	float t1 = QF (QCPP_ADDRESS (G->self, fld::mdl, 524261));
	QCPP_STOREP (QI (t1), E (G->self)->model);
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (E (G->self)->t_length))
	{
		game::self ().set (&qfields::t_length, 80.0f);
	}
	if (!QI (E (G->self)->t_width))
	{
		game::self ().set (&qfields::t_width, 10.0f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 150.0f);
	}
	// Default state (lower)
	game::self ().set (&qfields::state, qk::STATE_BOTTOM);
	game::self ().set (&qfields::solid, qk::SOLID_BSP);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (G->self, E (G->self)->origin);
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	if (QCPP_SNE (E (G->self)->targetname, qstr::empty) && (E (G->self)->ad_estate > 0.0f))
	{
		if (E (G->self)->ad_estate == qk::ad_ESTATE_OFF)
		{
			game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ENT_STARTOFF));
		}
		if (E (G->self)->ad_estate == qk::ad_ESTATE_DISABLE)
		{
			game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_PLAT_STARTDIS));
		}
	}
	else
	{
		game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PLAT_STARTDIS) && QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 524332, QV (OFS_RETURN));
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) && QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 524352, QV (OFS_RETURN));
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
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PLAT_START_OPEN) != 0.0f)
	{
		QSETF (G->self, fld::origin_z, 524375, E (G->self)->origin.z + E (G->self)->height);
		QSETF (G->self, fld::mins_z, 524380, E (G->self)->mins.z + E (G->self)->height);
		QSETF (G->self, fld::maxs_z, 524385, E (G->self)->maxs.z + E (G->self)->height);
	}
	glm::vec3 v0 = E (G->self)->origin;
	game::self ().set (&qfields::pos2, v0);
	game::self ().set (&qfields::pos1, v0);
	if (E (G->self)->height != 0.0f)
	{
		QSETF (G->self, fld::pos2_z, 524399, E (G->self)->origin.z - qbi::fabs (E (G->self)->height));
	}
	else
	{
		QSETF (G->self, fld::pos2_z, 524406, (E (G->self)->origin.z - E (G->self)->size.z) + 8.0f);
	}
	qc::ad_func_plat_trigger_spawn (game::self ());
	game::self ().set (&qfields::blocked, game::Fn (fnum::ad_func_plat_blocked));
	if (QCPP_SNE (E (G->self)->targetname, qstr::empty) &&
	    !(float)((int)E (G->self)->spawnflags & (int)qk::ad_PLAT_START_LOWER))
	{
		game::self ().set (&qfields::state, qk::ad_STATE_DISABLED);
		// Start in lower position
	}
	else
	{
		bi::setorigin (G->self, E (G->self)->pos2);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_plat_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_plat_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_plat_use));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_plat_disable));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PLAT_STARTDIS) != 0.0f)
	{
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

// ad/ad_func_plats.qc:335
void ad_plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_plat_hit_bottom);
	qc::ad_func_plat_hit_bottom (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
