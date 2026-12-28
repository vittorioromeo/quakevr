// ad_client_mapvar.cpp -- the game code of QuakeC's ad/ad_client_mapvar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_mapvar.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_mapvar_setuparray = 10333;
constexpr int ad_mapvar_reset = 10334;
constexpr int ad_query_mapvar = 10335;
constexpr int ad_update_mapvar = 10336;
constexpr int ad_mapvar_range = 10337;
constexpr int ad_display_mapvar = 10338;
constexpr int ad_trigger_mapvar_base_use = 10339;
constexpr int ad_trigger_mapvar_base = 10340;
constexpr int ad_trigger_mapvar_query = 10341;
constexpr int ad_trigger_mapvar_update = 10342;
constexpr int ad_trigger_mapvar_toggle = 10343;
constexpr int ad_trigger_mapvar_multiple_fire = 10344;
constexpr int ad_trigger_mapvar_multiple = 10345;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bank {67772}; // "Bank "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_nl {67774}; // "........ Missing targetname!\n"
constexpr game::StrImm nl {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm nl_current_system_values_nl {67771}; // "\n........ Current System Values\n"
constexpr game::StrImm only_works_in_developer_mode_nl {67769}; // "......... Only works in developer mode!\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_dash_space {67773}; // " - "
constexpr game::StrImm system_has_not_been_setup_yet {67770}; // "........ System has not been setup yet!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// ad/ad_client_mapvar.qc:72
void ad_mapvar_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapvar_setuparray);
	float ad_bitindex = 0.0f;
	float ad_bitpow = 1.0f;
	while (frame.turn () && (ad_bitindex < 24.0f))
	{
		game::ref (G->ad_bitflags, ad_bitindex) = ad_bitpow;
		ad_bitpow = ad_bitpow * 2.0f;
		ad_bitindex = ad_bitindex + 1.0f;
	}
}

// ad/ad_client_mapvar.qc:87
void ad_mapvar_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapvar_reset);
	float ad_mapv_bank = 0.0f;
	while (frame.turn () && (ad_mapv_bank < qk::ad_MAPV_BLCK))
	{
		game::ref (G->ad_mapvar, ad_mapv_bank) = 0.0f;
		ad_mapv_bank = ad_mapv_bank + 1.0f;
	}
}

// ad/ad_client_mapvar.qc:100
float ad_query_mapvar (float ad_mapv_indx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_mapvar);
	float ad_mapv_bank = qbi::floor (ad_mapv_indx / qk::ad_MAPV_BITS);
	float ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank * qk::ad_MAPV_BITS);
	if ((ad_mapv_bank < 0.0f) || (ad_mapv_bank >= qk::ad_MAPV_BLCK))
	{
		ad_mapv_bank = 0.0f;
	}
	if ((ad_mapv_cell < 0.0f) || (ad_mapv_cell >= qk::ad_MAPV_BITS))
	{
		ad_mapv_cell = 0.0f;
	}
	float t0 = game::at (G->ad_mapvar, ad_mapv_bank);
	float ad_mapv_bit = (float)((int)t0 & (int)game::at (G->ad_bitflags, ad_mapv_cell));
	if (ad_mapv_bit > 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_client_mapvar.qc:126
void ad_update_mapvar (float ad_mapv_indx, float ad_mapv_val)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_mapvar);
	float ad_mapv_bank = qbi::floor (ad_mapv_indx / qk::ad_MAPV_BITS);
	float ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank * qk::ad_MAPV_BITS);
	if ((ad_mapv_bank < 0.0f) || (ad_mapv_bank >= qk::ad_MAPV_BLCK))
	{
		ad_mapv_bank = 0.0f;
	}
	if ((ad_mapv_cell < 0.0f) || (ad_mapv_cell >= qk::ad_MAPV_BITS))
	{
		ad_mapv_cell = 0.0f;
	}
	float t0 = game::at (G->ad_mapvar, ad_mapv_bank);
	float t1 = game::at (G->ad_mapvar, ad_mapv_bank);
	t1 = (float)((int)t1 & (int)game::at (G->ad_bitflags, ad_mapv_cell));
	game::ref (G->ad_mapvar, ad_mapv_bank) = t0 - t1;
	if (ad_mapv_val == 1.0f)
	{
		t0 = game::at (G->ad_mapvar, ad_mapv_bank);
		t0 = (float)((int)t0 | (int)game::at (G->ad_bitflags, ad_mapv_cell));
		game::ref (G->ad_mapvar, ad_mapv_bank) = t0;
	}
}

