// ad_client_evilmode.cpp -- the game code of QuakeC's ad/ad_client_evilmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int items = 58;
constexpr int ad_moditems = 3188;
constexpr int weapon = 50;
constexpr int max_health = 79;
constexpr int ad_mega_health = 3195;
} // namespace fld
namespace qb
{
constexpr int cvar = 38;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_evilmode.qc:9
void ad_Client_SetEvilFlag ()
{
	QCPP_ENTERF(10397, 3);
	// void() ad_Client_SetEvilFlag = { cvar_set("scratch4", "1"); };
	I(OFS_PARM0) = QSTR(51106, "scratch4");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(488132, 2, 49); // cvar_set
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:10
void ad_Client_ClearEvilFlag ()
{
	QCPP_ENTERF(10398, 3);
	// void() ad_Client_ClearEvilFlag = { cvar_set("scratch4", "0"); };
	I(OFS_PARM0) = QSTR(51106, "scratch4");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(488136, 2, 49); // cvar_set
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:11
void ad_Client_SetEvilSkill ()
{
	QCPP_ENTERF(10399, 2);
	// void() ad_Client_SetEvilSkill = { VR_AD_SetSkill(ad_SKILL_EVIL); ad_skill = ad_SKILL_EVIL; };
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL(488139, 1, qct::VR_AD_SetSkill);
	G->ad_skill = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:18
void ad_Client_SyncEvilmode ()
{
	QCPP_ENTERF(10400, 2);
	bool t0;
	// if (cvar("scratch4") > 0) {
	t0 = QBUILTINF(qb::cvar, QSTR(51106, "scratch4")) > 0.0f;
	if (t0)
	{
		// dprint("\b[SKILL4]\b Re-sync skill to scratch4 cvar\n");
		QBUILTIN(qb::dprint, QSTR(67825, "........ Re-sync skill to scratch4 cvar\n"));
		// ad_Client_SetEvilSkill();
		qc::ad_Client_SetEvilSkill();
		// ad_oskill = -1;
		G->ad_oskill = -1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:33
void ad_Client_SyncPrevEvilmode ()
{
	QCPP_ENTERF(10401, 2);
	// if (ad_oskill >= ad_SKILL_EVIL) {
	if (G->ad_oskill >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// dprint("\b[SKILL4]\b Detecting Quickload functions\n");
		QBUILTIN(qb::dprint, QSTR(67826, "........ Detecting Quickload functions\n"));
		// ad_Client_SetEvilFlag();
		qc::ad_Client_SetEvilFlag();
		// ad_Client_SetEvilSkill();
		qc::ad_Client_SetEvilSkill();
		// ad_oskill = -1;
		G->ad_oskill = -1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:49
float ad_Client_QueryEvilmode ()
{
	QCPP_ENTERF(10402, 2);
	bool t0;
	// if (cvar("scratch4") > 0 || ad_skill >= ad_SKILL_EVIL) return ad_TRUE;
	t0 = QBUILTINF(qb::cvar, QSTR(51106, "scratch4")) > 0.0f;
	if (t0 || (G->ad_skill >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_client_evilmode.qc:56
float ad_Client_QueryEvilskill ()
{
	QCPP_ENTERF(10403, 2);
	// if (ad_skill >= ad_SKILL_EVIL) return ad_TRUE;
	if (G->ad_skill >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_client_evilmode.qc:65
void ad_Client_CheckMaxHP (int ad_targ, float ad_hpminimum)
{
	QCPP_ENTERF(10404, 4);
	float t0;
	// if (ad_targ.health > ad_targ.max_health) ad_targ.health = ad_targ.max_health;
	if (E(ad_targ)->health > E(ad_targ)->max_health)
	{
		QSETF(ad_targ, fld::health, 488176, E(ad_targ)->max_health);
	}
	// if (ad_hpminimum && ad_targ.health < (ad_targ.max_health/2))
	t0 = ad_hpminimum != 0.0f;
	if (QI(t0))
	{
		t0 = E(ad_targ)->health < (E(ad_targ)->max_health / 2.0f);
	}
	if (ad_hpminimum && t0)
	{
		// ad_targ.health = ad_targ.max_health/2;
		QSETF(ad_targ, fld::health, 488188, E(ad_targ)->max_health / 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:76
void ad_Client_CheckEvilInv (int ad_targ)
{
	QCPP_ENTERF(10405, 1);
	float t0;
	// if (ad_Client_QueryEvilmode()) {
	t0 = qc::ad_Client_QueryEvilmode() != 0.0f;
	if (QI(t0))
	{
		// if (!(ad_targ.ad_moditems & ad_IT_UPGRADE_AXE)) {
		if (!QI((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
		{
			// ad_targ.items = ad_targ.items | ad_IT_AXE;
			QSETF(ad_targ, fld::items, 488199, (float)((int)E(ad_targ)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// ad_targ.ad_moditems = ad_targ.ad_moditems | ad_IT_UPGRADE_AXE;
			QSETF(ad_targ, fld::ad_moditems, 488203, (float)((int)E(ad_targ)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_UPGRADE_GHOOK);
			t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_);
			QSETF(ad_targ, fld::ad_moditems, 488209, t0);
			// ad_targ.weapon = ad_IT_AXE;
			QSETF(ad_targ, fld::weapon, 488211, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_W_SetCurrentAmmo(ad_targ);
			qc::ad_W_SetCurrentAmmo(ad_targ);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:97
void ad_Client_SetupEvilmode ()
{
	QCPP_ENTERF(10406, 2);
	// dprint("\b[SKILL4]\b EvilMode Enabled!\n");
	QBUILTIN(qb::dprint, QSTR(67827, "........ EvilMode Enabled!\n"));
	// ad_Client_SetEvilFlag();
	qc::ad_Client_SetEvilFlag();
	// self.max_health = ad_HEAL_EVILMAX;
	QSETF(G->self, fld::max_health, 488219, G->MG3_BASE_HEALTH_);
	// self.ad_mega_health = ad_HEAL_PLAYMAX;
	QSETF(G->self, fld::ad_mega_health, 488221, G->VR_SHOVE_MINSPEED_);
	// ad_Client_CheckMaxHP(self, ad_FALSE);
	qc::ad_Client_CheckMaxHP(G->self, G->cVR_OffHand);
	// ad_Client_CheckEvilInv(self);
	qc::ad_Client_CheckEvilInv(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:113
void ad_Client_ResetEvilmode (float ad_prevskill)
{
	QCPP_ENTERF(10407, 2);
	float t0, t1;
	// dprint("\b[SKILL4]\b EvilMode Disabled!\n");
	QBUILTIN(qb::dprint, QSTR(67828, "........ EvilMode Disabled!\n"));
	// ad_Client_ClearEvilFlag();
	qc::ad_Client_ClearEvilFlag();
	// if (world.ad_player_health_z <= 0) {
	if (E(G->world)->ad_player_health.z <= 0.0f)
	{
		// self.max_health = ad_HEAL_PLAYMAX;
		QSETF(G->self, fld::max_health, 488235, G->VR_SHOVE_MINSPEED_);
		// self.ad_mega_health = ad_HEAL_MEGAMAX;
		QSETF(G->self, fld::ad_mega_health, 488237, G->VR_THROW_MISSILE_SPEED_);
		// else {
		// if ( (world.ad_player_health_z & ad_HP_EASY && ad_skill == ad_SKILL_EASY) ||
	}
	else
	{
		t0 = (float)((int)E(G->world)->ad_player_health.z & (int)G->TRUE_);
		t1 = G->ad_skill == G->cVR_OffHand;
		t0 = t0 && t1;
		if (!QI(t0))
		{
			// (world.ad_player_health_z & ad_HP_NORMAL && ad_skill == ad_SKILL_NORMAL) ||
			t1 = (float)((int)E(G->world)->ad_player_health.z & (int)G->VR_ATT_DAGGER_);
			t1 = t1 && (G->ad_skill == G->TRUE_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (world.ad_player_health_z & ad_HP_HARD && ad_skill == ad_SKILL_HARD) ||
			t1 = (float)((int)E(G->world)->ad_player_health.z & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t1 = t1 && (G->ad_skill == G->VR_ATT_DAGGER_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (world.ad_player_health_z & ad_HP_NIGHTMARE && ad_skill >= ad_SKILL_NIGHTMARE) ) {
			t1 = (float)((int)E(G->world)->ad_player_health.z & (int)G->FL_CLIENT_);
			t1 = t1 && (G->ad_skill >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		if (t0 || t1)
		{
			// if (world.ad_player_health_x <= 0) self.max_health = ad_HEAL_PLAYMAX;
			if (E(G->world)->ad_player_health.x <= 0.0f)
			{
				QSETF(G->self, fld::max_health, 488270, G->VR_SHOVE_MINSPEED_);
				// else self.max_health = world.ad_player_health_x;
			}
			else
			{
				QSETF(G->self, fld::max_health, 488274, E(G->world)->ad_player_health.x);
				// if (world.ad_player_health_y <= 0) self.ad_mega_health = ad_HEAL_MEGAMAX;
			}
			if (E(G->world)->ad_player_health.y <= 0.0f)
			{
				QSETF(G->self, fld::ad_mega_health, 488279, G->VR_THROW_MISSILE_SPEED_);
				// else self.ad_mega_health = world.ad_player_health_y;
			}
			else
			{
				QSETF(G->self, fld::ad_mega_health, 488283, E(G->world)->ad_player_health.y);
				// ad_Client_CheckMaxHP(self, ad_FALSE);
			}
		}
	}
	qc::ad_Client_CheckMaxHP(G->self, G->cVR_OffHand);
	// if (ad_prevskill >= ad_SKILL_EVIL) {
	if (ad_prevskill >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// sprint(self, "Shadow Axe removed!\n");
			qc::sprint(G->self, QSTR(67829, "Shadow Axe removed!\n"));
			// sprint(self, "You feel your power fading!\n");
			qc::sprint(G->self, QSTR(67830, "You feel your power fading!\n"));
			// stuffcmd(self, "bf\n");
			qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
			// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_UPGRADE_AXE);
			t0 = E(G->self)->ad_moditems - (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			QSETF(G->self, fld::ad_moditems, 488307, t0);
			// self.items = self.items | ad_IT_AXE;
			QSETF(G->self, fld::items, 488311, (float)((int)E(G->self)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// self.weapon = ad_IT_AXE;
			QSETF(G->self, fld::weapon, 488313, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_W_SetCurrentAmmo(self);
			qc::ad_W_SetCurrentAmmo(G->self);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_evilmode.qc:157
void ad_Client_DispEvilmsg ()
{
	QCPP_ENTERF(10408, 1);
	float ad_rndmsg;
	// ad_rndmsg = floor(random()*10);
	ad_rndmsg = qbi::floor(qbi::random() * 10.0f);
	// sprint(self,"\<\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\>\n");
	qc::sprint(G->self, QSTR(67831, "........................................\n"));
	// if (ad_rndmsg < 1) sprint(self, "  -- Could you be \bEVIL\b incarnate? --");
	if (ad_rndmsg < 1.0f)
	{
		qc::sprint(G->self, QSTR(67832, "  -- Could you be .... incarnate? --"));
		// else if (ad_rndmsg < 2) sprint(self, " -- Hear \bEVIL\b, speak \bEVIL\b, do \bEVIL\b! --");
	}
	else if (ad_rndmsg < 2.0f)
	{
		qc::sprint(G->self, QSTR(67833, " -- Hear ...., speak ...., do ....! --"));
		// else if (ad_rndmsg < 3) sprint(self, " - What is your bidding \bEVIL\b Acolyte? -");
	}
	else if (ad_rndmsg < 3.0f)
	{
		qc::sprint(G->self, QSTR(67834, " - What is your bidding .... Acolyte? -"));
		// else if (ad_rndmsg < 4) sprint(self, "  -- Embrace the \bEVIL\b within you! --");
	}
	else if (ad_rndmsg < 4.0f)
	{
		qc::sprint(G->self, QSTR(67835, "  -- Embrace the .... within you! --"));
		// else if (ad_rndmsg < 5) sprint(self, " -- Cut them down with \bEVIL\b intent! --");
	}
	else if (ad_rndmsg < 5.0f)
	{
		qc::sprint(G->self, QSTR(67836, " -- Cut them down with .... intent! --"));
		// else if (ad_rndmsg < 6) sprint(self, " -- \bChaos\b and \bEVIL\b are just divine! --");
	}
	else if (ad_rndmsg < 6.0f)
	{
		qc::sprint(G->self, QSTR(67837, " -- ..... and .... are just divine! --"));
		// else if (ad_rndmsg < 7) sprint(self, "-- Have you become an \bEVIL\b Believer? --");
	}
	else if (ad_rndmsg < 7.0f)
	{
		qc::sprint(G->self, QSTR(67838, "-- Have you become an .... Believer? --"));
		// else if (ad_rndmsg < 8) sprint(self, " -- \bEVIL\b deeds create great needs! --");
	}
	else if (ad_rndmsg < 8.0f)
	{
		qc::sprint(G->self, QSTR(67839, " -- .... deeds create great needs! --"));
		// else if (ad_rndmsg < 9) sprint(self, " - After eons of time \bEVIL\b is alive! -");
	}
	else if (ad_rndmsg < 9.0f)
	{
		qc::sprint(G->self, QSTR(67840, " - After eons of time .... is alive! -"));
		// else sprint(self, "- \bEVIL\b hands find righteous purpose! -");
	}
	else
	{
		qc::sprint(G->self, QSTR(67841, "- .... hands find righteous purpose! -"));
		// sprint(self,"\n\n");
	}
	qc::sprint(G->self, QSTR(55727, "\n\n"));
	// stuffcmd(self, "bf\n");
	qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_Client_SetEvilFlag ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_SetEvilFlag ();
	QCPP_DONEG();
}
void ad_Client_ClearEvilFlag ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_ClearEvilFlag ();
	QCPP_DONEG();
}
void ad_Client_SetEvilSkill ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_SetEvilSkill ();
	QCPP_DONEG();
}
void ad_Client_SyncEvilmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_SyncEvilmode ();
	QCPP_DONEG();
}
void ad_Client_SyncPrevEvilmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_SyncPrevEvilmode ();
	QCPP_DONEG();
}
void ad_Client_QueryEvilmode ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_Client_QueryEvilmode ();
}
void ad_Client_QueryEvilskill ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_Client_QueryEvilskill ();
}
void ad_Client_CheckMaxHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_CheckMaxHP (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_Client_CheckEvilInv ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_CheckEvilInv (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Client_SetupEvilmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_SetupEvilmode ();
	QCPP_DONEG();
}
void ad_Client_ResetEvilmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_ResetEvilmode (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Client_DispEvilmsg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_DispEvilmsg ();
	QCPP_DONEG();
}
} // namespace qct
