// vr_armedmon_ui.cpp -- the game code of QuakeC's vr_armedmon_ui.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "../vr/cvars/vr_cvars_misc_a.hpp"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedmon_ui.h"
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
	float ternary, ternary_77500, t0;
	if (qvr::vr_agogre.value != 0.0f)
	{
		return armed::rows; // (the ogre: the last row; every one before it listed too)
	}
	// if(cvar_hget(cvarh_vr_agdknight) && cvar_hget(cvarh_vr_agknight) && cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget (G->cvarh_vr_agdknight);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight);
	}
	if ((t0 && F (OFS_RETURN)) && qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		// return VR_AM_ROWS; // (AD's armed death guard and crossbow knight too)
		return armed::rows;
	}
	// return cvar_hget(cvarh_vr_agdknight) ? VR_AM_COUNT : cvar_hget(cvarh_vr_agknight) ? VR_AM_DKNIGHT : VR_AM_GUN_KINDS;
	t0 = qbi::cvar_hget (G->cvarh_vr_agdknight) != 0.0f;
	if (QI (t0))
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		return ternary;
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_agknight) != 0.0f;
	if (QI (t0))
	{
		ternary_77500 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary_77500 = G->VR_ATT_DAGGER_;
	}
	ternary = ternary_77500;
	return ternary;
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
	float m1, m2, t0, t1;
	// float m1 = floor(w1 / 4) == VR_AG_CLASS_MELEE;
	m1 = qbi::floor (w1 / 4.0f) == 1.0f;
	// float m2 = floor(w2 / 4) == VR_AG_CLASS_MELEE;
	m2 = qbi::floor (w2 / 4.0f) == 1.0f;
	// return (w1 & 2) && (w2 & 2) && ((m1 == m2) || (!m1 && m2)); // (a gun and a blade: vr_ag_gunaxe, VR_AM_ArmAll)
	t0 = (float)((int)w1 & (int)2.0f);
	t1 = (float)((int)w2 & (int)2.0f);
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = m1 == m2 || ((!m1) && m2);
	}
	return t0 && t1;
}

// vr_armedmon_ui.qc:40
float VR_AM_UiWeapon (float k, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiWeapon);
	float c, ternary, t0, t1;
	// if(code <= 0 || code == WID_FIST || !VR_AG_Decode(code))
	t1 = code == 0.0f;
	t0 = (code <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_AG_Decode (code);
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// float c = VR_AG_Class(vr_ag_dec_wid);
	c = qc::VR_AG_Class (G->vr_ag_dec_wid);
	// VR_AM_Row(k);
	qc::VR_AM_Row (k);
	// if(c == VR_AG_CLASS_FISTS || !(vr_am_classes & (1 << c)))
	t0 = c == 0.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qbi::floor (bi::pow (2.0f, c));
		t1 = !(float)((int)G->vr_am_classes & (int)F (OFS_RETURN));
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// return 1 + (VR_AG_Pairable(vr_ag_dec_wid, vr_ag_dec_flags) ? 2 : 0) + 4 * c;
	t0 = code != VR_AG_CODE_LANCE && qc::VR_AG_Pairable (G->vr_ag_dec_wid, G->vr_ag_dec_flags) != 0.0f; // (its pole: two hands)
	if (QI (t0))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	return (1.0f + ternary) + (4.0f * c);
}

// vr_armedmon_ui.qc:56
Str VR_AM_UiWeaponName (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiWeaponName);
	// VR_AG_Decode(code);
	qc::VR_AG_Decode (code);
	// if(code == VR_AG_CODE_SHADOWAXE) { return "Shadow Axe"; }
	if (code == G->VR_AG_CODE_SHADOWAXE_)
	{
		return qstr::shadow_axe;
	}
	// if(code == VR_AG_CODE_WIDOWMAKER) { return "Widowmaker"; }
	if (code == G->VR_AG_CODE_WIDOWMAKER_)
	{
		return qstr::widowmaker;
	}
	// if(code == VR_AG_CODE_PLASMAGUN) { return "Plasma Gun"; }
	if (code == G->VR_AG_CODE_PLASMAGUN_)
	{
		return qstr::plasma_gun;
	}
	if (G->vr_ag_dec_up < 0.0f)
	{
		return qc::DW_VariantName (-G->vr_ag_dec_up);
	}
	// return VR_AG_NameOf(vr_ag_dec_wid, vr_ag_dec_flags, world);
	return qc::VR_AG_NameOf (G->vr_ag_dec_wid, G->vr_ag_dec_flags, G->world);
}