// ad/ad_client_mapvar.qc:148
void ad_mapvar_range (glm::vec3 ad_mapv_range)
{
	const FnFrame frame (fnum::ad_mapvar_range);
	glm::vec3 ad_mapv_dest;
	ad_mapv_dest.x = qbi::fabs (qbi::rint (ad_mapv_range.x));
	ad_mapv_dest.y = qbi::fabs (qbi::rint (ad_mapv_range.y));
	ad_mapv_dest.z = qbi::fabs (qbi::rint (ad_mapv_range.z));
	// if (ad_mapv_dest_x >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (ad_mapv_dest.x >= 132.0f)
	{
		// ad_mapv_dest_x = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		ad_mapv_dest.x = 131.0f;
	}
	// if (ad_mapv_dest_y >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (ad_mapv_dest.y >= 132.0f)
	{
		// ad_mapv_dest_y = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		ad_mapv_dest.y = 131.0f;
	}
	if (ad_mapv_dest.z > 1.0f)
	{
		ad_mapv_dest.z = 1.0f;
	}
	if (ad_mapv_dest.x > ad_mapv_dest.y)
	{
		float ad_mapv_swap = ad_mapv_dest.x;
		ad_mapv_dest.x = ad_mapv_dest.y;
		ad_mapv_dest.y = ad_mapv_swap;
	}
	float ad_mapv_loop = ad_mapv_dest.x;
	while (frame.turn () && (ad_mapv_loop <= ad_mapv_dest.y))
	{
		qc::ad_update_mapvar (ad_mapv_loop, ad_mapv_dest.z);
		ad_mapv_loop = ad_mapv_loop + 1.0f;
	}
}

// ad/ad_client_mapvar.qc:183
void ad_display_mapvar (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_mapvar);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (G->ad_developer == 0.0f)
	{
		qc::sprint (self, qstr::only_works_in_developer_mode_nl);
		return;
	}
	if (!QI (G->ad_mapvar_cvar))
	{
		qc::sprint (self, qstr::system_has_not_been_setup_yet);
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	float ad_loopcell = 0.0f;
	float ad_loopbank = 0.0f;
	game::dprint (qstr::nl_current_system_values_nl, qstr::nl);
	while (frame.turn () && (ad_loopbank < qk::ad_MAPV_BLCK))
	{
		game::dprint (qstr::bank, ad_loopbank, qstr::space_dash_space);
		ad_loopcell = 0.0f;
		float ad_loopspace = 4.0f;
		while (frame.turn () && (ad_loopcell < qk::ad_MAPV_BITS))
		{
			float ad_loopval = qc::ad_query_mapvar ((ad_loopbank * qk::ad_MAPV_BITS) + ad_loopcell);
			game::dprint (ad_loopval);
			ad_loopcell = ad_loopcell + 1.0f;
			if (!(ad_loopcell == ad_loopspace))
				continue;
			bi::dprint (qstr::space);
			ad_loopspace = ad_loopspace + 4.0f;
		}
		bi::dprint (qstr::nl_2);
		ad_loopbank = ad_loopbank + 1.0f;
	}
	bi::dprint (qstr::nl);
}

// ad/ad_client_mapvar.qc:225
void ad_trigger_mapvar_base_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_base_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->style == qk::ad_MAPV_UPDATE)
	{
		self.set (&qfields::lefty, self->cnt);
		qc::ad_update_mapvar (self->count, self->cnt);
	}
	else if (self->style == qk::ad_MAPV_TOGGLE)
	{
		self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
		self.set (&qfields::lefty, 1.0f - self->lefty);
		qc::ad_update_mapvar (self->count, self->lefty);
	}
	else
	{
		self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
	}
	if (self->lefty == 0.0f)
	{
		if (QI (QCPP_SNE (self->target, qstr::empty)))
		{
			qc::ad_trigger_strs (self->target, G->ad_activator);
		}
	}
	else if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->ad_activator);
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		if (!self->ad_oldenemy)
		{
			self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, self->noise));
		}
		if (E (self->ad_oldenemy)->ad_bsporigin != 0.0f)
		{
			if (self->lefty == 1.0f)
			{
				self->ad_oldenemy.set (&qfields::frame, 0.0f);
			}
			else
			{
				self->ad_oldenemy.set (&qfields::frame, 1.0f);
			}
		}
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
}

