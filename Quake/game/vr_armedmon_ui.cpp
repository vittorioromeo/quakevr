// vr_armedmon_ui.cpp -- the game code of QuakeC's vr_armedmon_ui.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr_armedkinds.h"
#include "../vr/vr_agonesaw.hpp"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedmon_ui.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_agpose_shared.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AM_UiCount = 20765;
constexpr int VR_AM_UiKindName = 20766;
constexpr int VR_AM_UiKindSpawn = 20767;
constexpr int VR_AM_UiKindModel = 20768;
constexpr int VR_AM_UiKindFrame = 20769;
constexpr int VR_AM_UiPairs = 20770;
constexpr int VR_AM_UiWeapon = 20771;
constexpr int VR_AM_UiWeaponName = 20772;
constexpr int VR_AM_UiProp = 20773;
constexpr int VR_AM_UiGhost = 20774;
constexpr int VR_AM_UiGhostModel = 20775;
constexpr int VR_AM_UiGhostOrigin = 20776;
constexpr int VR_AM_UiGhostAngles = 20777;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm shadow_axe {68115}; // "Shadow Axe"
constexpr game::StrImm vr_am_ghost {72405}; // "vr_am_ghost"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedmon_ui.qc:15
float VR_AM_UiCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiCount);
	// (every row, whichever are offered: the engine's catalogue says which, vr_toolgun.cpp kindOffered)
	return armed::rows;
}

// vr_armedmon_ui.qc:22
Str VR_AM_UiKindName (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiKindName);
	// string(float k) VR_AM_UiKindName = { VR_AM_Row(k); return vr_am_name; };
	qc::VR_AM_Row (k);
	if (G->vr_am_kind != k)
	{
		return game::Str::engine (k == 4.0f ? "Death Guard (needs AD)" : "Crossbow Knight (needs AD)"); // (the knight stands in)
	}
	return G->vr_am_name;
}

// vr_armedmon_ui.qc:23
Str VR_AM_UiKindSpawn (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiKindSpawn);
	// string(float k) VR_AM_UiKindSpawn = { VR_AM_Row(k); return vr_am_spawnname; };
	qc::VR_AM_Row (k);
	return G->vr_am_spawnname;
}

// vr_armedmon_ui.qc:24
Str VR_AM_UiKindModel (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiKindModel);
	// string(float k) VR_AM_UiKindModel = { VR_AM_Row(k); return vr_am_model; };
	qc::VR_AM_Row (k);
	return G->vr_am_model;
}

// vr_armedmon_ui.qc:25
float VR_AM_UiKindFrame (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiKindFrame);
	// float(float k) VR_AM_UiKindFrame = { VR_AM_Row(k); return vr_am_f_stand; };
	qc::VR_AM_Row (k);
	return G->vr_am_f_stand;
}

// vr_armedmon_ui.qc:33
float VR_AM_UiPairs (float w1, float w2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiPairs);
	float m1 = qbi::floor (w1 / 4.0f) == VR_AG_CLASS_MELEE;
	float m2 = qbi::floor (w2 / 4.0f) == VR_AG_CLASS_MELEE;
	// (a gun and a blade: vr_ag_gunaxe, VR_AM_ArmAll)
	return ((float)((int)w1 & (int)2.0f)) && ((float)((int)w2 & (int)2.0f)) && (m1 == m2 || ((!m1) && m2));
}

// vr_armedmon_ui.qc:40
float VR_AM_UiWeapon (float k, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiWeapon);
	float t1 = code == WID_FIST;
	float t0 = (code <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_AG_Decode (code);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	float c = qc::VR_AG_Class (G->vr_ag_dec_wid);
	qc::VR_AM_Row (k);
	t0 = c == VR_AG_CLASS_FISTS;
	if (!QI (t0))
	{
		float t90 = qbi::floor (bi::pow (2.0f, c));
		t1 = !(float)((int)G->vr_am_classes & (int)t90);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	t0 = code != VR_AG_CODE_LANCE && qc::VR_AG_Pairable (G->vr_ag_dec_wid, G->vr_ag_dec_flags) != 0.0f; // (its pole: two hands)
	return (1.0f + (QI (t0) ? 2.0f : 0.0f)) + (4.0f * c);
}

// vr_armedmon_ui.qc:56
Str VR_AM_UiWeaponName (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiWeaponName);
	qc::VR_AG_Decode (code);
	if (code == qk::VR_AG_CODE_SHADOWAXE)
	{
		return qstr::shadow_axe;
	}
	if (code == qk::VR_AG_CODE_WIDOWMAKER)
	{
		return qstr::widowmaker;
	}
	if (code == qk::VR_AG_CODE_PLASMAGUN)
	{
		return qstr::plasma_gun;
	}
	if (G->vr_ag_dec_up < 0.0f)
	{
		return qc::DW_VariantName (-G->vr_ag_dec_up);
	}
	return qc::VR_AG_NameOf (G->vr_ag_dec_wid, G->vr_ag_dec_flags, G->world);
}

