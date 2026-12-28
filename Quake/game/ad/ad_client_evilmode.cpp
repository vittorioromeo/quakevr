// ad_client_evilmode.cpp -- the game code of QuakeC's ad/ad_client_evilmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_client_evilmode.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_Client_SetEvilFlag = 10397;
constexpr int ad_Client_ClearEvilFlag = 10398;
constexpr int ad_Client_SetEvilSkill = 10399;
constexpr int ad_Client_SyncEvilmode = 10400;
constexpr int ad_Client_SyncPrevEvilmode = 10401;
constexpr int ad_Client_QueryEvilmode = 10402;
constexpr int ad_Client_QueryEvilskill = 10403;
constexpr int ad_Client_CheckMaxHP = 10404;
constexpr int ad_Client_CheckEvilInv = 10405;
constexpr int ad_Client_SetupEvilmode = 10406;
constexpr int ad_Client_ResetEvilmode = 10407;
constexpr int ad_Client_DispEvilmsg = 10408;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_evilmode.qc:9
void ad_Client_SetEvilFlag ()
{
	QCPP_FN (ad_Client_SetEvilFlag);
	bi::cvar_set (QS ("scratch4"), QS ("1"));
}

// ad/ad_client_evilmode.qc:10
void ad_Client_ClearEvilFlag ()
{
	QCPP_FN (ad_Client_ClearEvilFlag);
	bi::cvar_set (QS ("scratch4"), QS ("0"));
}

// ad/ad_client_evilmode.qc:11
void ad_Client_SetEvilSkill ()
{
	QCPP_FN (ad_Client_SetEvilSkill);
	qc::VR_AD_SetSkill (qk::ad_SKILL_EVIL);
	G->ad_skill = qk::ad_SKILL_EVIL;
}

// ad/ad_client_evilmode.qc:18
void ad_Client_SyncEvilmode ()
{
	QCPP_FN (ad_Client_SyncEvilmode);
	if (bi::cvar (QS ("scratch4")) > 0.0f)
	{
		bi::dprint (QS ("\333\323\313\311\314\314\264\335 Re-sync skill to scratch4 cvar\n"));
		qc::ad_Client_SetEvilSkill ();
		G->ad_oskill = -1.0f;
	}
}

// ad/ad_client_evilmode.qc:33
void ad_Client_SyncPrevEvilmode ()
{
	QCPP_FN (ad_Client_SyncPrevEvilmode);
	if (G->ad_oskill >= qk::ad_SKILL_EVIL)
	{
		bi::dprint (QS ("\333\323\313\311\314\314\264\335 Detecting Quickload functions\n"));
		qc::ad_Client_SetEvilFlag ();
		qc::ad_Client_SetEvilSkill ();
		G->ad_oskill = -1.0f;
	}
}

// ad/ad_client_evilmode.qc:49
float ad_Client_QueryEvilmode ()
{
	QCPP_FN (ad_Client_QueryEvilmode);
	if ((bi::cvar (QS ("scratch4")) > 0.0f) || (G->ad_skill >= qk::ad_SKILL_EVIL))
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_client_evilmode.qc:56
float ad_Client_QueryEvilskill ()
{
	QCPP_FN (ad_Client_QueryEvilskill);
	if (G->ad_skill >= qk::ad_SKILL_EVIL)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_client_evilmode.qc:65
void ad_Client_CheckMaxHP (Ent ad_targ, float ad_hpminimum)
{
	QCPP_FN (ad_Client_CheckMaxHP);
	if (E (ad_targ)->health > E (ad_targ)->max_health)
	{
		ad_targ.set (&qfields::health, E (ad_targ)->max_health);
	}
	if (ad_hpminimum && (E (ad_targ)->health < (E (ad_targ)->max_health / 2.0f)))
	{
		ad_targ.set (&qfields::health, E (ad_targ)->max_health / 2.0f);
	}
}

// ad/ad_client_evilmode.qc:76
void ad_Client_CheckEvilInv (Ent ad_targ)
{
	QCPP_FN (ad_Client_CheckEvilInv);
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		if (!QI ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE)))
		{
			ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_AXE));
			ad_targ.set (&qfields::ad_moditems, (float)((int)E (ad_targ)->ad_moditems | (int)qk::ad_IT_UPGRADE_AXE));
			ad_targ.set (&qfields::ad_moditems,
			             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK));
			ad_targ.set (&qfields::weapon, qk::IT_AXE);
			qc::ad_W_SetCurrentAmmo (ad_targ);
		}
	}
}

// ad/ad_client_evilmode.qc:97
void ad_Client_SetupEvilmode ()
{
	QCPP_FN (ad_Client_SetupEvilmode);
	const Ent self = game::self ();
	bi::dprint (QS ("\333\323\313\311\314\314\264\335 EvilMode Enabled!\n"));
	qc::ad_Client_SetEvilFlag ();
	self.set (&qfields::max_health, qk::ad_HEAL_EVILMAX);
	self.set (&qfields::ad_mega_health, qk::ad_HEAL_PLAYMAX);
	qc::ad_Client_CheckMaxHP (G->self, 0.0f);
	qc::ad_Client_CheckEvilInv (G->self);
}

