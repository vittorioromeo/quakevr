// vr_dummy_types.cpp -- the game code of QuakeC's vr_dummy_types.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_Type = 9654;
constexpr int VR_Dummy_TypeSpawn = 9655;
constexpr int VR_Dummy_Make = 9656;
constexpr int VR_Dummy_Available = 9657;
} // namespace fnum
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_dummy_types.qc:11
void VR_Dummy_Type (float xType)
{
	QCPP_FN (VR_Dummy_Type);
	G->vr_dt_pack = 0.0f;
	G->vr_dt_snd1 = QS ("");
	G->vr_dt_snd2 = QS ("");
	if (xType == 1.0f)
	{
		G->vr_dt_class = QS ("monster_enforcer");
		G->vr_dt_name = QS ("Enforcer");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 7.0f;
		G->vr_dt_pain = 66.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 31.0f;
		G->vr_dt_atks = 10.0f;
		G->vr_dt_snd1 = QS ("enforcer/pain1.wav");
		G->vr_dt_snd2 = QS ("enforcer/pain2.wav");
		return;
	}
	if (xType == 2.0f)
	{
		G->vr_dt_class = QS ("monster_knight");
		G->vr_dt_name = QS ("Knight");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 28.0f;
		G->vr_dt_pains = 3.0f;
		G->vr_dt_atk = 42.0f;
		G->vr_dt_atks = 10.0f;
		G->vr_dt_snd1 = QS ("knight/khurt.wav");
		return;
	}
	if (xType == 3.0f)
	{
		G->vr_dt_class = QS ("monster_hell_knight");
		G->vr_dt_name = QS ("Death Knight");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 37.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 112.0f;
		G->vr_dt_atks = 10.0f;
		G->vr_dt_snd1 = QS ("hknight/pain1.wav");
		return;
	}
	if (xType == 4.0f)
	{
		G->vr_dt_class = QS ("monster_ogre");
		G->vr_dt_name = QS ("Ogre");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 67.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 33.0f;
		G->vr_dt_atks = 14.0f;
		G->vr_dt_snd1 = QS ("ogre/ogpain1.wav");
		return;
	}
	if (xType == 5.0f)
	{
		G->vr_dt_class = QS ("monster_demon1");
		G->vr_dt_name = QS ("Fiend");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 13.0f;
		G->vr_dt_pain = 39.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 54.0f;
		G->vr_dt_atks = 15.0f;
		G->vr_dt_snd1 = QS ("demon/dpain1.wav");
		return;
	}
	if (xType == 6.0f)
	{
		G->vr_dt_class = QS ("monster_shambler");
		G->vr_dt_name = QS ("Shambler");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 77.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 35.0f;
		G->vr_dt_atks = 12.0f;
		G->vr_dt_snd1 = QS ("shambler/shurt2.wav");
		return;
	}
	if (xType == 7.0f)
	{
		G->vr_dt_class = QS ("monster_zombie");
		G->vr_dt_name = QS ("Zombie");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 91.0f;
		G->vr_dt_pains = 12.0f;
		G->vr_dt_atk = 52.0f;
		G->vr_dt_atks = 13.0f;
		G->vr_dt_snd1 = QS ("zombie/z_pain.wav");
		G->vr_dt_snd2 = QS ("zombie/z_pain1.wav");
		return;
	}
	if (xType == 8.0f)
	{
		G->vr_dt_class = QS ("monster_shalrath");
		G->vr_dt_name = QS ("Vore");
		// (it stands on walk1)
		G->vr_dt_stand = 23.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 11.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 11.0f;
		G->vr_dt_snd1 = QS ("shalrath/pain.wav");
		return;
	}
	if (xType == 9.0f)
	{
		G->vr_dt_class = QS ("monster_wizard");
		G->vr_dt_name = QS ("Scrag");
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 42.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 29.0f;
		G->vr_dt_atks = 13.0f;
		G->vr_dt_snd1 = QS ("wizard/wpain.wav");
		return;
	}
	if (xType == 10.0f)
	{
		G->vr_dt_class = QS ("monster_dog");
		G->vr_dt_name = QS ("Rottweiler");
		G->vr_dt_stand = 69.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 26.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 8.0f;
		G->vr_dt_snd1 = QS ("dog/dpain1.wav");
		return;
	}
	if (xType == 11.0f)
	{
		G->vr_dt_class = QS ("monster_tarbaby");
		G->vr_dt_name = QS ("Spawn");
		// (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 50.0f;
		G->vr_dt_atks = 6.0f;
		return;
	}
	if (xType == 12.0f)
	{
		G->vr_dt_class = QS ("monster_fish");
		G->vr_dt_name = QS ("Rotfish");
		G->vr_dt_stand = 39.0f;
		G->vr_dt_stands = 18.0f;
		G->vr_dt_pain = 57.0f;
		G->vr_dt_pains = 9.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 18.0f;
		return;
	}
	if (xType == 13.0f)
	{
		G->vr_dt_class = QS ("monster_gremlin");
		G->vr_dt_name = QS ("Gremlin");
		G->vr_dt_pack = 1.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 100.0f;
		G->vr_dt_pains = 4.0f;
		G->vr_dt_atk = 71.0f;
		G->vr_dt_atks = 13.0f;
		G->vr_dt_snd1 = QS ("grem/pain1.wav");
		G->vr_dt_snd2 = QS ("grem/pain2.wav");
		return;
	}
	if (xType == 14.0f)
	{
		G->vr_dt_class = QS ("monster_scourge");
		G->vr_dt_name = QS ("Centroid");
		G->vr_dt_pack = 1.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 12.0f;
		G->vr_dt_pain = 31.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 20.0f;
		G->vr_dt_atks = 11.0f;
		G->vr_dt_snd1 = QS ("scourge/pain.wav");
		G->vr_dt_snd2 = QS ("scourge/pain2.wav");
		return;
	}
	if (xType == 15.0f)
	{
		G->vr_dt_class = QS ("monster_mummy");
		G->vr_dt_name = QS ("Mummy");
		G->vr_dt_pack = 2.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 91.0f;
		G->vr_dt_pains = 12.0f;
		G->vr_dt_atk = 52.0f;
		G->vr_dt_atks = 13.0f;
		G->vr_dt_snd1 = QS ("zombie/z_pain.wav");
		G->vr_dt_snd2 = QS ("zombie/z_pain1.wav");
		return;
	}
	if (xType == 16.0f)
	{
		G->vr_dt_class = QS ("monster_wrath");
		G->vr_dt_name = QS ("Wrath");
		G->vr_dt_pack = 2.0f;
		G->vr_dt_stand = 1.0f;
		G->vr_dt_stands = 12.0f;
		G->vr_dt_pain = 55.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 13.0f;
		G->vr_dt_atks = 14.0f;
		G->vr_dt_snd1 = QS ("wrath/wpain.wav");
		return;
	}
	if (xType == 17.0f)
	{
		G->vr_dt_class = QS ("monster_super_wrath");
		G->vr_dt_name = QS ("Overlord");
		G->vr_dt_pack = 2.0f;
		G->vr_dt_stand = 1.0f;
		G->vr_dt_stands = 15.0f;
		G->vr_dt_pain = 66.0f;
		G->vr_dt_pains = 14.0f;
		G->vr_dt_atk = 16.0f;
		G->vr_dt_atks = 10.0f;
		G->vr_dt_snd1 = QS ("wrath/wpain.wav");
		return;
	}
	if (xType == 18.0f)
	{
		G->vr_dt_class = QS ("monster_eel");
		G->vr_dt_name = QS ("Electric Eel");
		G->vr_dt_pack = 2.0f;
		// (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 6.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 6.0f;
		G->vr_dt_snd1 = QS ("eel/epain3.wav");
		return;
	}
	if (xType == 19.0f)
	{
		// (vr_mg3_ogre.qc: the ogre's frames)
		G->vr_dt_class = QS ("monster_ogre_rocket");
		G->vr_dt_name = QS ("Rocket Ogre");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 67.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 33.0f;
		G->vr_dt_atks = 14.0f;
		G->vr_dt_snd1 = QS ("owned/mg3/armagon/pain.wav");
		return;
	}
	if (xType == 20.0f)
	{
		// (vr_mg3_demodog.qc: the rottweiler's frames)
		G->vr_dt_class = QS ("monster_demodog");
		G->vr_dt_name = QS ("Demo Dog");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 69.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 26.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 8.0f;
		G->vr_dt_snd1 = QS ("dog/dpain1.wav");
		return;
	}
	if (xType == 21.0f)
	{
		// (vr_mg3_rknight.qc: the death knight's frames)
		G->vr_dt_class = QS ("monster_ranged_knight");
		G->vr_dt_name = QS ("Ranged Knight");
		G->vr_dt_pack = 3.0f;
		// (magicc)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 9.0f;
		G->vr_dt_pain = 37.0f;
		G->vr_dt_pains = 5.0f;
		G->vr_dt_atk = 155.0f;
		G->vr_dt_atks = 11.0f;
		G->vr_dt_snd1 = QS ("owned/mg3/rknight/pain_01.wav");
		G->vr_dt_snd2 = QS ("owned/mg3/rknight/pain_02.wav");
		return;
	}
	if (xType == 30.0f)
	{
		G->vr_dt_class = QS ("monster_orb");
		G->vr_dt_name = QS ("Orb");
		G->vr_dt_pack = 3.0f;
		// (three frames: hover, two blinks)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 2.0f;
		G->vr_dt_pains = 1.0f;
		G->vr_dt_atk = 1.0f;
		G->vr_dt_atks = 2.0f;
		G->vr_dt_snd1 = QS ("owned/mg3/orb/orb_pain.wav");
		return;
	}
	if (xType == 33.0f)
	{
		// (the shambler's frames)
		G->vr_dt_class = QS ("monster_super_shambler");
		G->vr_dt_name = QS ("Super Shambler");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 17.0f;
		G->vr_dt_pain = 77.0f;
		G->vr_dt_pains = 6.0f;
		G->vr_dt_atk = 35.0f;
		G->vr_dt_atks = 12.0f;
		G->vr_dt_snd1 = QS ("shambler/shurt2.wav");
		return;
	}
	if (xType == 32.0f)
	{
		// (Dawn of the Machine's: MG3's model)
		G->vr_dt_class = QS ("monster_lava_man");
		G->vr_dt_name = QS ("Lava Man");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 17.0f;
		G->vr_dt_stands = 5.0f;
		G->vr_dt_pain = 80.0f;
		G->vr_dt_pains = 10.0f;
		G->vr_dt_atk = 57.0f;
		G->vr_dt_atks = 23.0f;
		G->vr_dt_snd1 = QS ("boss1/pain.wav");
		return;
	}
	if (xType == 40.0f)
	{
		// (id's model; MG3's spheres: its data)
		G->vr_dt_class = QS ("monster_boss_final");
		G->vr_dt_name = QS ("Chthon");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 17.0f;
		G->vr_dt_stands = 31.0f;
		G->vr_dt_pain = 80.0f;
		G->vr_dt_pains = 10.0f;
		G->vr_dt_atk = 57.0f;
		G->vr_dt_atks = 23.0f;
		G->vr_dt_snd1 = QS ("boss1/pain.wav");
		return;
	}
	if (xType == 31.0f)
	{
		// (the spawn's model: no MG3 data needed; killed, it splits)
		G->vr_dt_class = QS ("monster_tarbaby");
		G->vr_dt_name = QS ("Slime");
		// (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 50.0f;
		G->vr_dt_atks = 6.0f;
		return;
	}
	if (xType == 50.0f)
	{
		G->vr_dt_class = QS ("monster_oldone_new");
		G->vr_dt_name = QS ("Shub-Niggurath");
		G->vr_dt_pack = 3.0f;
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 46.0f;
		G->vr_dt_pain = 46.0f;
		G->vr_dt_pains = 15.0f;
		G->vr_dt_atk = 46.0f;
		G->vr_dt_atks = 15.0f;
		G->vr_dt_snd1 = QS ("owned/mg3/orb/orb_pain.wav");
		return;
	}
	if (xType == 51.0f)
	{
		G->vr_dt_class = QS ("monster_shub_eye");
		G->vr_dt_name = QS ("Shub's Eye");
		G->vr_dt_pack = 3.0f;
		// (no pain)
		G->vr_dt_stand = 0.0f;
		G->vr_dt_stands = 1.0f;
		G->vr_dt_pain = 0.0f;
		G->vr_dt_pains = 0.0f;
		G->vr_dt_atk = 0.0f;
		G->vr_dt_atks = 1.0f;
		return;
	}
	G->vr_dt_class = QS ("monster_army");
	G->vr_dt_name = QS ("Grunt");
	G->vr_dt_stand = 0.0f;
	G->vr_dt_stands = 8.0f;
	G->vr_dt_pain = 40.0f;
	G->vr_dt_pains = 6.0f;
	G->vr_dt_atk = 81.0f;
	G->vr_dt_atks = 9.0f;
	G->vr_dt_snd1 = QS ("soldier/pain1.wav");
	G->vr_dt_snd2 = QS ("soldier/pain2.wav");
}