// vr_armedmon_ui.qc:76
Ent VR_AM_UiProp (Ent g_, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiProp);
	qc::VR_AG_Decode (code);
	int p = bi::spawn ().ofs ();
	Ent (p).set (&qfields::classname, qstr::vr_am_ghost);
	Ent (p).set (&qfields::owner, g_);
	Ent (p).set (&qfields::weapon, G->vr_ag_dec_wid);
	Ent (p).set (&qfields::weaponflags, G->vr_ag_dec_flags);
	// (AD's guns' and melee weapons' models made: any map)
	qc::VR_ADGun_Placed (E (p)->weapon);
	qc::VR_ADMelee_Placed (E (p)->weapon, E (p)->weaponflags);
	int m = qc::WeaponIdToModel (E (p)->weapon, E (p)->weaponflags).id ();
	if (G->vr_ag_dec_up < 0.0f)
	{
		m = qc::DW_VRModelOf (E (p)->weapon).id (); // (Dwell's weapons)
	}
	else if (G->vr_ag_dec_up && G->vr_ad_data)
	{
		// (an upgrade's: AD_WeaponModel's, with no record made for it)
		m = qc::AD_VRModelName (E (p)->weapon).id ();
		qc::AD_EnsureVRModel (Str (m));
	}
	bi::precache_model (Str (m));
	bi::setmodel (Ent (p), Str (m));
	return Ent (p);
}

// vr_armedmon_ui.qc:100
float VR_AM_UiGhost (float k, float code, float code2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiGhost);
	G->vr_am_ui_model1 = qstr::empty;
	G->vr_am_ui_model2 = qstr::empty;
	float w1 = code > 0.0f ? qc::VR_AM_UiWeapon (k, code) : 0.0f;
	if (!QI (w1))
	{
		return 0.0f;
	}
	float w2 = code2 > 0.0f ? qc::VR_AM_UiWeapon (k, code2) : 0.0f;
	qc::VR_AM_Row (k);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, qstr::vr_am_ghost);
	Ent (g_).set (&qfields::vr_ag_kind, k);
	bi::precache_model (G->vr_am_model);
	bi::setmodel (Ent (g_), G->vr_am_model);
	Ent (g_).set (&qfields::frame, G->vr_am_f_stand);
	bi::setorigin (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f));
	int p = qc::VR_AM_UiProp (Ent (g_), code).ofs ();
	Ent (g_).set (&qfields::vr_ag_prop, Ent (p));
	Ent (g_).set (&qfields::vr_ag_wid, E (p)->weapon);
	Ent (g_).set (&qfields::vr_ag_wflags, E (p)->weaponflags);
	int pl = G->world.ofs ();
	// (the ogre's saw in one hand: any other weapon it holds in its left, as VR_AG_PairsFor)
	const bool sawPair = qc::VR_AM_OneSaw (k) && Ent (g_)->vr_ag_wid == armed::chainsaw;
	if (w2 != 0.0f && (sawPair ? !qvr::onesaw::sawCode (static_cast<int> (code2)) : qc::VR_AM_UiPairs (w1, w2) != 0.0f))
	{
		pl = qc::VR_AM_UiProp (Ent (g_), code2).ofs ();
		Ent (pl).set (&qfields::vr_ag_left, 1.0f);
		Ent (g_).set (&qfields::vr_ag_prop2, Ent (pl));
		Ent (g_).set (&qfields::vr_ag_wid2, E (pl)->weapon);
		Ent (g_).set (&qfields::vr_ag_wflags2, E (pl)->weaponflags);
		Ent (g_).set (&qfields::vr_ag_dual, 1.0f);
		if (sawPair && qc::VR_AG_Class (E (pl)->weapon) != armed::classMelee)
		{
			Ent (g_).set (&qfields::vr_ag_gunaxe, 1.0f); // (as VR_AG_ArmLeft)
		}
	}
	// (its stance settled, as it stands a moment after it is made: VR_AGP_Melee eases it to 0.7)
	Ent (g_).set (&qfields::vr_ag_readyw, 0.699999988f);
	float keep = G->frametime;
	G->frametime = 0.0f;
	G->vr_agp_quiet = 1.0f;
	qc::VR_AGP_Pose (Ent (g_), Ent (p));
	G->vr_agp_quiet = 0.0f;
	G->frametime = keep;
	G->vr_am_ui_model1 = E (p)->model;
	G->vr_am_ui_org1 = E (p)->origin;
	G->vr_am_ui_ang1 = E (p)->angles;
	bi::remove (Ent (p));
	if (pl)
	{
		G->vr_am_ui_model2 = E (pl)->model;
		G->vr_am_ui_org2 = E (pl)->origin;
		G->vr_am_ui_ang2 = E (pl)->angles;
		bi::remove (Ent (pl));
	}
	bi::remove (Ent (g_));
	if (pl)
	{
		return 2.0f;
	}
	return 1.0f;
}

// vr_armedmon_ui.qc:153
Str VR_AM_UiGhostModel (float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiGhostModel);
	int ternary;
	// string(float hand) VR_AM_UiGhostModel = { return hand ? vr_am_ui_model2 : vr_am_ui_model1; };
	if (hand != 0.0f)
	{
		ternary = G->vr_am_ui_model2.id ();
		return Str (ternary);
	}
	ternary = G->vr_am_ui_model1.id ();
	return Str (ternary);
}

// vr_armedmon_ui.qc:154
glm::vec3 VR_AM_UiGhostOrigin (float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiGhostOrigin);
	glm::vec3 ternary;
	// vector(float hand) VR_AM_UiGhostOrigin = { return hand ? vr_am_ui_org2 : vr_am_ui_org1; };
	if (hand != 0.0f)
	{
		ternary = G->vr_am_ui_org2;
		return ternary;
	}
	ternary = G->vr_am_ui_org1;
	return ternary;
}

// vr_armedmon_ui.qc:155
glm::vec3 VR_AM_UiGhostAngles (float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiGhostAngles);
	glm::vec3 ternary;
	// vector(float hand) VR_AM_UiGhostAngles = { return hand ? vr_am_ui_ang2 : vr_am_ui_ang1; };
	if (hand != 0.0f)
	{
		ternary = G->vr_am_ui_ang2;
		return ternary;
	}
	ternary = G->vr_am_ui_ang1;
	return ternary;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