// ad/ad_client_evilmode.qc:113
void ad_Client_ResetEvilmode (float ad_prevskill)
{
	QCPP_FN (ad_Client_ResetEvilmode);
	const Ent self = game::self ();
	bi::dprint (QS ("\333\323\313\311\314\314\264\335 EvilMode Disabled!\n"));
	qc::ad_Client_ClearEvilFlag ();
	if (E (G->world)->ad_player_health.z <= 0.0f)
	{
		self.set (&qfields::max_health, qk::ad_HEAL_PLAYMAX);
		self.set (&qfields::ad_mega_health, qk::ad_HEAL_MEGAMAX);
		// if ( (world.ad_player_health_z & ad_HP_EASY && ad_skill == ad_SKILL_EASY) ||
	}
	else
	{
		if (((float)((int)E (G->world)->ad_player_health.z & (int)qk::ad_HP_EASY) && (G->ad_skill == qk::ad_SKILL_EASY)) ||
		    ((float)((int)E (G->world)->ad_player_health.z & (int)qk::ad_HP_NORMAL) && (G->ad_skill == qk::ad_SKILL_NORMAL)) ||
		    ((float)((int)E (G->world)->ad_player_health.z & (int)qk::ad_HP_HARD) && (G->ad_skill == qk::ad_SKILL_HARD)) ||
		    ((float)((int)E (G->world)->ad_player_health.z & (int)qk::ad_HP_NIGHTMARE) &&
		     (G->ad_skill >= qk::ad_SKILL_NIGHTMARE)))
		{
			if (E (G->world)->ad_player_health.x <= 0.0f)
			{
				self.set (&qfields::max_health, qk::ad_HEAL_PLAYMAX);
			}
			else
			{
				self.set (&qfields::max_health, E (G->world)->ad_player_health.x);
			}
			if (E (G->world)->ad_player_health.y <= 0.0f)
			{
				self.set (&qfields::ad_mega_health, qk::ad_HEAL_MEGAMAX);
			}
			else
			{
				self.set (&qfields::ad_mega_health, E (G->world)->ad_player_health.y);
			}
		}
	}
	qc::ad_Client_CheckMaxHP (G->self, 0.0f);
	if (ad_prevskill >= qk::ad_SKILL_EVIL)
	{
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			qc::sprint (G->self, QS ("Shadow Axe removed!\n"));
			qc::sprint (G->self, QS ("You feel your power fading!\n"));
			qc::stuffcmd (G->self, QS ("bf\n"));
			self.set (&qfields::ad_moditems,
			          self->ad_moditems - (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE));
			self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_AXE));
			self.set (&qfields::weapon, qk::IT_AXE);
			qc::ad_W_SetCurrentAmmo (G->self);
		}
	}
}

// ad/ad_client_evilmode.qc:157
void ad_Client_DispEvilmsg (Ent self)
{
	QCPP_FN (ad_Client_DispEvilmsg);
	float ad_rndmsg = qbi::floor (qbi::random () * 10.0f);
	qc::sprint (self,
	            QS ("\035\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\036\037\n"));
	if (ad_rndmsg < 1.0f)
	{
		qc::sprint (self, QS ("  -- Could you be \305\326\311\314 incarnate? --"));
	}
	else if (ad_rndmsg < 2.0f)
	{
		qc::sprint (self, QS (" -- Hear \305\326\311\314, speak \305\326\311\314, do \305\326\311\314! --"));
	}
	else if (ad_rndmsg < 3.0f)
	{
		qc::sprint (self, QS (" - What is your bidding \305\326\311\314 Acolyte? -"));
	}
	else if (ad_rndmsg < 4.0f)
	{
		qc::sprint (self, QS ("  -- Embrace the \305\326\311\314 within you! --"));
	}
	else if (ad_rndmsg < 5.0f)
	{
		qc::sprint (self, QS (" -- Cut them down with \305\326\311\314 intent! --"));
	}
	else if (ad_rndmsg < 6.0f)
	{
		qc::sprint (self, QS (" -- \303\350\341\357\363 and \305\326\311\314 are just divine! --"));
	}
	else if (ad_rndmsg < 7.0f)
	{
		qc::sprint (self, QS ("-- Have you become an \305\326\311\314 Believer? --"));
	}
	else if (ad_rndmsg < 8.0f)
	{
		qc::sprint (self, QS (" -- \305\326\311\314 deeds create great needs! --"));
	}
	else if (ad_rndmsg < 9.0f)
	{
		qc::sprint (self, QS (" - After eons of time \305\326\311\314 is alive! -"));
	}
	else
	{
		qc::sprint (self, QS ("- \305\326\311\314 hands find righteous purpose! -"));
	}
	qc::sprint (self, QS ("\n\n"));
	qc::stuffcmd (self, QS ("bf\n"));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
