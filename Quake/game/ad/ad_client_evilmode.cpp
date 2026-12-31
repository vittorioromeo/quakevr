// ad_client_evilmode.cpp -- the game code of QuakeC's ad/ad_client_evilmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_client_evilmode.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace bi = game::bi;
} // namespace

namespace qc
{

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

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
