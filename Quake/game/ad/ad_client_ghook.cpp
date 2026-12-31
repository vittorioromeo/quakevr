// ad_client_ghook.cpp -- the game code of QuakeC's ad/ad_client_ghook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_ghook.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_ghook.qc:1095
void ad_func_ghook_touch ()
{
	QCPP_FN (ad_func_ghook_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (E (G->self)->ad_pain_finished < G->time)
	{
		if (QCPP_SNE (E (G->self)->noise1, QS ("")) && (E (G->self)->ad_invincible_finished < G->time) &&
		    E (G->self)->ad_sound_emitter.bits ())
		{
			qc::sound (Ent (QI (E (G->self)->ad_sound_emitter.bits ())),
			           qk::CHAN_VOICE,
			           Str (QI (E (G->self)->noise1.bits ())),
			           E (G->self)->volume,
			           qk::ATTN_NORM);
			game::self ().set (&qfields::ad_invincible_finished, G->time + E (G->self)->waitmin);
		}
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
		game::self ().set (&qfields::ad_pain_finished, G->time + 0.100000001f);
	}
}

// ad/ad_client_ghook.qc:1111
void ad_func_ghook_think (Ent self)
{
	QCPP_FN (ad_func_ghook_think);
	if (self->ad_estate == qk::ad_ESTATE_BLOCK)
	{
		return;
	}
	self.set (&qfields::alpha, (self->height * 0.800000012f) + (self->alpha * (qbi::random () * 0.400000006f)));
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_client_ghook.qc:1122
void ad_func_ghook_setup (Ent self)
{
	QCPP_FN (ad_func_ghook_setup);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->ad_target2, QS (""))))
	{
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_target2));
	}
	if (!self->ad_movetarget)
	{
		self.set (&qfields::ad_movetarget, self);
	}
	if (E (self->ad_movetarget)->ad_classtype != qk::ad_CT_FUNCHOOK)
	{
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self->ad_movetarget));
		}
		else
		{
			self.set (&qfields::oldorigin, E (self->ad_movetarget)->origin);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_func_ghook_think));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_client_ghook.qc:1149
void ad_func_ghook_on (Ent self)
{
	QCPP_FN (ad_func_ghook_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKDISPLAY) != 0.0f)
	{
		bi::setmodel (self, self->mdl);
		if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
		{
			bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_func_ghook_think));
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			self.set (&qfields::ltime, G->time);
		}
	}
}

// ad/ad_client_ghook.qc:1187
void ad_func_ghook_off (Ent self)
{
	QCPP_FN (ad_func_ghook_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, QS (""));
}

// ad/ad_client_ghook.qc:1197
void ad_func_grapplehook ()
{
	QCPP_FN (ad_func_grapplehook);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCHOOK);
	game::self ().set (&qfields::ad_gh_searchstr, QS (qk::ad_GHC_SEARCHSTR));
	// bmodel origin 0,0,0
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Save model for later
	int t1 = QCPP_ADDRESS (G->self, fld::mdl, 488008);
	QCPP_STOREP (t1, E (G->self)->model);
	// set size and link into world
	bi::setmodel (G->self, E (G->self)->mdl);
	// Save bmodel bounds for later
	game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
	game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	game::self ().set (&qfields::modelindex, 0.0f);
	// hide bmodel surface
	game::self ().set (&qfields::model, QS (""));
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 488029, QV (OFS_RETURN));
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	qc::ad_trigger_bmodel_sounds (game::self ());
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if (QI (QCPP_SNE (E (G->self)->noise, QS (""))))
	{
		bi::precache_sound (E (G->self)->noise);
	}
	if (QI (QCPP_SNE (E (G->self)->noise1, QS (""))))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	if (QI (QCPP_SNE (E (G->self)->noise2, QS (""))))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	if (QCPP_SNE (E (G->self)->noise, QS ("")) || QCPP_SNE (E (G->self)->noise1, QS ("")) ||
	    QCPP_SNE (E (G->self)->noise2, QS ("")))
	{
		game::self ().set (&qfields::ad_sound_emitter, bi::spawn ());
		bi::setorigin (E (G->self)->ad_sound_emitter, E (G->self)->oldorigin);
		Ent (E (G->self)->ad_sound_emitter).set (&qfields::ad_classtype, qk::ad_CT_SOUNDEMITTER);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
	{
		// Default transparent
		if (!QI (E (G->self)->alpha))
		{
			game::self ().set (&qfields::alpha, 0.5f);
		}
		// Used for think function
		game::self ().set (&qfields::height, E (G->self)->alpha);
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_FUNC_GHOOKDISPLAY));
	}
	if (E (G->self)->dmg > 0.0f)
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_ghook_touch));
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_FUNC_GHOOKSOLID));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, QS (""))))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_ghook_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_ghook_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
	}
	else
	{
		qc::ad_entity_state_on ();
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_ghook_setup));
	game::self ().set (&qfields::nextthink, (G->time + 0.200000003f) + (qbi::random () * 0.300000012f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
