// vr_ad_defs.cpp -- the game code of QuakeC's vr_ad_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/vr.h"
#include "gview/vr_ad_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Pack_AD = 576;
constexpr int AD_Rules = 577;
constexpr int VR_AD_FeatureScope = 578;
constexpr int AD_UpgradeScope = 579;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ad_defs.qc:8
float VR_Pack_AD ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_AD);
	float t0;
	// return cvar_hget(cvarh_vr_ad_status) == 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_status) == 1.0f;
	return t0;
}

// vr_ad_defs.qc:14
float AD_Rules ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Rules);
	// float() AD_Rules = { return VR_Ruleset() == VR_RULES_AD; };
	F (OFS_RETURN) = qc::VR_Ruleset ();
	return F (OFS_RETURN) == qk::VR_RULES_AD;
}

// vr_ad_defs.qc:18
float VR_AD_FeatureScope (float scope)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_FeatureScope);
	float t0;
	bool t1;
	// return cvar_hget(cvarh_vr_ad_mounted) && (scope == 2 || (scope == 1 && AD_Rules()));
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = scope == 2.0f || (scope == 1.0f && qc::AD_Rules ());
	}
	return t0 && t1;
}

// vr_ad_defs.qc:26
float AD_UpgradeScope ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeScope);
	float s, ternary;
	// float s = cvar_hget(cvarh_vr_ad_upgrades);
	s = qbi::cvar_hget (G->cvarh_vr_ad_upgrades);
	// return (s == 1 && cvar_hget(cvarh_vr_ad_everywhere)) ? 2 : s;
	if (s == 1.0f && qbi::cvar_hget (G->cvarh_vr_ad_everywhere))
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = s;
	return ternary;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Pack_AD ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Pack_AD ();
}
void AD_Rules ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Rules ();
}
void VR_AD_FeatureScope ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_FeatureScope (F (OFS_PARM0));
}
void AD_UpgradeScope ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeScope ();
}
} // namespace qct
