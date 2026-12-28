// vr_gunprep.cpp -- the game code of QuakeC's vr_gunprep.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_gunprep.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_gp_seen = 36237;
constexpr int vr_gp_order = 36269;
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
constexpr int VR_GunPrep_Wid = 19733;
constexpr int VR_GunPrep_ClassWid = 19734;
constexpr int VR_GunPrep_MonsterWid = 19735;
constexpr int VR_GunPrep_Collect = 19736;
constexpr int VR_GunPrep_Model = 19737;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm backpack {60523}; // "backpack"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm weapon {70888}; // "weapon_"
constexpr game::StrImm weapon_axe {54086}; // "weapon_axe"
constexpr game::StrImm weapon_chainsaw {54128}; // "weapon_chainsaw"
constexpr game::StrImm weapon_crowbar {70886}; // "weapon_crowbar"
constexpr game::StrImm weapon_dagger {56871}; // "weapon_dagger"
constexpr game::StrImm weapon_enfrifle {54133}; // "weapon_enfrifle"
constexpr game::StrImm weapon_flaregun {54144}; // "weapon_flaregun"
constexpr game::StrImm weapon_grapple {54084}; // "weapon_grapple"
constexpr game::StrImm weapon_grenadelauncher {54107}; // "weapon_grenadelauncher"
constexpr game::StrImm weapon_gruntgun {54130}; // "weapon_gruntgun"
constexpr game::StrImm weapon_hknight_sword {58236}; // "weapon_hknight_sword"
constexpr game::StrImm weapon_knight_sword {54125}; // "weapon_knight_sword"
constexpr game::StrImm weapon_laser_gun {54122}; // "weapon_laser_gun"
constexpr game::StrImm weapon_lightning {54118}; // "weapon_lightning"
constexpr game::StrImm weapon_mjolnir {54089}; // "weapon_mjolnir"
constexpr game::StrImm weapon_nailgun {54099}; // "weapon_nailgun"
constexpr game::StrImm weapon_nailpistol {54141}; // "weapon_nailpistol"
constexpr game::StrImm weapon_proximity_gun {54111}; // "weapon_proximity_gun"
constexpr game::StrImm weapon_revolver {54146}; // "weapon_revolver"
constexpr game::StrImm weapon_rocketlauncher {54113}; // "weapon_rocketlauncher"
constexpr game::StrImm weapon_shotgun {54093}; // "weapon_shotgun"
constexpr game::StrImm weapon_spear {70887}; // "weapon_spear"
constexpr game::StrImm weapon_superaxe {54136}; // "weapon_superaxe"
constexpr game::StrImm weapon_supernailgun {54103}; // "weapon_supernailgun"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm weapon_toolgun {54139}; // "weapon_toolgun"
constexpr game::StrImm weapon_upgrade_axe {70370}; // "weapon_upgrade_axe"
constexpr game::StrImm weapon_upgrade_lg {68123}; // "weapon_upgrade_lg"
constexpr game::StrImm weapon_upgrade_ssg {68122}; // "weapon_upgrade_ssg"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{


// vr_gunprep.qc:21
void VR_GunPrep_Wid (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Wid);
	bool t0;
	// if(wid < 1 || wid > WID_LAST || vr_gp_seen[wid])
	t0 = (wid < 1.0f) || (wid > 31.0f);
	if (!t0)
	{
		F (OFS_RETURN) = game::at (G->vr_gp_seen, wid);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return;
		return;
	}
	// vr_gp_seen[wid] = TRUE;
	game::ref (G->vr_gp_seen, wid) = 1.0f;
	// vr_gp_order[vr_gp_n] = wid;
	game::ref (G->vr_gp_order, G->vr_gp_n) = wid;
	// vr_gp_n = vr_gp_n + 1;
	G->vr_gp_n = G->vr_gp_n + 1.0f;
	// };
}