// vr_armedmon_ui.qc:76
Ent VR_AM_UiProp (Ent g_, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiProp);
	int p, m;
	// VR_AG_Decode(code);
	qc::VR_AG_Decode (code);
	// entity p = spawn();
	p = bi::spawn ().ofs ();
	// p.classname = "vr_am_ghost";
	Ent (p).set (&qfields::classname, qstr::vr_am_ghost);
	// p.owner = g;
	Ent (p).set (&qfields::owner, g_);
	// p.weapon = vr_ag_dec_wid;
	Ent (p).set (&qfields::weapon, G->vr_ag_dec_wid);
	// p.weaponflags = vr_ag_dec_flags;
	Ent (p).set (&qfields::weaponflags, G->vr_ag_dec_flags);
	// VR_ADGun_Placed(p.weapon); // (AD's guns' and melee weapons' models made: any map)
	qc::VR_ADGun_Placed (E (p)->weapon);
	// VR_ADMelee_Placed(p.weapon, p.weaponflags);
	qc::VR_ADMelee_Placed (E (p)->weapon, E (p)->weaponflags);
	// string m = WeaponIdToModel(p.weapon, p.weaponflags);
	m = qc::WeaponIdToModel (E (p)->weapon, E (p)->weaponflags).id ();
	// if(vr_ag_dec_up && vr_ad_data)
	if (G->vr_ag_dec_up < 0.0f)
	{
		m = qc::DW_VRModelOf (E (p)->weapon).id (); // (Dwell's weapons)
	}
	else if (G->vr_ag_dec_up && G->vr_ad_data)
	{
		// m = AD_VRModelName(p.weapon); // (an upgrade's: AD_WeaponModel's, with no record made for it)
		m = qc::AD_VRModelName (E (p)->weapon).id ();
		// AD_EnsureVRModel(m);
		qc::AD_EnsureVRModel (Str (m));
	}
	// precache_model(m);
	bi::precache_model (Str (m));
	// setmodel(p, m);
	bi::setmodel (Ent (p), Str (m));
	// return p;
	return Ent (p);
}