// vr_dummy_types.qc:217
void VR_Dummy_TypeSpawn (float xType)
{
	QCPP_FN (VR_Dummy_TypeSpawn);
	if (xType == 1.0f)
	{
		qc::monster_enforcer ();
		return;
	}
	if (xType == 2.0f)
	{
		qc::monster_knight ();
		return;
	}
	if (xType == 3.0f)
	{
		qc::monster_hell_knight ();
		return;
	}
	if (xType == 4.0f)
	{
		qc::monster_ogre (game::self ());
		return;
	}
	if (xType == 5.0f)
	{
		qc::monster_demon1 (game::self ());
		return;
	}
	if (xType == 6.0f)
	{
		qc::monster_shambler (game::self ());
		return;
	}
	if (xType == 7.0f)
	{
		qc::monster_zombie ();
		return;
	}
	if (xType == 8.0f)
	{
		qc::monster_shalrath (game::self ());
		return;
	}
	if (xType == 9.0f)
	{
		qc::monster_wizard (game::self ());
		return;
	}
	if (xType == 10.0f)
	{
		qc::monster_dog (game::self ());
		return;
	}
	if (xType == 11.0f)
	{
		qc::monster_tarbaby (game::self ());
		return;
	}
	if (xType == 12.0f)
	{
		qc::monster_fish (game::self ());
		return;
	}
	if (xType == 13.0f)
	{
		qc::monster_gremlin (game::self ());
		return;
	}
	if (xType == 14.0f)
	{
		qc::monster_scourge (game::self ());
		return;
	}
	if (xType == 15.0f)
	{
		qc::monster_mummy (game::self ());
		return;
	}
	if (xType == 16.0f)
	{
		qc::monster_wrath (game::self ());
		return;
	}
	if (xType == 17.0f)
	{
		qc::monster_super_wrath (game::self ());
		return;
	}
	if (xType == 18.0f)
	{
		qc::monster_eel (game::self ());
		return;
	}
	if (xType == 19.0f)
	{
		qc::monster_ogre_rocket (game::self ());
		return;
	}
	if (xType == 20.0f)
	{
		qc::monster_demodog (game::self ());
		return;
	}
	if (xType == 21.0f)
	{
		qc::monster_ranged_knight (game::self ());
		return;
	}
	if (xType == 30.0f)
	{
		qc::monster_orb (game::self ());
		return;
	}
	if (xType == 31.0f)
	{
		qc::monster_slime (game::self ());
		return;
	}
	if (xType == 32.0f)
	{
		qc::monster_lava_man_mg3 (game::self ());
		return;
	}
	if (xType == 33.0f)
	{
		qc::monster_super_shambler (game::self ());
		return;
	}
	// (killed, she ends nothing)
	if (xType == 50.0f)
	{
		qc::monster_oldone_new (game::self ());
		game::self ().set (&qfields::mg3_shub_free, 1.0f);
		return;
	}
	if (xType == 51.0f)
	{
		qc::monster_shub_eye (game::self ());
		return;
	}
	// (risen)
	if (xType == 40.0f)
	{
		qc::monster_boss_final (game::self ());
		if (QCPP_SEQ (E (G->self)->classname, QS ("monster_boss")))
		{
			qc::MG3_Chthon_Body (game::self ());
		}
		return;
	}
	qc::monster_army ();
}