// vr_gunprep.qc:32
float VR_GunPrep_ClassWid (Str c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_ClassWid);
	bool t0;
	// if(c == "weapon_grapple")         { return WID_GRAPPLE; }
	if (QCPP_SEQ (c, qstr::weapon_grapple))
	{
		return 1.0f;
	}
	// if(c == "weapon_axe")             { return WID_AXE; }
	if (QCPP_SEQ (c, qstr::weapon_axe))
	{
		return 2.0f;
	}
	// if(c == "weapon_upgrade_axe")     { return WID_AXE; }
	if (QCPP_SEQ (c, qstr::weapon_upgrade_axe))
	{
		return 2.0f;
	}
	// if(c == "weapon_mjolnir")         { return WID_MJOLNIR; }
	if (QCPP_SEQ (c, qstr::weapon_mjolnir))
	{
		return 3.0f;
	}
	// if(c == "weapon_superaxe")        { return WID_SUPERAXE; }
	if (QCPP_SEQ (c, qstr::weapon_superaxe))
	{
		return 18.0f;
	}
	// if(c == "weapon_toolgun")         { return WID_TOOLGUN; }
	if (QCPP_SEQ (c, qstr::weapon_toolgun))
	{
		return 19.0f;
	}
	// if(c == "weapon_nailpistol")      { return WID_NAILPISTOL; }
	if (QCPP_SEQ (c, qstr::weapon_nailpistol))
	{
		return 29.0f;
	}
	// if(c == "weapon_flaregun")        { return WID_FLAREGUN; }
	if (QCPP_SEQ (c, qstr::weapon_flaregun))
	{
		return 30.0f;
	}
	// if(c == "weapon_revolver")        { return WID_REVOLVER; }
	if (QCPP_SEQ (c, qstr::weapon_revolver))
	{
		return 31.0f;
	}
	// if(c == "weapon_shotgun")         { return WID_SHOTGUN; }
	if (QCPP_SEQ (c, qstr::weapon_shotgun))
	{
		return 4.0f;
	}
	// if(c == "weapon_supershotgun")    { return WID_SUPER_SHOTGUN; }
	if (QCPP_SEQ (c, qstr::weapon_supershotgun))
	{
		return 5.0f;
	}
	// if(c == "weapon_upgrade_ssg")     { return WID_SUPER_SHOTGUN; }
	if (QCPP_SEQ (c, qstr::weapon_upgrade_ssg))
	{
		return 5.0f;
	}
	// if(c == "weapon_nailgun")         { return WID_NAILGUN; }
	if (QCPP_SEQ (c, qstr::weapon_nailgun))
	{
		return 6.0f;
	}
	// if(c == "weapon_supernailgun")    { return WID_SUPER_NAILGUN; }
	if (QCPP_SEQ (c, qstr::weapon_supernailgun))
	{
		return 7.0f;
	}
	// if(c == "weapon_grenadelauncher") { return WID_GRENADE_LAUNCHER; }
	if (QCPP_SEQ (c, qstr::weapon_grenadelauncher))
	{
		return 8.0f;
	}
	// if(c == "weapon_proximity_gun")   { return WID_PROXIMITY_GUN; }
	if (QCPP_SEQ (c, qstr::weapon_proximity_gun))
	{
		return 9.0f;
	}
	// if(c == "weapon_rocketlauncher")  { return WID_ROCKET_LAUNCHER; }
	if (QCPP_SEQ (c, qstr::weapon_rocketlauncher))
	{
		return 10.0f;
	}
	// if(c == "weapon_lightning")       { return WID_LIGHTNING; }
	if (QCPP_SEQ (c, qstr::weapon_lightning))
	{
		return 11.0f;
	}
	// if(c == "weapon_upgrade_lg")      { return WID_LIGHTNING; }
	if (QCPP_SEQ (c, qstr::weapon_upgrade_lg))
	{
		return 11.0f;
	}
	// if(c == "weapon_laser_gun")       { return WID_LASER_CANNON; }
	if (QCPP_SEQ (c, qstr::weapon_laser_gun))
	{
		return 12.0f;
	}
	// if(c == "weapon_crowbar")         { return WID_CROWBAR; }
	if (QCPP_SEQ (c, qstr::weapon_crowbar))
	{
		return 17.0f;
	}
	// if(c == "weapon_knight_sword" || c == "weapon_hknight_sword" || c == "weapon_dagger" || c == "weapon_spear") { return WID_SWORD; }
	t0 = QCPP_SEQ (c, qstr::weapon_knight_sword) || QCPP_SEQ (c, qstr::weapon_hknight_sword);
	t0 = t0 || QCPP_SEQ (c, qstr::weapon_dagger);
	if (t0 || QCPP_SEQ (c, qstr::weapon_spear))
	{
		return 13.0f;
	}
	// if(c == "weapon_chainsaw")        { return WID_CHAINSAW; }
	if (QCPP_SEQ (c, qstr::weapon_chainsaw))
	{
		return 14.0f;
	}
	// if(c == "weapon_gruntgun")        { return WID_GRUNTGUN; }
	if (QCPP_SEQ (c, qstr::weapon_gruntgun))
	{
		return 15.0f;
	}
	// if(c == "weapon_enfrifle")        { return WID_ENFRIFLE; }
	if (QCPP_SEQ (c, qstr::weapon_enfrifle))
	{
		return 16.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_gunprep.qc:63
float VR_GunPrep_MonsterWid (Str c, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_MonsterWid);
	// if(c == "monster_army")                                 { return WID_GRUNTGUN; }
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		return 15.0f;
	}
	// if(c == "monster_enforcer")                             { return WID_ENFRIFLE; }
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		return 16.0f;
	}
	// if(c == "monster_knight" || c == "monster_hell_knight") { return WID_SWORD; }
	if (QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		return 13.0f;
	}
	// if(c == "monster_ogre" || c == "monster_ogre_marksman") { return WID_CHAINSAW; }
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		return 14.0f;
	}
	// if(t) // AD support: an AD monster's gun by its classtype (vr_ad_enemyguns.qc)
	if (t != 0.0f)
	{
		// return max(0, VR_ADGun_ForClass(t));
		return qbi::max_ (0.0f, qc::VR_ADGun_ForClass (t));
	}
	// return 0;
	return 0.0f;
}