// ad/ad_client_mapvar.qc:275
void ad_trigger_mapvar_base (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_base);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_targetname_nl);
	}
	self.set (&qfields::count, qbi::fabs (qbi::rint (self->count)));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (self->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		self.set (&qfields::count, 131.0f);
	}
	if ((self->cnt < 0.0f) || (self->cnt > 1.0f))
	{
		self.set (&qfields::cnt, 0.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_mapvar_base_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_client_mapvar.qc:296
void ad_trigger_mapvar_query (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_query);
	self.set (&qfields::ad_classtype, qk::ad_CT_MAPVAR);
	self.set (&qfields::style, qk::ad_MAPV_QUERY);
	qc::ad_trigger_mapvar_base (self);
}

// ad/ad_client_mapvar.qc:304
void ad_trigger_mapvar_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_update);
	self.set (&qfields::ad_classtype, qk::ad_CT_MAPVAR);
	self.set (&qfields::style, qk::ad_MAPV_UPDATE);
	qc::ad_trigger_mapvar_base (self);
}

// ad/ad_client_mapvar.qc:312
void ad_trigger_mapvar_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_toggle);
	self.set (&qfields::ad_classtype, qk::ad_CT_MAPVAR);
	self.set (&qfields::style, qk::ad_MAPV_TOGGLE);
	qc::ad_trigger_mapvar_base (self);
}

// ad/ad_client_mapvar.qc:341
void ad_trigger_mapvar_multiple_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_multiple_fire);
	const Ent self = game::self ();
	// Trigger once?
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
	if (self->lefty == 0.0f)
	{
		self.set (&qfields::target, self->ad_idle_sound);
		self.set (&qfields::message, self->ad_idle_soundcom);
	}
	else
	{
		self.set (&qfields::target, self->ad_idle_sound2);
		self.set (&qfields::message, self->ad_idle_soundcom2);
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	G->ad_activator = self->ad_bmodel_act;
	qc::ad_SUB_UseTargets ();
	if (self->wait > 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->ad_attack_finished);
		self.set (&qfields::think, self->ad_estate_on);
		return;
	}
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	QCALLD (self->ad_estate_off);
}

// ad/ad_client_mapvar.qc:378
void ad_trigger_mapvar_multiple ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_multiple);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::lefty, 0.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MAPV_MONSTERS) != 0.0f)
	{
		game::self ().set (&qfields::lefty, (float)((int)E (G->self)->lefty | (int)qk::ad_MAPV_MONSTERS));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::lefty, (float)((int)E (G->self)->lefty | (int)qk::ad_ENT_STARTOFF));
	}
	game::self ().set (&qfields::spawnflags, E (G->self)->lefty);
	game::self ().set (&qfields::count, qbi::fabs (qbi::rint (E (G->self)->count)));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (E (G->self)->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		game::self ().set (&qfields::count, 131.0f);
	}
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MAPVAR);
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 0.200000003f);
	}
	game::self ().set (&qfields::ad_idle_sound, E (G->self)->target);
	game::self ().set (&qfields::ad_idle_sound2, E (G->self)->ad_target2);
	game::self ().set (&qfields::ad_idle_soundcom, E (G->self)->message);
	game::self ().set (&qfields::ad_idle_soundcom2, E (G->self)->ad_message2);
	game::self ().set (&qfields::target, qstr::empty);
	game::self ().set (&qfields::ad_target2, qstr::empty);
	game::self ().set (&qfields::message, qstr::empty);
	game::self ().set (&qfields::ad_message2, qstr::empty);
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_mapvar_multiple_fire));
	qc::ad_trigger_bmodel_setup ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