// vr_armedmon_ui.qc:100
float VR_AM_UiGhost (float k, float code, float code2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_UiGhost);
	float w1, ternary, w2, ternary_77505, keep, ternary_77510, t0;
	int g_, p, pl;
	// vr_am_ui_model1 = "";
	G->vr_am_ui_model1 = qstr::empty;
	// vr_am_ui_model2 = "";
	G->vr_am_ui_model2 = qstr::empty;
	// float w1 = code > 0 ? VR_AM_UiWeapon(k, code) : 0;
	if (code > 0.0f)
	{
		t0 = qc::VR_AM_UiWeapon (k, code);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	w1 = ternary;
	// if(!w1)
	if (!QI (w1))
	{
		// return 0;
		return 0.0f;
	}
	// float w2 = code2 > 0 ? VR_AM_UiWeapon(k, code2) : 0;
	if (code2 > 0.0f)
	{
		t0 = qc::VR_AM_UiWeapon (k, code2);
		ternary_77505 = t0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	w2 = ternary_77505;
	// VR_AM_Row(k);
	qc::VR_AM_Row (k);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "vr_am_ghost";
	Ent (g_).set (&qfields::classname, qstr::vr_am_ghost);
	// g.vr_ag_kind = k;
	Ent (g_).set (&qfields::vr_ag_kind, k);
	// precache_model(vr_am_model);
	bi::precache_model (G->vr_am_model);
	// setmodel(g, vr_am_model);
	bi::setmodel (Ent (g_), G->vr_am_model);
	// g.frame = vr_am_f_stand;
	Ent (g_).set (&qfields::frame, G->vr_am_f_stand);
	// setorigin(g, '0 0 0');
	bi::setorigin (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f));
	// entity p = VR_AM_UiProp(g, code);
	p = qc::VR_AM_UiProp (Ent (g_), code).ofs ();
	// g.vr_ag_prop = p;
	Ent (g_).set (&qfields::vr_ag_prop, Ent (p));
	// g.vr_ag_wid = p.weapon;
	Ent (g_).set (&qfields::vr_ag_wid, E (p)->weapon);
	// g.vr_ag_wflags = p.weaponflags;
	Ent (g_).set (&qfields::vr_ag_wflags, E (p)->weaponflags);
	// entity pl = world;
	pl = G->world.ofs ();
	// if(VR_AM_UiPairs(w1, w2))
	t0 = qc::VR_AM_UiPairs (w1, w2) != 0.0f;
	if (QI (t0))
	{
		// pl = VR_AM_UiProp(g, code2);
		pl = qc::VR_AM_UiProp (Ent (g_), code2).ofs ();
		// pl.vr_ag_left = 1;
		Ent (pl).set (&qfields::vr_ag_left, 1.0f);
		// g.vr_ag_prop2 = pl;
		Ent (g_).set (&qfields::vr_ag_prop2, Ent (pl));
		// g.vr_ag_wid2 = pl.weapon;
		Ent (g_).set (&qfields::vr_ag_wid2, E (pl)->weapon);
		// g.vr_ag_wflags2 = pl.weaponflags;
		Ent (g_).set (&qfields::vr_ag_wflags2, E (pl)->weaponflags);
		// g.vr_ag_dual = 1;
		Ent (g_).set (&qfields::vr_ag_dual, 1.0f);
	}
	// g.vr_ag_readyw = 0.7; // (its stance settled, as it stands a moment after it is made: VR_AGP_Melee eases it to 0.7)
	Ent (g_).set (&qfields::vr_ag_readyw, 0.699999988f);
	// float keep = frametime;
	keep = G->frametime;
	// frametime = 0;
	G->frametime = 0.0f;
	// vr_agp_quiet = 1;
	G->vr_agp_quiet = 1.0f;
	// VR_AGP_Pose(g, p);
	qc::VR_AGP_Pose (Ent (g_), Ent (p));
	// vr_agp_quiet = 0;
	G->vr_agp_quiet = 0.0f;
	// frametime = keep;
	G->frametime = keep;
	// vr_am_ui_model1 = p.model;
	G->vr_am_ui_model1 = E (p)->model;
	// vr_am_ui_org1 = p.origin;
	G->vr_am_ui_org1 = E (p)->origin;
	// vr_am_ui_ang1 = p.angles;
	G->vr_am_ui_ang1 = E (p)->angles;
	// remove(p);
	bi::remove (Ent (p));
	// if(pl)
	if (pl)
	{
		// vr_am_ui_model2 = pl.model;
		G->vr_am_ui_model2 = E (pl)->model;
		// vr_am_ui_org2 = pl.origin;
		G->vr_am_ui_org2 = E (pl)->origin;
		// vr_am_ui_ang2 = pl.angles;
		G->vr_am_ui_ang2 = E (pl)->angles;
		// remove(pl);
		bi::remove (Ent (pl));
	}
	// remove(g);
	bi::remove (Ent (g_));
	// return pl ? 2 : 1;
	if (pl)
	{
		ternary_77510 = 2.0f;
		return ternary_77510;
	}
	ternary_77510 = 1.0f;
	return ternary_77510;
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
namespace qct
{
void VR_AM_UiCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_UiCount ();
}
void VR_AM_UiKindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiKindName (F (OFS_PARM0)).id ();
}
void VR_AM_UiKindSpawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiKindSpawn (F (OFS_PARM0)).id ();
}
void VR_AM_UiKindModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiKindModel (F (OFS_PARM0)).id ();
}
void VR_AM_UiKindFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_UiKindFrame (F (OFS_PARM0));
}
void VR_AM_UiPairs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_UiPairs (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AM_UiWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_UiWeapon (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AM_UiWeaponName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiWeaponName (F (OFS_PARM0)).id ();
}
void VR_AM_UiProp ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiProp (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_AM_UiGhost ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_UiGhost (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AM_UiGhostModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AM_UiGhostModel (F (OFS_PARM0)).id ();
}
void VR_AM_UiGhostOrigin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_UiGhostOrigin (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AM_UiGhostAngles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_UiGhostAngles (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
