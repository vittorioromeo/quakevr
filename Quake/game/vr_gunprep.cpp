// vr_gunprep.cpp -- the game code of QuakeC's vr_gunprep.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_gunprep.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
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
	if ((wid < 1.0f) || (wid > WID_LAST) || game::at (G->vr_gp_seen, wid))
	{
		return;
	}
	game::ref (G->vr_gp_seen, wid) = 1.0f;
	game::ref (G->vr_gp_order, G->vr_gp_n) = wid;
	G->vr_gp_n = G->vr_gp_n + 1.0f;
}

// vr_gunprep.qc:32
float VR_GunPrep_ClassWid (Str c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_ClassWid);
	if (QCPP_SEQ (c, qstr::weapon_grapple))
	{
		return WID_GRAPPLE;
	}
	if (QCPP_SEQ (c, qstr::weapon_axe))
	{
		return WID_AXE;
	}
	if (QCPP_SEQ (c, qstr::weapon_upgrade_axe))
	{
		return WID_AXE;
	}
	if (QCPP_SEQ (c, qstr::weapon_mjolnir))
	{
		return WID_MJOLNIR;
	}
	// if(c == "weapon_superaxe")        { return WID_SUPERAXE; }
	if (QCPP_SEQ (c, qstr::weapon_superaxe))
	{
		return 18.0f;
	}
	if (QCPP_SEQ (c, qstr::weapon_toolgun))
	{
		return WID_TOOLGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_nailpistol))
	{
		return WID_NAILPISTOL;
	}
	if (QCPP_SEQ (c, qstr::weapon_flaregun))
	{
		return WID_FLAREGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_revolver))
	{
		return WID_REVOLVER;
	}
	if (QCPP_SEQ (c, qstr::weapon_shotgun))
	{
		return WID_SHOTGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_supershotgun))
	{
		return WID_SUPER_SHOTGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_upgrade_ssg))
	{
		return WID_SUPER_SHOTGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_nailgun))
	{
		return WID_NAILGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_supernailgun))
	{
		return WID_SUPER_NAILGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_grenadelauncher))
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (QCPP_SEQ (c, qstr::weapon_proximity_gun))
	{
		return WID_PROXIMITY_GUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_rocketlauncher))
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (QCPP_SEQ (c, qstr::weapon_lightning))
	{
		return WID_LIGHTNING;
	}
	if (QCPP_SEQ (c, qstr::weapon_upgrade_lg))
	{
		return WID_LIGHTNING;
	}
	if (QCPP_SEQ (c, qstr::weapon_laser_gun))
	{
		return WID_LASER_CANNON;
	}
	if (QCPP_SEQ (c, qstr::weapon_crowbar))
	{
		return WID_CROWBAR;
	}
	if (QCPP_SEQ (c, qstr::weapon_knight_sword) || QCPP_SEQ (c, qstr::weapon_hknight_sword) ||
	    QCPP_SEQ (c, qstr::weapon_dagger) || QCPP_SEQ (c, qstr::weapon_spear))
	{
		return WID_SWORD;
	}
	if (QCPP_SEQ (c, qstr::weapon_chainsaw))
	{
		return WID_CHAINSAW;
	}
	if (QCPP_SEQ (c, qstr::weapon_gruntgun))
	{
		return WID_GRUNTGUN;
	}
	if (QCPP_SEQ (c, qstr::weapon_enfrifle))
	{
		return WID_ENFRIFLE;
	}
	return 0.0f;
}

// vr_gunprep.qc:63
float VR_GunPrep_MonsterWid (Str c, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_MonsterWid);
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		return WID_GRUNTGUN;
	}
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		return WID_ENFRIFLE;
	}
	if (QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		return WID_SWORD;
	}
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		return WID_CHAINSAW;
	}
	// AD support: an AD monster's gun by its classtype (vr_ad_enemyguns.qc)
	if (t != 0.0f)
	{
		return qbi::max_ (0.0f, qc::VR_ADGun_ForClass (t));
	}
	return 0.0f;
}

// vr_gunprep.qc:76
float VR_GunPrep_Collect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Collect);
	float i = 0.0f;
	while (frame.turn () && (i < 32.0f))
	{
		game::ref (G->vr_gp_seen, i) = 0.0f;
		i = i + 1.0f;
	}
	G->vr_gp_n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int c = E (e)->classname.id ();
		if (QCPP_SEQ (c, qstr::empty))
		{
			e = bi::nextent (Ent (e)).ofs ();
			continue;
		}
		if (QCPP_SEQ (bi::substring (Str (c), 0.0f, 7.0f).id (), qstr::weapon))
		{
			qc::VR_GunPrep_Wid (qc::VR_GunPrep_ClassWid (Str (c)));
		}
		else if (QCPP_SEQ (c, qstr::func_weapon_grabbable) || QCPP_SEQ (c, qstr::thrown_weapon))
		{
			qc::VR_GunPrep_Wid (E (e)->weapon);
		}
		else
		{
			if (QCPP_SEQ (bi::substring (Str (c), 0.0f, 8.0f).id (), qstr::monster))
			{
				qc::VR_GunPrep_Wid (qc::VR_GunPrep_MonsterWid (Str (c), E (e)->ad_classtype));
			}
			else if (QCPP_SEQ (c, qstr::backpack))
			{
				if ((float)((int)E (e)->items & (int)qk::IT_SHOTGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_SHOTGUN);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_SUPER_SHOTGUN);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_NAILGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_NAILGUN);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_SUPER_NAILGUN);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_GRENADE_LAUNCHER);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_ROCKET_LAUNCHER);
				}
				if ((float)((int)E (e)->items & (int)qk::IT_LIGHTNING) != 0.0f)
				{
					qc::VR_GunPrep_Wid (WID_LIGHTNING);
				}
			}
			else if (QCPP_SEQ (c, qstr::player))
			{
				qc::VR_GunPrep_Wid (E (e)->weapon);
				qc::VR_GunPrep_Wid (E (e)->weapon2);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon0);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon1);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon2);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon3);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon4);
				qc::VR_GunPrep_Wid (E (e)->holsterweapon5);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return G->vr_gp_n;
}

// vr_gunprep.qc:132
Str VR_GunPrep_Model (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Model);
	float h = qbi::floor (k / 2.0f);
	if (h >= G->vr_gp_n)
	{
		return qstr::empty;
	}
	float t1 = game::at (G->vr_gp_order, h);
	return qc::WeaponIdToModel (t1, (k - (h * 2.0f)) != 0.0f ? qk::QVR_WPNFLAG_USE_SECONDARY_AMMO : 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