// vr_dummy_types.qc:253
float VR_Dummy_Make (float xType)
{
	QCPP_FN (VR_Dummy_Make);
	qc::VR_Dummy_Type (xType);
	game::self ().set (&qfields::classname, G->vr_dt_class);
	game::self ().set (&qfields::spawnflags, 0.0f);
	float total = G->total_monsters;
	float gremlins = G->NumGremlins;
	float dm = G->deathmatch;
	G->deathmatch = 0.0f;
	// (never an armed humanoid's replacement: vr_armedrepl.qc)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_Dummy_TypeSpawn (xType);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->deathmatch = dm;
	G->total_monsters = total;
	G->NumGremlins = gremlins;
	// (an ogre made a boss at random)
	game::self ().set (&qfields::spawnflags, 0.0f);
	// (its get-up's end: VR_Knockdown_Step)
	game::self ().set (&qfields::vr_dummy_th_run, E (G->self)->th_run);
	game::self ().set (&qfields::th_stand, E (G->world)->th_stand);
	game::self ().set (&qfields::th_walk, E (G->world)->th_walk);
	game::self ().set (&qfields::th_run, E (G->world)->th_run);
	game::self ().set (&qfields::th_missile, E (G->world)->th_missile);
	game::self ().set (&qfields::th_melee, E (G->world)->th_melee);
	game::self ().set (&qfields::th_vrshove, E (G->world)->th_vrshove);
	game::self ().set (&qfields::use, E (G->world)->use);
	// (a removed entity's model is cleared)
	return QCPP_SNE (E (G->self)->model, QS (""));
}

