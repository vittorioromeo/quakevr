// vr_dummy_types.cpp -- the game code of QuakeC's vr_dummy_types.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/hip.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_fish.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue.h"
#include "decls/rogue_mummy.h"
#include "decls/rogue_s.h"
#include "decls/rogue_wrath.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "gview/vr_dummy_types.h"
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
constexpr int pow = 59;
constexpr int spawn = 13;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_Type = 9654;
constexpr int VR_Dummy_TypeSpawn = 9655;
constexpr int VR_Dummy_Make = 9656;
constexpr int VR_Dummy_Available = 9657;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_dummy_types.qc:11
void VR_Dummy_Type (float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Type, 5);
	// vr_dt_pack = 0;
	G->vr_dt_pack = 0.0f;
	// vr_dt_snd1 = "";
	G->vr_dt_snd1 = game::Str (QSTR(53425, ""));
	// vr_dt_snd2 = "";
	G->vr_dt_snd2 = game::Str (QSTR(53425, ""));
	// if(xType == 1)
	if (xType == 1.0f)
	{
		// vr_dt_class = "monster_enforcer"; vr_dt_name = "Enforcer";
		G->vr_dt_class = game::Str (QSTR(53646, "monster_enforcer"));
		G->vr_dt_name = game::Str (QSTR(66879, "Enforcer"));
		// vr_dt_stand = 0; vr_dt_stands = 7; vr_dt_pain = 66; vr_dt_pains = 4; vr_dt_atk = 31; vr_dt_atks = 10;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 7.0f;
		G->vr_dt_pain = 66.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 31.0f;
		G->vr_dt_atks = 10.0f;
		// vr_dt_snd1 = "enforcer/pain1.wav"; vr_dt_snd2 = "enforcer/pain2.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55592, "enforcer/pain1.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(55593, "enforcer/pain2.wav"));
		// return;
		return;
	}
	// if(xType == 2)
	if (xType == 2.0f)
	{
		// vr_dt_class = "monster_knight"; vr_dt_name = "Knight";
		G->vr_dt_class = game::Str (QSTR(53524, "monster_knight"));
		G->vr_dt_name = game::Str (QSTR(66880, "Knight"));
		// vr_dt_stand = 0; vr_dt_stands = 9; vr_dt_pain = 28; vr_dt_pains = 3; vr_dt_atk = 42; vr_dt_atks = 10;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 28.0f;
		G->vr_dt_pains = 3.0f;
		G->vr_dt_atk = 42.0f;
		G->vr_dt_atks = 10.0f;
		// vr_dt_snd1 = "knight/khurt.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55558, "knight/khurt.wav"));
		// return;
		return;
	}
	// if(xType == 3)
	if (xType == 3.0f)
	{
		// vr_dt_class = "monster_hell_knight"; vr_dt_name = "Death Knight";
		G->vr_dt_class = game::Str (QSTR(53638, "monster_hell_knight"));
		G->vr_dt_name = game::Str (QSTR(66881, "Death Knight"));
		// vr_dt_stand = 0; vr_dt_stands = 9; vr_dt_pain = 37; vr_dt_pains = 5; vr_dt_atk = 112; vr_dt_atks = 10;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 37.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 112.0f;
		G->vr_dt_atks = 10.0f;
		// vr_dt_snd1 = "hknight/pain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55563, "hknight/pain1.wav"));
		// return;
		return;
	}
	// if(xType == 4)
	if (xType == 4.0f)
	{
		// vr_dt_class = "monster_ogre"; vr_dt_name = "Ogre";
		G->vr_dt_class = game::Str (QSTR(53624, "monster_ogre"));
		G->vr_dt_name = game::Str (QSTR(66882, "Ogre"));
		// vr_dt_stand = 0; vr_dt_stands = 9; vr_dt_pain = 67; vr_dt_pains = 5; vr_dt_atk = 33; vr_dt_atks = 14;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 67.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 33.0f;
		G->vr_dt_atks = 14.0f;
		// vr_dt_snd1 = "ogre/ogpain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55580, "ogre/ogpain1.wav"));
		// return;
		return;
	}
	// if(xType == 5)
	if (xType == 5.0f)
	{
		// vr_dt_class = "monster_demon1"; vr_dt_name = "Fiend";
		G->vr_dt_class = game::Str (QSTR(53520, "monster_demon1"));
		G->vr_dt_name = game::Str (QSTR(66883, "Fiend"));
		// vr_dt_stand = 0; vr_dt_stands = 13; vr_dt_pain = 39; vr_dt_pains = 6; vr_dt_atk = 54; vr_dt_atks = 15;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 13.0f;
		G->vr_dt_pain = 39.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 54.0f;
		G->vr_dt_atks = 15.0f;
		// vr_dt_snd1 = "demon/dpain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55575, "demon/dpain1.wav"));
		// return;
		return;
	}
	// if(xType == 6)
	if (xType == 6.0f)
	{
		// vr_dt_class = "monster_shambler"; vr_dt_name = "Shambler";
		G->vr_dt_class = game::Str (QSTR(53630, "monster_shambler"));
		G->vr_dt_name = game::Str (QSTR(66884, "Shambler"));
		// vr_dt_stand = 0; vr_dt_stands = 17; vr_dt_pain = 77; vr_dt_pains = 6; vr_dt_atk = 35; vr_dt_atks = 12;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 77.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 35.0f;
		G->vr_dt_atks = 12.0f;
		// vr_dt_snd1 = "shambler/shurt2.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55599, "shambler/shurt2.wav"));
		// return;
		return;
	}
	// if(xType == 7)
	if (xType == 7.0f)
	{
		// vr_dt_class = "monster_zombie"; vr_dt_name = "Zombie";
		G->vr_dt_class = game::Str (QSTR(53635, "monster_zombie"));
		G->vr_dt_name = game::Str (QSTR(66885, "Zombie"));
		// vr_dt_stand = 0; vr_dt_stands = 15; vr_dt_pain = 91; vr_dt_pains = 12; vr_dt_atk = 52; vr_dt_atks = 13;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 91.0f;
		G->vr_dt_pains = 12.0f;
		G->vr_dt_atk = 52.0f;
		G->vr_dt_atks = 13.0f;
		// vr_dt_snd1 = "zombie/z_pain.wav"; vr_dt_snd2 = "zombie/z_pain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55620, "zombie/z_pain.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(55621, "zombie/z_pain1.wav"));
		// return;
		return;
	}
	// if(xType == 8)
	if (xType == 8.0f)
	{
		// vr_dt_class = "monster_shalrath"; vr_dt_name = "Vore";
		G->vr_dt_class = game::Str (QSTR(53653, "monster_shalrath"));
		G->vr_dt_name = game::Str (QSTR(66886, "Vore"));
		// vr_dt_stand = 23; vr_dt_stands = 1; vr_dt_pain = 11; vr_dt_pains = 5; vr_dt_atk = 0; vr_dt_atks = 11; // (it stands on walk1)
		G->vr_dt_stand = 23.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 11.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 11.0f;
		// vr_dt_snd1 = "shalrath/pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55609, "shalrath/pain.wav"));
		// return;
		return;
	}
	// if(xType == 9)
	if (xType == 9.0f)
	{
		// vr_dt_class = "monster_wizard"; vr_dt_name = "Scrag";
		G->vr_dt_class = game::Str (QSTR(53633, "monster_wizard"));
		G->vr_dt_name = game::Str (QSTR(66887, "Scrag"));
		// vr_dt_stand = 0; vr_dt_stands = 15; vr_dt_pain = 42; vr_dt_pains = 4; vr_dt_atk = 29; vr_dt_atks = 13;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 42.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 29.0f;
		G->vr_dt_atks = 13.0f;
		// vr_dt_snd1 = "wizard/wpain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55614, "wizard/wpain.wav"));
		// return;
		return;
	}
	// if(xType == 10)
	if (xType == 10.0f)
	{
		// vr_dt_class = "monster_dog"; vr_dt_name = "Rottweiler";
		G->vr_dt_class = game::Str (QSTR(53519, "monster_dog"));
		G->vr_dt_name = game::Str (QSTR(66888, "Rottweiler"));
		// vr_dt_stand = 69; vr_dt_stands = 9; vr_dt_pain = 26; vr_dt_pains = 6; vr_dt_atk = 0; vr_dt_atks = 8;
		G->vr_dt_stand = 69.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 26.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 8.0f;
		// vr_dt_snd1 = "dog/dpain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55570, "dog/dpain1.wav"));
		// return;
		return;
	}
	// if(xType == 11)
	if (xType == 11.0f)
	{
		// vr_dt_class = "monster_tarbaby"; vr_dt_name = "Spawn";
		G->vr_dt_class = game::Str (QSTR(53521, "monster_tarbaby"));
		G->vr_dt_name = game::Str (QSTR(66889, "Spawn"));
		// vr_dt_stand = 0; vr_dt_stands = 1; vr_dt_pain = 0; vr_dt_pains = 0; vr_dt_atk = 50; vr_dt_atks = 6; // (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 50.0f;
		G->vr_dt_atks = 6.0f;
		// return;
		return;
	}
	// if(xType == 12)
	if (xType == 12.0f)
	{
		// vr_dt_class = "monster_fish"; vr_dt_name = "Rotfish";
		G->vr_dt_class = game::Str (QSTR(53523, "monster_fish"));
		G->vr_dt_name = game::Str (QSTR(66890, "Rotfish"));
		// vr_dt_stand = 39; vr_dt_stands = 18; vr_dt_pain = 57; vr_dt_pains = 9; vr_dt_atk = 0; vr_dt_atks = 18;
		G->vr_dt_stand = 39.0f;
		G->vr_dt_stands = 18.0f;
		G->vr_dt_pain = 57.0f;
		G->vr_dt_pains = 9.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 18.0f;
		// return;
		return;
	}
	// if(xType == 13)
	if (xType == 13.0f)
	{
		// vr_dt_class = "monster_gremlin"; vr_dt_name = "Gremlin"; vr_dt_pack = 1;
		G->vr_dt_class = game::Str (QSTR(53518, "monster_gremlin"));
		G->vr_dt_name = game::Str (QSTR(66891, "Gremlin"));
		G->vr_dt_pack = 1.0f;
		// vr_dt_stand = 0; vr_dt_stands = 17; vr_dt_pain = 100; vr_dt_pains = 4; vr_dt_atk = 71; vr_dt_atks = 13;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 100.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 71.0f;
		G->vr_dt_atks = 13.0f;
		// vr_dt_snd1 = "grem/pain1.wav"; vr_dt_snd2 = "grem/pain2.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62191, "grem/pain1.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(62192, "grem/pain2.wav"));
		// return;
		return;
	}
	// if(xType == 14)
	if (xType == 14.0f)
	{
		// vr_dt_class = "monster_scourge"; vr_dt_name = "Centroid"; vr_dt_pack = 1;
		G->vr_dt_class = game::Str (QSTR(53656, "monster_scourge"));
		G->vr_dt_name = game::Str (QSTR(66892, "Centroid"));
		G->vr_dt_pack = 1.0f;
		// vr_dt_stand = 0; vr_dt_stands = 12; vr_dt_pain = 31; vr_dt_pains = 5; vr_dt_atk = 20; vr_dt_atks = 11;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 12.0f;
		G->vr_dt_pain = 31.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 20.0f;
		G->vr_dt_atks = 11.0f;
		// vr_dt_snd1 = "scourge/pain.wav"; vr_dt_snd2 = "scourge/pain2.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62233, "scourge/pain.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(62234, "scourge/pain2.wav"));
		// return;
		return;
	}
	// if(xType == 15)
	if (xType == 15.0f)
	{
		// vr_dt_class = "monster_mummy"; vr_dt_name = "Mummy"; vr_dt_pack = 2;
		G->vr_dt_class = game::Str (QSTR(53721, "monster_mummy"));
		G->vr_dt_name = game::Str (QSTR(66893, "Mummy"));
		G->vr_dt_pack = 2.0f;
		// vr_dt_stand = 0; vr_dt_stands = 15; vr_dt_pain = 91; vr_dt_pains = 12; vr_dt_atk = 52; vr_dt_atks = 13;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 91.0f;
		G->vr_dt_pains = 12.0f;
		G->vr_dt_atk = 52.0f;
		G->vr_dt_atks = 13.0f;
		// vr_dt_snd1 = "zombie/z_pain.wav"; vr_dt_snd2 = "zombie/z_pain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55620, "zombie/z_pain.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(55621, "zombie/z_pain1.wav"));
		// return;
		return;
	}
	// if(xType == 16)
	if (xType == 16.0f)
	{
		// vr_dt_class = "monster_wrath"; vr_dt_name = "Wrath"; vr_dt_pack = 2;
		G->vr_dt_class = game::Str (QSTR(53644, "monster_wrath"));
		G->vr_dt_name = game::Str (QSTR(66894, "Wrath"));
		G->vr_dt_pack = 2.0f;
		// vr_dt_stand = 1; vr_dt_stands = 12; vr_dt_pain = 55; vr_dt_pains = 6; vr_dt_atk = 13; vr_dt_atks = 14;
		G->vr_dt_stand = 1.0f;
		G->vr_dt_stands = 12.0f;
		G->vr_dt_pain = 55.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 13.0f;
		G->vr_dt_atks = 14.0f;
		// vr_dt_snd1 = "wrath/wpain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62654, "wrath/wpain.wav"));
		// return;
		return;
	}
	// if(xType == 17)
	if (xType == 17.0f)
	{
		// vr_dt_class = "monster_super_wrath"; vr_dt_name = "Overlord"; vr_dt_pack = 2;
		G->vr_dt_class = game::Str (QSTR(53774, "monster_super_wrath"));
		G->vr_dt_name = game::Str (QSTR(66895, "Overlord"));
		G->vr_dt_pack = 2.0f;
		// vr_dt_stand = 1; vr_dt_stands = 15; vr_dt_pain = 66; vr_dt_pains = 14; vr_dt_atk = 16; vr_dt_atks = 10;
		G->vr_dt_stand = 1.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 66.0f;
		G->vr_dt_pains = 14.0f;
		G->vr_dt_atk = 16.0f;
		G->vr_dt_atks = 10.0f;
		// vr_dt_snd1 = "wrath/wpain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62654, "wrath/wpain.wav"));
		// return;
		return;
	}
	// if(xType == 18)
	if (xType == 18.0f)
	{
		// vr_dt_class = "monster_eel"; vr_dt_name = "Electric Eel"; vr_dt_pack = 2;
		G->vr_dt_class = game::Str (QSTR(53522, "monster_eel"));
		G->vr_dt_name = game::Str (QSTR(66896, "Electric Eel"));
		G->vr_dt_pack = 2.0f;
		// vr_dt_stand = 0; vr_dt_stands = 6; vr_dt_pain = 0; vr_dt_pains = 0; vr_dt_atk = 0; vr_dt_atks = 6; // (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 6.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 6.0f;
		// vr_dt_snd1 = "eel/epain3.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62368, "eel/epain3.wav"));
		// return;
		return;
	}
	// if(xType == 19)
	if (xType == 19.0f)
	{
		// vr_dt_class = "monster_ogre_rocket"; vr_dt_name = "Rocket Ogre"; vr_dt_pack = 3; // (vr_mg3_ogre.qc: the ogre's frames)
		G->vr_dt_class = game::Str (QSTR(53870, "monster_ogre_rocket"));
		G->vr_dt_name = game::Str (QSTR(66897, "Rocket Ogre"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 9; vr_dt_pain = 67; vr_dt_pains = 5; vr_dt_atk = 33; vr_dt_atks = 14;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 67.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 33.0f;
		G->vr_dt_atks = 14.0f;
		// vr_dt_snd1 = "owned/mg3/armagon/pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(62997, "owned/mg3/armagon/pain.wav"));
		// return;
		return;
	}
	// if(xType == 20)
	if (xType == 20.0f)
	{
		// vr_dt_class = "monster_demodog"; vr_dt_name = "Demo Dog"; vr_dt_pack = 3; // (vr_mg3_demodog.qc: the rottweiler's frames)
		G->vr_dt_class = game::Str (QSTR(55938, "monster_demodog"));
		G->vr_dt_name = game::Str (QSTR(66898, "Demo Dog"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 69; vr_dt_stands = 9; vr_dt_pain = 26; vr_dt_pains = 6; vr_dt_atk = 0; vr_dt_atks = 8;
		G->vr_dt_stand = 69.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 26.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 8.0f;
		// vr_dt_snd1 = "dog/dpain1.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55570, "dog/dpain1.wav"));
		// return;
		return;
	}
	// if(xType == 21)
	if (xType == 21.0f)
	{
		// vr_dt_class = "monster_ranged_knight"; vr_dt_name = "Ranged Knight"; vr_dt_pack = 3; // (vr_mg3_rknight.qc: the death knight's frames)
		G->vr_dt_class = game::Str (QSTR(53640, "monster_ranged_knight"));
		G->vr_dt_name = game::Str (QSTR(66899, "Ranged Knight"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 9; vr_dt_pain = 37; vr_dt_pains = 5; vr_dt_atk = 155; vr_dt_atks = 11; // (magicc)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 37.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 155.0f;
		G->vr_dt_atks = 11.0f;
		// vr_dt_snd1 = "owned/mg3/rknight/pain_01.wav"; vr_dt_snd2 = "owned/mg3/rknight/pain_02.wav";
		G->vr_dt_snd1 = game::Str (QSTR(63008, "owned/mg3/rknight/pain_01.wav"));
		G->vr_dt_snd2 = game::Str (QSTR(63009, "owned/mg3/rknight/pain_02.wav"));
		// return;
		return;
	}
	// if(xType == 30)
	if (xType == 30.0f)
	{
		// vr_dt_class = "monster_orb"; vr_dt_name = "Orb"; vr_dt_pack = 3;
		G->vr_dt_class = game::Str (QSTR(53627, "monster_orb"));
		G->vr_dt_name = game::Str (QSTR(66900, "Orb"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 1; vr_dt_pain = 2; vr_dt_pains = 1; vr_dt_atk = 1; vr_dt_atks = 2; // (three frames: hover, two blinks)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 2.0f;
		G->vr_dt_pains = 1.0f;
		G->vr_dt_atk = 1.0f;
		G->vr_dt_atks = 2.0f;
		// vr_dt_snd1 = "owned/mg3/orb/orb_pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(63068, "owned/mg3/orb/orb_pain.wav"));
		// return;
		return;
	}
	// if(xType == 33)
	if (xType == 33.0f)
	{
		// vr_dt_class = "monster_super_shambler"; vr_dt_name = "Super Shambler"; vr_dt_pack = 3; // (the shambler's frames)
		G->vr_dt_class = game::Str (QSTR(53773, "monster_super_shambler"));
		G->vr_dt_name = game::Str (QSTR(66901, "Super Shambler"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 17; vr_dt_pain = 77; vr_dt_pains = 6; vr_dt_atk = 35; vr_dt_atks = 12;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 77.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 35.0f;
		G->vr_dt_atks = 12.0f;
		// vr_dt_snd1 = "shambler/shurt2.wav";
		G->vr_dt_snd1 = game::Str (QSTR(55599, "shambler/shurt2.wav"));
		// return;
		return;
	}
	// if(xType == 32)
	if (xType == 32.0f)
	{
		// vr_dt_class = "monster_lava_man"; vr_dt_name = "Lava Man"; vr_dt_pack = 3; // (Dawn of the Machine's: MG3's model)
		G->vr_dt_class = game::Str (QSTR(53859, "monster_lava_man"));
		G->vr_dt_name = game::Str (QSTR(66902, "Lava Man"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 17; vr_dt_stands = 5; vr_dt_pain = 80; vr_dt_pains = 10; vr_dt_atk = 57; vr_dt_atks = 23;
		G->vr_dt_stand = 17.0f;
		G->vr_dt_stands = 5.0f;
		G->vr_dt_pain = 80.0f;
		G->vr_dt_pains = 10.0f;
		G->vr_dt_atk = 57.0f;
		G->vr_dt_atks = 23.0f;
		// vr_dt_snd1 = "boss1/pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(61941, "boss1/pain.wav"));
		// return;
		return;
	}
	// if(xType == 40)
	if (xType == 40.0f)
	{
		// vr_dt_class = "monster_boss_final"; vr_dt_name = "Chthon"; vr_dt_pack = 3; // (id's model; MG3's spheres: its data)
		G->vr_dt_class = game::Str (QSTR(55936, "monster_boss_final"));
		G->vr_dt_name = game::Str (QSTR(66903, "Chthon"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 17; vr_dt_stands = 31; vr_dt_pain = 80; vr_dt_pains = 10; vr_dt_atk = 57; vr_dt_atks = 23;
		G->vr_dt_stand = 17.0f;
		G->vr_dt_stands = 31.0f;
		G->vr_dt_pain = 80.0f;
		G->vr_dt_pains = 10.0f;
		G->vr_dt_atk = 57.0f;
		G->vr_dt_atks = 23.0f;
		// vr_dt_snd1 = "boss1/pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(61941, "boss1/pain.wav"));
		// return;
		return;
	}
	// if(xType == 31)
	if (xType == 31.0f)
	{
		// vr_dt_class = "monster_tarbaby"; vr_dt_name = "Slime"; // (the spawn's model: no MG3 data needed; killed, it splits)
		G->vr_dt_class = game::Str (QSTR(53521, "monster_tarbaby"));
		G->vr_dt_name = game::Str (QSTR(66904, "Slime"));
		// vr_dt_stand = 0; vr_dt_stands = 1; vr_dt_pain = 0; vr_dt_pains = 0; vr_dt_atk = 50; vr_dt_atks = 6; // (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 50.0f;
		G->vr_dt_atks = 6.0f;
		// return;
		return;
	}
	// if(xType == 50)
	if (xType == 50.0f)
	{
		// vr_dt_class = "monster_oldone_new"; vr_dt_name = "Shub-Niggurath"; vr_dt_pack = 3;
		G->vr_dt_class = game::Str (QSTR(53860, "monster_oldone_new"));
		G->vr_dt_name = game::Str (QSTR(66905, "Shub-Niggurath"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 46; vr_dt_pain = 46; vr_dt_pains = 15; vr_dt_atk = 46; vr_dt_atks = 15;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 46.0f;
		G->vr_dt_pain = 46.0f;
		G->vr_dt_pains = 15.0f;
		G->vr_dt_atk = 46.0f;
		G->vr_dt_atks = 15.0f;
		// vr_dt_snd1 = "owned/mg3/orb/orb_pain.wav";
		G->vr_dt_snd1 = game::Str (QSTR(63068, "owned/mg3/orb/orb_pain.wav"));
		// return;
		return;
	}
	// if(xType == 51)
	if (xType == 51.0f)
	{
		// vr_dt_class = "monster_shub_eye"; vr_dt_name = "Shub's Eye"; vr_dt_pack = 3;
		G->vr_dt_class = game::Str (QSTR(53861, "monster_shub_eye"));
		G->vr_dt_name = game::Str (QSTR(66906, "Shub's Eye"));
		G->vr_dt_pack = 3.0f;
		// vr_dt_stand = 0; vr_dt_stands = 1; vr_dt_pain = 0; vr_dt_pains = 0; vr_dt_atk = 0; vr_dt_atks = 1; // (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 1.0f;
		// return;
		return;
	}
	// vr_dt_class = "monster_army"; vr_dt_name = "Grunt";
	G->vr_dt_class = game::Str (QSTR(53651, "monster_army"));
	G->vr_dt_name = game::Str (QSTR(66907, "Grunt"));
	// vr_dt_stand = 0; vr_dt_stands = 8; vr_dt_pain = 40; vr_dt_pains = 6; vr_dt_atk = 81; vr_dt_atks = 9;
	G->vr_dt_stand = 0.0f;
	G->vr_dt_stands = 8.0f;
	G->vr_dt_pain = 40.0f;
	G->vr_dt_pains = 6.0f;
	G->vr_dt_atk = 81.0f;
	G->vr_dt_atks = 9.0f;
	// vr_dt_snd1 = "soldier/pain1.wav"; vr_dt_snd2 = "soldier/pain2.wav";
	G->vr_dt_snd1 = game::Str (QSTR(55584, "soldier/pain1.wav"));
	G->vr_dt_snd2 = game::Str (QSTR(55585, "soldier/pain2.wav"));
	// };
}

// vr_dummy_types.qc:217
void VR_Dummy_TypeSpawn (float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_TypeSpawn, 2);
	// if(xType == 1) { monster_enforcer(); return; }
	if (xType == 1.0f)
	{
		qc::monster_enforcer();
		return;
	}
	// if(xType == 2) { monster_knight(); return; }
	if (xType == 2.0f)
	{
		qc::monster_knight();
		return;
	}
	// if(xType == 3) { monster_hell_knight(); return; }
	if (xType == 3.0f)
	{
		qc::monster_hell_knight();
		return;
	}
	// if(xType == 4) { monster_ogre(); return; }
	if (xType == 4.0f)
	{
		qc::monster_ogre();
		return;
	}
	// if(xType == 5) { monster_demon1(); return; }
	if (xType == 5.0f)
	{
		qc::monster_demon1();
		return;
	}
	// if(xType == 6) { monster_shambler(); return; }
	if (xType == 6.0f)
	{
		qc::monster_shambler();
		return;
	}
	// if(xType == 7) { monster_zombie(); return; }
	if (xType == 7.0f)
	{
		qc::monster_zombie();
		return;
	}
	// if(xType == 8) { monster_shalrath(); return; }
	if (xType == 8.0f)
	{
		qc::monster_shalrath();
		return;
	}
	// if(xType == 9) { monster_wizard(); return; }
	if (xType == 9.0f)
	{
		qc::monster_wizard();
		return;
	}
	// if(xType == 10) { monster_dog(); return; }
	if (xType == 10.0f)
	{
		qc::monster_dog();
		return;
	}
	// if(xType == 11) { monster_tarbaby(); return; }
	if (xType == 11.0f)
	{
		qc::monster_tarbaby();
		return;
	}
	// if(xType == 12) { monster_fish(); return; }
	if (xType == 12.0f)
	{
		qc::monster_fish();
		return;
	}
	// if(xType == 13) { monster_gremlin(); return; }
	if (xType == 13.0f)
	{
		qc::monster_gremlin();
		return;
	}
	// if(xType == 14) { monster_scourge(); return; }
	if (xType == 14.0f)
	{
		qc::monster_scourge();
		return;
	}
	// if(xType == 15) { monster_mummy(); return; }
	if (xType == 15.0f)
	{
		qc::monster_mummy();
		return;
	}
	// if(xType == 16) { monster_wrath(); return; }
	if (xType == 16.0f)
	{
		qc::monster_wrath();
		return;
	}
	// if(xType == 17) { monster_super_wrath(); return; }
	if (xType == 17.0f)
	{
		qc::monster_super_wrath();
		return;
	}
	// if(xType == 18) { monster_eel(); return; }
	if (xType == 18.0f)
	{
		qc::monster_eel();
		return;
	}
	// if(xType == 19) { monster_ogre_rocket(); return; }
	if (xType == 19.0f)
	{
		qc::monster_ogre_rocket();
		return;
	}
	// if(xType == 20) { monster_demodog(); return; }
	if (xType == 20.0f)
	{
		qc::monster_demodog();
		return;
	}
	// if(xType == 21) { monster_ranged_knight(); return; }
	if (xType == 21.0f)
	{
		qc::monster_ranged_knight();
		return;
	}
	// if(xType == 30) { monster_orb(); return; }
	if (xType == 30.0f)
	{
		qc::monster_orb();
		return;
	}
	// if(xType == 31) { monster_slime(); return; }
	if (xType == 31.0f)
	{
		qc::monster_slime();
		return;
	}
	// if(xType == 32) { monster_lava_man_mg3(); return; }
	if (xType == 32.0f)
	{
		qc::monster_lava_man_mg3();
		return;
	}
	// if(xType == 33) { monster_super_shambler(); return; }
	if (xType == 33.0f)
	{
		qc::monster_super_shambler();
		return;
	}
	// if(xType == 50) { monster_oldone_new(); self.mg3_shub_free = TRUE; return; } // (killed, she ends nothing)
	if (xType == 50.0f)
	{
		qc::monster_oldone_new();
		game::self ().set (&qfields::mg3_shub_free, G->TRUE_);
		return;
	}
	// if(xType == 51) { monster_shub_eye(); return; }
	if (xType == 51.0f)
	{
		qc::monster_shub_eye();
		return;
	}
	// if(xType == 40) { monster_boss_final(); if(self.classname == "monster_boss") { MG3_Chthon_Body(); } return; } // (risen)
	if (xType == 40.0f)
	{
		qc::monster_boss_final();
		if (QCPP_SEQ(E(G->self)->classname, QSTR(53517, "monster_boss")))
		{
			qc::MG3_Chthon_Body();
		}
		return;
	}
	// monster_army();
	qc::monster_army();
	// };
}

// vr_dummy_types.qc:253
float VR_Dummy_Make (float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Make, 2);
	float total, gremlins, dm;
	// VR_Dummy_Type(xType);
	qc::VR_Dummy_Type(xType);
	// self.classname = vr_dt_class;
	game::self ().set (&qfields::classname, G->vr_dt_class);
	// self.spawnflags = 0;
	game::self ().set (&qfields::spawnflags, 0.0f);
	// float total = total_monsters;
	total = G->total_monsters;
	// float gremlins = NumGremlins;
	gremlins = G->NumGremlins;
	// float dm = deathmatch;
	dm = G->deathmatch;
	// deathmatch = 0;
	G->deathmatch = 0.0f;
	// vr_agr_hold = vr_agr_hold + 1; // (never an armed humanoid's replacement: vr_armedrepl.qc)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_Dummy_TypeSpawn(xType);
	qc::VR_Dummy_TypeSpawn(xType);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// deathmatch = dm;
	G->deathmatch = dm;
	// total_monsters = total;
	G->total_monsters = total;
	// NumGremlins = gremlins;
	G->NumGremlins = gremlins;
	// self.spawnflags = 0; // (an ogre made a boss at random)
	game::self ().set (&qfields::spawnflags, 0.0f);
	// self.vr_dummy_th_run = self.th_run; // (its get-up's end: VR_Knockdown_Step)
	game::self ().set (&qfields::vr_dummy_th_run, E(G->self)->th_run);
	// self.th_stand = world.th_stand;
	game::self ().set (&qfields::th_stand, E(G->world)->th_stand);
	// self.th_walk = world.th_walk;
	game::self ().set (&qfields::th_walk, E(G->world)->th_walk);
	// self.th_run = world.th_run;
	game::self ().set (&qfields::th_run, E(G->world)->th_run);
	// self.th_missile = world.th_missile;
	game::self ().set (&qfields::th_missile, E(G->world)->th_missile);
	// self.th_melee = world.th_melee;
	game::self ().set (&qfields::th_melee, E(G->world)->th_melee);
	// self.th_vrshove = world.th_vrshove;
	game::self ().set (&qfields::th_vrshove, E(G->world)->th_vrshove);
	// self.use = world.use;
	game::self ().set (&qfields::use, E(G->world)->use);
	// return self.model != ""; // (a removed entity's model is cleared)
	return QCPP_SNE(E(G->self)->model, QSTR(53425, ""));
}

// vr_dummy_types.qc:288
float VR_Dummy_Available (float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Available, 4);
	float pair, bit, tried, ternary, ternary_77504, available, ternary_77508, ternary_77509, t0;
	int oldSelf, probe;
	// if(xType < 1 || xType >= VR_DUMMY_TYPES)
	if ((xType < 1.0f) || (xType >= G->VR_DUMMY_TYPES_))
	{
		// return xType == 0;
		return xType == 0.0f;
	}
	// float pair = floor(xType / 24); // (0, 1, 2: which pair of floats holds its bit, 24 to a float)
	pair = qbi::floor(xType / 24.0f);
	// float bit = pow(2, xType - pair * 24);
	bit = QBUILTINF(qb::pow, 2.0f, xType - (pair * 24.0f));
	// float tried = (pair == 2) ? vr_dummy_tried3 : ((pair == 1) ? vr_dummy_tried2 : vr_dummy_tried);
	if (pair == 2.0f)
	{
		ternary = G->vr_dummy_tried3;
	}
	else
	{
		if (pair == 1.0f)
		{
			ternary_77504 = G->vr_dummy_tried2;
		}
		else
		{
			ternary_77504 = G->vr_dummy_tried;
		}
		ternary = ternary_77504;
	}
	tried = ternary;
	// if(!(tried & bit))
	if (!QI((float)((int)tried & (int)bit)))
	{
		// if(pair == 2) { vr_dummy_tried3 = vr_dummy_tried3 | bit; }
		if (pair == 2.0f)
		{
			G->vr_dummy_tried3 = (float)((int)G->vr_dummy_tried3 | (int)bit);
			// else if(pair == 1) { vr_dummy_tried2 = vr_dummy_tried2 | bit; }
		}
		else if (pair == 1.0f)
		{
			G->vr_dummy_tried2 = (float)((int)G->vr_dummy_tried2 | (int)bit);
			// else { vr_dummy_tried = vr_dummy_tried | bit; }
		}
		else
		{
			G->vr_dummy_tried = (float)((int)G->vr_dummy_tried | (int)bit);
			// entity oldSelf = self;
		}
		oldSelf = G->self.ofs ();
		// self = spawn();
		G->self = game::Ent (QBUILTINI(qb::spawn));
		// entity probe = self;
		probe = G->self.ofs ();
		// if(VR_Dummy_Make(xType))
		t0 = qc::VR_Dummy_Make(xType) != 0.0f;
		if (QI(t0))
		{
			// if(pair == 2) { vr_dummy_available3 = vr_dummy_available3 | bit; }
			if (pair == 2.0f)
			{
				G->vr_dummy_available3 = (float)((int)G->vr_dummy_available3 | (int)bit);
				// else if(pair == 1) { vr_dummy_available2 = vr_dummy_available2 | bit; }
			}
			else if (pair == 1.0f)
			{
				G->vr_dummy_available2 = (float)((int)G->vr_dummy_available2 | (int)bit);
				// else { vr_dummy_available = vr_dummy_available | bit; }
			}
			else
			{
				G->vr_dummy_available = (float)((int)G->vr_dummy_available | (int)bit);
				// remove(probe);
			}
			QBUILTIN(qb::remove, probe);
		}
		// self = oldSelf;
		G->self = game::Ent (oldSelf);
	}
	// float available = (pair == 2) ? vr_dummy_available3 : ((pair == 1) ? vr_dummy_available2 : vr_dummy_available);
	if (pair == 2.0f)
	{
		ternary_77508 = G->vr_dummy_available3;
	}
	else
	{
		if (pair == 1.0f)
		{
			ternary_77509 = G->vr_dummy_available2;
		}
		else
		{
			ternary_77509 = G->vr_dummy_available;
		}
		ternary_77508 = ternary_77509;
	}
	available = ternary_77508;
	// return (available & bit) != 0;
	return (float)((int)available & (int)bit) != 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Dummy_Type ()
{
	float *const qg = qcvm->globals;
	qc::VR_Dummy_Type (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Dummy_TypeSpawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_Dummy_TypeSpawn (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Dummy_Make ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Dummy_Make (F(OFS_PARM0));
}
void VR_Dummy_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Dummy_Available (F(OFS_PARM0));
}
} // namespace qct
