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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm after_eons_of_time_is_alive {67840}; // " - After eons of time .... is alive! -"
constexpr game::StrImm and_are_just_divine {67837}; // " -- ..... and .... are just divine! --"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm could_you_be_incarnate {67832}; // "  -- Could you be .... incarnate? --"
constexpr game::StrImm cut_them_down_with_intent {67836}; // " -- Cut them down with .... intent! --"
constexpr game::StrImm deeds_create_great_needs {67839}; // " -- .... deeds create great needs! --"
constexpr game::StrImm detecting_quickload_functions_nl {67826}; // "........ Detecting Quickload functions\n"
constexpr game::StrImm embrace_the_within_you {67835}; // "  -- Embrace the .... within you! --"
constexpr game::StrImm evilmode_disabled_nl {67828}; // "........ EvilMode Disabled!\n"
constexpr game::StrImm evilmode_enabled_nl {67827}; // "........ EvilMode Enabled!\n"
constexpr game::StrImm hands_find_righteous_purpose {67841}; // "- .... hands find righteous purpose! -"
constexpr game::StrImm have_you_become_an_believer {67838}; // "-- Have you become an .... Believer? --"
constexpr game::StrImm hear_speak_do {67833}; // " -- Hear ...., speak ...., do ....! --"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nl {67831}; // "........................................\n"
constexpr game::StrImm nl_nl {55727}; // "\n\n"
constexpr game::StrImm re_sync_skill_to_scratch4_cvar {67825}; // "........ Re-sync skill to scratch4 cvar\n"
constexpr game::StrImm scratch4 {51106}; // "scratch4"
constexpr game::StrImm shadow_axe_removed_nl {67829}; // "Shadow Axe removed!\n"
constexpr game::StrImm what_is_your_bidding_acolyte {67834}; // " - What is your bidding .... Acolyte? -"
constexpr game::StrImm you_feel_your_power_fading_nl {67830}; // "You feel your power fading!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_evilmode.qc:9
void ad_Client_SetEvilFlag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_SetEvilFlag);
	bi::cvar_set (qstr::scratch4, qstr::n1);
}

// ad/ad_client_evilmode.qc:10
void ad_Client_ClearEvilFlag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_ClearEvilFlag);
	bi::cvar_set (qstr::scratch4, qstr::n0);
}

// ad/ad_client_evilmode.qc:11
void ad_Client_SetEvilSkill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_SetEvilSkill);
	qc::VR_AD_SetSkill (qk::ad_SKILL_EVIL);
	G->ad_skill = qk::ad_SKILL_EVIL;
}

// ad/ad_client_evilmode.qc:18
void ad_Client_SyncEvilmode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_SyncEvilmode);
	if (bi::cvar (qstr::scratch4) > 0.0f)
	{
		bi::dprint (qstr::re_sync_skill_to_scratch4_cvar);
		qc::ad_Client_SetEvilSkill ();
		G->ad_oskill = -1.0f;
	}
}

// ad/ad_client_evilmode.qc:33
void ad_Client_SyncPrevEvilmode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_SyncPrevEvilmode);
	if (G->ad_oskill >= qk::ad_SKILL_EVIL)
	{
		bi::dprint (qstr::detecting_quickload_functions_nl);
		qc::ad_Client_SetEvilFlag ();
		qc::ad_Client_SetEvilSkill ();
		G->ad_oskill = -1.0f;
	}
}

// ad/ad_client_evilmode.qc:49
float ad_Client_QueryEvilmode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_QueryEvilmode);
	if ((bi::cvar (qstr::scratch4) > 0.0f) || (G->ad_skill >= qk::ad_SKILL_EVIL))
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_client_evilmode.qc:56
float ad_Client_QueryEvilskill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_QueryEvilskill);
	if (G->ad_skill >= qk::ad_SKILL_EVIL)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_client_evilmode.qc:65
void ad_Client_CheckMaxHP (Ent ad_targ, float ad_hpminimum)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_CheckMaxHP);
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
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_CheckEvilInv);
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
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_SetupEvilmode);
	const Ent self = game::self ();
	bi::dprint (qstr::evilmode_enabled_nl);
	qc::ad_Client_SetEvilFlag ();
	self.set (&qfields::max_health, qk::ad_HEAL_EVILMAX);
	self.set (&qfields::ad_mega_health, qk::ad_HEAL_PLAYMAX);
	qc::ad_Client_CheckMaxHP (G->self, 0.0f);
	qc::ad_Client_CheckEvilInv (G->self);
}

// ad/ad_client_evilmode.qc:113
void ad_Client_ResetEvilmode (float ad_prevskill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_ResetEvilmode);
	const Ent self = game::self ();
	bi::dprint (qstr::evilmode_disabled_nl);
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
			qc::sprint (G->self, qstr::shadow_axe_removed_nl);
			qc::sprint (G->self, qstr::you_feel_your_power_fading_nl);
			qc::stuffcmd (G->self, qstr::bf_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_DispEvilmsg);
	float ad_rndmsg = qbi::floor (qbi::random () * 10.0f);
	qc::sprint (self, qstr::nl);
	if (ad_rndmsg < 1.0f)
	{
		qc::sprint (self, qstr::could_you_be_incarnate);
	}
	else if (ad_rndmsg < 2.0f)
	{
		qc::sprint (self, qstr::hear_speak_do);
	}
	else if (ad_rndmsg < 3.0f)
	{
		qc::sprint (self, qstr::what_is_your_bidding_acolyte);
	}
	else if (ad_rndmsg < 4.0f)
	{
		qc::sprint (self, qstr::embrace_the_within_you);
	}
	else if (ad_rndmsg < 5.0f)
	{
		qc::sprint (self, qstr::cut_them_down_with_intent);
	}
	else if (ad_rndmsg < 6.0f)
	{
		qc::sprint (self, qstr::and_are_just_divine);
	}
	else if (ad_rndmsg < 7.0f)
	{
		qc::sprint (self, qstr::have_you_become_an_believer);
	}
	else if (ad_rndmsg < 8.0f)
	{
		qc::sprint (self, qstr::deeds_create_great_needs);
	}
	else if (ad_rndmsg < 9.0f)
	{
		qc::sprint (self, qstr::after_eons_of_time_is_alive);
	}
	else
	{
		qc::sprint (self, qstr::hands_find_righteous_purpose);
	}
	qc::sprint (self, qstr::nl_nl);
	qc::stuffcmd (self, qstr::bf_nl);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
