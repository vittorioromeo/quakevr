// ad_settings.cpp -- the game code of QuakeC's ad/ad_settings.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_settings.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_settings.qc:409
void ad_update_worldspawn (float ad_regbitflag, float ad_worldvalue)
{
	QCPP_FN (ad_update_worldspawn);
	if (ad_worldvalue > 0.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		return;
	}
	if (ad_worldvalue < 0.0f)
	{
		if ((float)((int)G->ad_configflag & (int)ad_regbitflag) != 0.0f)
		{
			G->ad_configflag = G->ad_configflag - ad_regbitflag;
		}
	}
}

// ad/ad_settings.qc:423
void ad_sycn_worldspawn (Ent self)
{
	QCPP_FN (ad_sycn_worldspawn);
	if (bi::cvar (QS ("saved1")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SPRPARTON, 1.0f);
	}
	if (bi::cvar (QS ("saved2")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_FOOTSTEP, 1.0f);
	}
	if (bi::cvar (QS ("saved3")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SHOTGCASE, 1.0f);
	}
	if (bi::cvar (QS ("saved4")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SHOTGPROJ, 1.0f);
	}
	if (bi::cvar (QS ("scratch4")) > 0.0f)
	{
		qc::VR_AD_SetSkill (qk::ad_SKILL_EVIL);
	}
	qc::ad_update_worldspawn (qk::ad_SVR_ITEMOFFSET, self->ad_no_item_offset);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDAXE, self->ad_upgrade_axe);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDGHOOK, self->ad_upgrade_ghook);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDSSG, self->ad_upgrade_ssg);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDLG, self->ad_upgrade_lg);
	qc::ad_update_worldspawn (qk::ad_SVR_ZAWARE, self->ad_no_zaware);
	qc::ad_update_worldspawn (qk::ad_SVR_LIQDAM, self->ad_no_liquiddmg);
}

// ad/ad_settings.qc:446
void ad_sync_serverflags ()
{
	QCPP_FN (ad_sync_serverflags);
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 MAP LOAD reset/sync\n"));
		float t0 = (float)((int)G->serverflags & (int)qk::ad_SVR_RUNEFLAG) +
		           (float)((int)G->ad_temp1flag & (int)qk::ad_SVR_WORLDFLAG);
		float ad_checkflag = t0 + (float)((int)G->ad_configflag & (int)qk::ad_SVR_HIGHFLAG);
		G->ad_configflag = ad_checkflag;
		G->serverflags = ad_checkflag;
	}
}

// ad/ad_settings.qc:461
void ad_update_configflag (float ad_regbitflag, float ad_regbitvalue)
{
	QCPP_FN (ad_update_configflag);
	if (ad_regbitvalue == 1.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
		{
			G->serverflags = (float)((int)G->serverflags | (int)ad_regbitflag);
		}
	}
	else
	{
		G->ad_configflag = G->ad_configflag - (float)((int)G->ad_configflag & (int)ad_regbitflag);
		if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
		{
			G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)ad_regbitflag);
		}
	}
	if ((float)((int)ad_regbitflag & (int)qk::ad_SVR_HIGHFLAG) != 0.0f)
	{
		game::dprint (QS ("\333\324\305\315\320\261\335 Changing ("), ad_regbitflag, QS (")\n"));
		G->ad_temp1flag = bi::cvar (QS ("temp1"));
		if (ad_regbitvalue > 0.0f)
		{
			G->ad_temp1flag = (float)((int)G->ad_temp1flag | (int)ad_regbitflag);
		}
		else
		{
			G->ad_temp1flag = G->ad_temp1flag - (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
		}
		bi::cvar_set (QS ("temp1"), Str (QI (bi::ftos (G->ad_temp1flag).bits ())));
	}
}

// ad/ad_settings.qc:491
float ad_query_configflag (float ad_regbitflag)
{
	QCPP_FN (ad_query_configflag);
	return (float)((int)G->ad_configflag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:554
void ad_sync_configflag ()
{
	QCPP_FN (ad_sync_configflag);
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 LIVE data detected\n"));
		float ad_checkflag = (float)((int)G->serverflags & (int)qk::ad_SVR_LOWFLAG) +
		                     (float)((int)G->ad_configflag & (int)qk::ad_SVR_HIGHFLAG);
		G->serverflags = (float)((int)ad_checkflag | (int)qk::ad_SVR_LIVE);
		G->ad_configflag = G->serverflags;
		return;
	}
	bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 new game detected\n"));
	G->serverflags = (float)((int)G->ad_configflag | (int)qk::ad_SVR_LIVE);
}

// ad/ad_settings.qc:1106
float ad_query_weathersystem ()
{
	QCPP_FN (ad_query_weathersystem);
	if (!QI (G->ad_ext_active))
	{
		return 0.0f;
	}
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		return 0.0f;
	}
	return G->ad_weathersys;
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