// vr_gunprep.qc:76
float VR_GunPrep_Collect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Collect);
	float i, t0;
	int e, c;
	// for(i = 0; i < 32; i = i + 1)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 32.0f))
			break;
		// vr_gp_seen[i] = FALSE;
		game::ref (G->vr_gp_seen, i) = 0.0f;
		// }
		i = i + 1.0f;
	}
	// vr_gp_n = 0;
	G->vr_gp_n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// string c = e.classname;
		c = E (e)->classname.id ();
		// if(c == "")
		if (QCPP_SEQ (c, qstr::empty))
		{
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
			// continue;
			continue;
		}
		// if(substring(c, 0, 7) == "weapon_")
		t0 = QCPP_SEQ (bi::substring (Str (c), 0.0f, 7.0f).id (), qstr::weapon);
		if (QI (t0))
		{
			// VR_GunPrep_Wid(VR_GunPrep_ClassWid(c));
			qc::VR_GunPrep_Wid (qc::VR_GunPrep_ClassWid (Str (c)));
			// else if(c == "func_weapon_grabbable" || c == "thrown_weapon")
		}
		else if (QCPP_SEQ (c, qstr::func_weapon_grabbable) || QCPP_SEQ (c, qstr::thrown_weapon))
		{
			// VR_GunPrep_Wid(e.weapon);
			qc::VR_GunPrep_Wid (E (e)->weapon);
			// else if(substring(c, 0, 8) == "monster_")
		}
		else
		{
			t0 = QCPP_SEQ (bi::substring (Str (c), 0.0f, 8.0f).id (), qstr::monster);
			if (QI (t0))
			{
				// VR_GunPrep_Wid(VR_GunPrep_MonsterWid(c, e.ad_classtype));
				qc::VR_GunPrep_Wid (qc::VR_GunPrep_MonsterWid (Str (c), E (e)->ad_classtype));
				// else if(c == "backpack")
			}
			else if (QCPP_SEQ (c, qstr::backpack))
			{
				// if(e.items & IT_SHOTGUN)          { VR_GunPrep_Wid(WID_SHOTGUN); }
				if ((float)((int)E (e)->items & (int)qk::IT_SHOTGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (4.0f);
				}
				// if(e.items & IT_SUPER_SHOTGUN)    { VR_GunPrep_Wid(WID_SUPER_SHOTGUN); }
				if ((float)((int)E (e)->items & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (5.0f);
				}
				// if(e.items & IT_NAILGUN)          { VR_GunPrep_Wid(WID_NAILGUN); }
				if ((float)((int)E (e)->items & (int)qk::IT_NAILGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (6.0f);
				}
				// if(e.items & IT_SUPER_NAILGUN)    { VR_GunPrep_Wid(WID_SUPER_NAILGUN); }
				if ((float)((int)E (e)->items & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (7.0f);
				}
				// if(e.items & IT_GRENADE_LAUNCHER) { VR_GunPrep_Wid(WID_GRENADE_LAUNCHER); }
				if ((float)((int)E (e)->items & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
				{
					qc::VR_GunPrep_Wid (8.0f);
				}
				// if(e.items & IT_ROCKET_LAUNCHER)  { VR_GunPrep_Wid(WID_ROCKET_LAUNCHER); }
				if ((float)((int)E (e)->items & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
				{
					qc::VR_GunPrep_Wid (10.0f);
				}
				// if(e.items & IT_LIGHTNING)        { VR_GunPrep_Wid(WID_LIGHTNING); }
				if ((float)((int)E (e)->items & (int)qk::IT_LIGHTNING) != 0.0f)
				{
					qc::VR_GunPrep_Wid (11.0f);
				}
				// else if(c == "player")
			}
			else if (QCPP_SEQ (c, qstr::player))
			{
				// VR_GunPrep_Wid(e.weapon);
				qc::VR_GunPrep_Wid (E (e)->weapon);
				// VR_GunPrep_Wid(e.weapon2);
				qc::VR_GunPrep_Wid (E (e)->weapon2);
				// VR_GunPrep_Wid(e.holsterweapon0);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon0);
				// VR_GunPrep_Wid(e.holsterweapon1);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon1);
				// VR_GunPrep_Wid(e.holsterweapon2);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon2);
				// VR_GunPrep_Wid(e.holsterweapon3);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon3);
				// VR_GunPrep_Wid(e.holsterweapon4);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon4);
				// VR_GunPrep_Wid(e.holsterweapon5);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon5);
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return vr_gp_n;
	return G->vr_gp_n;
}

// vr_gunprep.qc:132
Str VR_GunPrep_Model (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Model);
	float h, ternary, t1;
	// float h = floor(k / 2);
	h = qbi::floor (k / 2.0f);
	// if(h >= vr_gp_n)
	if (h >= G->vr_gp_n)
	{
		// return "";
		return qstr::empty;
	}
	// return WeaponIdToModel(vr_gp_order[h], (k - h * 2) ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0);
	t1 = game::at (G->vr_gp_order, h);
	if ((k - (h * 2.0f)) != 0.0f)
	{
		ternary = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
	}
	else
	{
		ternary = 0.0f;
	}
	return qc::WeaponIdToModel (t1, ternary);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_GunPrep_Wid ()
{
	float* const qg = qcvm->globals;
	qc::VR_GunPrep_Wid (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_GunPrep_ClassWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GunPrep_ClassWid (Str (I (OFS_PARM0)));
}
void VR_GunPrep_MonsterWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GunPrep_MonsterWid (Str (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_GunPrep_Collect ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GunPrep_Collect ();
}
void VR_GunPrep_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_GunPrep_Model (F (OFS_PARM0)).id ();
}
} // namespace qct