// vr_dummy_types.qc:288
float VR_Dummy_Available (float xType)
{
	QCPP_FN (VR_Dummy_Available);
	float ternary, ternary_77504, ternary_77508, ternary_77509;
	if ((xType < 1.0f) || (xType >= qk::VR_DUMMY_TYPES))
	{
		return xType == 0.0f;
	}
	// (0, 1, 2: which pair of floats holds its bit, 24 to a float)
	float pair = qbi::floor (xType / 24.0f);
	float bit = bi::pow (2.0f, xType - (pair * 24.0f));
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
	float tried = ternary;
	if (!QI ((float)((int)tried & (int)bit)))
	{
		if (pair == 2.0f)
		{
			G->vr_dummy_tried3 = (float)((int)G->vr_dummy_tried3 | (int)bit);
		}
		else if (pair == 1.0f)
		{
			G->vr_dummy_tried2 = (float)((int)G->vr_dummy_tried2 | (int)bit);
		}
		else
		{
			G->vr_dummy_tried = (float)((int)G->vr_dummy_tried | (int)bit);
		}
		int oldSelf = G->self.ofs ();
		G->self = game::Ent (bi::spawn ().ofs ());
		int probe = G->self.ofs ();
		if (qc::VR_Dummy_Make (xType) != 0.0f)
		{
			if (pair == 2.0f)
			{
				G->vr_dummy_available3 = (float)((int)G->vr_dummy_available3 | (int)bit);
			}
			else if (pair == 1.0f)
			{
				G->vr_dummy_available2 = (float)((int)G->vr_dummy_available2 | (int)bit);
			}
			else
			{
				G->vr_dummy_available = (float)((int)G->vr_dummy_available | (int)bit);
			}
			bi::remove (Ent (probe));
		}
		G->self = game::Ent (oldSelf);
	}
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
	float available = ternary_77508;
	return (float)((int)available & (int)bit) != 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
