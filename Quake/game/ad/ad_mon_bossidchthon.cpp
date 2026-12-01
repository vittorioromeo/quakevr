// ad_mon_bossidchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossidchthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossidchthon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_func.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossidchthon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int target = 90;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_idchthon_tracking = 18526;
constexpr int ad_idchthon_idle1 = 18527;
constexpr int ad_idchthon_idle2 = 18528;
constexpr int ad_idchthon_idle3 = 18529;
constexpr int ad_idchthon_idle4 = 18530;
constexpr int ad_idchthon_idle5 = 18531;
constexpr int ad_idchthon_idle6 = 18532;
constexpr int ad_idchthon_idle7 = 18533;
constexpr int ad_idchthon_idle8 = 18534;
constexpr int ad_idchthon_idle9 = 18535;
constexpr int ad_idchthon_idle10 = 18536;
constexpr int ad_idchthon_idle11 = 18537;
constexpr int ad_idchthon_idle12 = 18538;
constexpr int ad_idchthon_idle13 = 18539;
constexpr int ad_idchthon_idle14 = 18540;
constexpr int ad_idchthon_idle15 = 18541;
constexpr int ad_idchthon_idle16 = 18542;
constexpr int ad_idchthon_idle17 = 18543;
constexpr int ad_idchthon_idle18 = 18544;
constexpr int ad_idchthon_idle19 = 18545;
constexpr int ad_idchthon_idle20 = 18546;
constexpr int ad_idchthon_idle21 = 18547;
constexpr int ad_idchthon_idle22 = 18548;
constexpr int ad_idchthon_idle23 = 18549;
constexpr int ad_idchthon_idle24 = 18550;
constexpr int ad_idchthon_idle25 = 18551;
constexpr int ad_idchthon_idle26 = 18552;
constexpr int ad_idchthon_idle27 = 18553;
constexpr int ad_idchthon_idle28 = 18554;
constexpr int ad_idchthon_idle29 = 18555;
constexpr int ad_idchthon_idle30 = 18556;
constexpr int ad_idchthon_idle31 = 18557;
constexpr int ad_idchthon_missile = 18558;
constexpr int ad_idchthon_face = 18559;
constexpr int ad_idchthon_missile1 = 18560;
constexpr int ad_idchthon_missile2 = 18561;
constexpr int ad_idchthon_missile3 = 18562;
constexpr int ad_idchthon_missile4 = 18563;
constexpr int ad_idchthon_missile5 = 18564;
constexpr int ad_idchthon_missile6 = 18565;
constexpr int ad_idchthon_missile7 = 18566;
constexpr int ad_idchthon_missile8 = 18567;
constexpr int ad_idchthon_missile9 = 18568;
constexpr int ad_idchthon_missile10 = 18569;
constexpr int ad_idchthon_missile11 = 18570;
constexpr int ad_idchthon_missile12 = 18571;
constexpr int ad_idchthon_missile13 = 18572;
constexpr int ad_idchthon_missile14 = 18573;
constexpr int ad_idchthon_missile15 = 18574;
constexpr int ad_idchthon_missile16 = 18575;
constexpr int ad_idchthon_missile17 = 18576;
constexpr int ad_idchthon_missile18 = 18577;
constexpr int ad_idchthon_missile19 = 18578;
constexpr int ad_idchthon_missile20 = 18579;
constexpr int ad_idchthon_missile21 = 18580;
constexpr int ad_idchthon_missile22 = 18581;
constexpr int ad_idchthon_missile23 = 18582;
constexpr int ad_idchthon_rise1 = 18583;
constexpr int ad_idchthon_rise2 = 18584;
constexpr int ad_idchthon_rise3 = 18585;
constexpr int ad_idchthon_rise4 = 18586;
constexpr int ad_idchthon_rise5 = 18587;
constexpr int ad_idchthon_rise6 = 18588;
constexpr int ad_idchthon_rise7 = 18589;
constexpr int ad_idchthon_rise8 = 18590;
constexpr int ad_idchthon_rise9 = 18591;
constexpr int ad_idchthon_rise10 = 18592;
constexpr int ad_idchthon_rise11 = 18593;
constexpr int ad_idchthon_rise12 = 18594;
constexpr int ad_idchthon_rise13 = 18595;
constexpr int ad_idchthon_rise14 = 18596;
constexpr int ad_idchthon_rise15 = 18597;
constexpr int ad_idchthon_rise16 = 18598;
constexpr int ad_idchthon_rise17 = 18599;
constexpr int ad_idchthon_awake = 18600;
constexpr int ad_idchthon_shocka1 = 18601;
constexpr int ad_idchthon_shocka2 = 18602;
constexpr int ad_idchthon_shocka3 = 18603;
constexpr int ad_idchthon_shocka4 = 18604;
constexpr int ad_idchthon_shocka5 = 18605;
constexpr int ad_idchthon_shocka6 = 18606;
constexpr int ad_idchthon_shocka7 = 18607;
constexpr int ad_idchthon_shocka8 = 18608;
constexpr int ad_idchthon_shocka9 = 18609;
constexpr int ad_idchthon_shocka10 = 18610;
constexpr int ad_idchthon_shockb1 = 18611;
constexpr int ad_idchthon_shockb2 = 18612;
constexpr int ad_idchthon_shockb3 = 18613;
constexpr int ad_idchthon_shockb4 = 18614;
constexpr int ad_idchthon_shockb5 = 18615;
constexpr int ad_idchthon_shockb6 = 18616;
constexpr int ad_idchthon_shockb7 = 18617;
constexpr int ad_idchthon_shockb8 = 18618;
constexpr int ad_idchthon_shockb9 = 18619;
constexpr int ad_idchthon_shockb10 = 18620;
constexpr int ad_idchthon_shockc1 = 18621;
constexpr int ad_idchthon_shockc2 = 18622;
constexpr int ad_idchthon_shockc3 = 18623;
constexpr int ad_idchthon_shockc4 = 18624;
constexpr int ad_idchthon_shockc5 = 18625;
constexpr int ad_idchthon_shockc6 = 18626;
constexpr int ad_idchthon_shockc7 = 18627;
constexpr int ad_idchthon_shockc8 = 18628;
constexpr int ad_idchthon_shockc9 = 18629;
constexpr int ad_idchthon_shockc10 = 18630;
constexpr int ad_lightning_fire = 18631;
constexpr int ad_lightning_use = 18632;
constexpr int ad_idchthon_death1 = 18633;
constexpr int ad_idchthon_death2 = 18634;
constexpr int ad_idchthon_death3 = 18635;
constexpr int ad_idchthon_death4 = 18636;
constexpr int ad_idchthon_death5 = 18637;
constexpr int ad_idchthon_death6 = 18638;
constexpr int ad_idchthon_death7 = 18639;
constexpr int ad_idchthon_death8 = 18640;
constexpr int ad_idchthon_death9 = 18641;
constexpr int ad_idchthon_death10 = 18642;
constexpr int ad_monster_boss = 18643;
constexpr int ad_event_lightning = 18644;
constexpr int ad_teleporttrain_target = 18645;
constexpr int ad_teleporttrain_next = 18646;
constexpr int ad_misc_teleporttrain = 18647;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chthon_attack1_wav {69985}; // "chthon/attack1.wav"
constexpr game::StrImm chthon_death1_wav {69990}; // "chthon/death1.wav"
constexpr game::StrImm chthon_lavasplash_wav {69986}; // "chthon/lavasplash.wav"
constexpr game::StrImm chthon_pain1_wav {69989}; // "chthon/pain1.wav"
constexpr game::StrImm chthon_sight1_wav {69991}; // "chthon/sight1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missing_lightning_targets_nl {69987}; // "........ missing lightning targets\n"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_mon_bosschthon_mdl {69988}; // "progs/mon_bosschthon.mdl"
constexpr game::StrImm progs_teleport_mdl {56773}; // "progs/teleport.mdl"
constexpr game::StrImm tr_bosschthon {69998}; // "TR_BOSSCHTHON"
constexpr game::StrImm was_blown_apart_by_chthon_nl {69999}; // " was blown apart by Chthon\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossidchthon.qc:36
void ad_idchthon_tracking ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_tracking);
	// if (!self.enemy) {
	if (!E (G->self)->enemy)
	{
		// self.enemy = find(world, classname, "player");
		game::self ().set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
		// if (!self.enemy) self.enemy = world;
		if (!E (G->self)->enemy)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E (E (G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	// if (self.enemy) self.ad_th_missile();
	if (E (G->self)->enemy)
	{
		QCALLD (E (G->self)->ad_th_missile);
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:54
void ad_idchthon_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle1);
	// void() ad_idchthon_idle1 =[ $walk1, ad_idchthon_idle2 ] {ad_idchthon_tracking();};
	game::self ().state (17.0f, G->ad_idchthon_idle2);
	qc::ad_idchthon_tracking ();
}

// ad/ad_mon_bossidchthon.qc:55
void ad_idchthon_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle2);
	// void() ad_idchthon_idle2 =[ $walk2, ad_idchthon_idle3 ] {};
	game::self ().state (18.0f, G->ad_idchthon_idle3);
}

// ad/ad_mon_bossidchthon.qc:56
void ad_idchthon_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle3);
	// void() ad_idchthon_idle3 =[ $walk3, ad_idchthon_idle4 ] {};
	game::self ().state (19.0f, G->ad_idchthon_idle4);
}

// ad/ad_mon_bossidchthon.qc:57
void ad_idchthon_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle4);
	// void() ad_idchthon_idle4 =[ $walk4, ad_idchthon_idle5 ] {};
	game::self ().state (20.0f, G->ad_idchthon_idle5);
}

// ad/ad_mon_bossidchthon.qc:58
void ad_idchthon_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle5);
	// void() ad_idchthon_idle5 =[ $walk5, ad_idchthon_idle6 ] {};
	game::self ().state (21.0f, G->ad_idchthon_idle6);
}

// ad/ad_mon_bossidchthon.qc:59
void ad_idchthon_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle6);
	// void() ad_idchthon_idle6 =[ $walk6, ad_idchthon_idle7 ] {};
	game::self ().state (22.0f, G->ad_idchthon_idle7);
}

// ad/ad_mon_bossidchthon.qc:60
void ad_idchthon_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle7);
	// void() ad_idchthon_idle7 =[ $walk7, ad_idchthon_idle8 ] {};
	game::self ().state (23.0f, G->ad_idchthon_idle8);
}

// ad/ad_mon_bossidchthon.qc:61
void ad_idchthon_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle8);
	// void() ad_idchthon_idle8 =[ $walk8, ad_idchthon_idle9 ] {};
	game::self ().state (24.0f, G->ad_idchthon_idle9);
}

// ad/ad_mon_bossidchthon.qc:62
void ad_idchthon_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle9);
	// void() ad_idchthon_idle9 =[ $walk9, ad_idchthon_idle10 ] {};
	game::self ().state (25.0f, G->ad_idchthon_idle10);
}

// ad/ad_mon_bossidchthon.qc:63
void ad_idchthon_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle10);
	// void() ad_idchthon_idle10 =[ $walk10, ad_idchthon_idle11 ] {ad_idchthon_tracking();};
	game::self ().state (26.0f, G->ad_idchthon_idle11);
	qc::ad_idchthon_tracking ();
}

// ad/ad_mon_bossidchthon.qc:64
void ad_idchthon_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle11);
	// void() ad_idchthon_idle11 =[ $walk11, ad_idchthon_idle12 ] {};
	game::self ().state (27.0f, G->ad_idchthon_idle12);
}

// ad/ad_mon_bossidchthon.qc:65
void ad_idchthon_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle12);
	// void() ad_idchthon_idle12 =[ $walk12, ad_idchthon_idle13 ] {};
	game::self ().state (28.0f, G->ad_idchthon_idle13);
}

// ad/ad_mon_bossidchthon.qc:66
void ad_idchthon_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle13);
	// void() ad_idchthon_idle13 =[ $walk13, ad_idchthon_idle14 ] {};
	game::self ().state (29.0f, G->ad_idchthon_idle14);
}

// ad/ad_mon_bossidchthon.qc:67
void ad_idchthon_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle14);
	// void() ad_idchthon_idle14 =[ $walk14, ad_idchthon_idle15 ] {};
	game::self ().state (30.0f, G->ad_idchthon_idle15);
}

// ad/ad_mon_bossidchthon.qc:68
void ad_idchthon_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle15);
	// void() ad_idchthon_idle15 =[ $walk15, ad_idchthon_idle16 ] {};
	game::self ().state (31.0f, G->ad_idchthon_idle16);
}

// ad/ad_mon_bossidchthon.qc:69
void ad_idchthon_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle16);
	// void() ad_idchthon_idle16 =[ $walk16, ad_idchthon_idle17 ] {};
	game::self ().state (32.0f, G->ad_idchthon_idle17);
}

// ad/ad_mon_bossidchthon.qc:70
void ad_idchthon_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle17);
	// void() ad_idchthon_idle17 =[ $walk17, ad_idchthon_idle18 ] {};
	game::self ().state (33.0f, G->ad_idchthon_idle18);
}

// ad/ad_mon_bossidchthon.qc:71
void ad_idchthon_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle18);
	// void() ad_idchthon_idle18 =[ $walk18, ad_idchthon_idle19 ] {};
	game::self ().state (34.0f, G->ad_idchthon_idle19);
}

// ad/ad_mon_bossidchthon.qc:72
void ad_idchthon_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle19);
	// void() ad_idchthon_idle19 =[ $walk19, ad_idchthon_idle20 ] {};
	game::self ().state (35.0f, G->ad_idchthon_idle20);
}

// ad/ad_mon_bossidchthon.qc:73
void ad_idchthon_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle20);
	// void() ad_idchthon_idle20 =[ $walk20, ad_idchthon_idle21 ] {};
	game::self ().state (36.0f, G->ad_idchthon_idle21);
}

// ad/ad_mon_bossidchthon.qc:74
void ad_idchthon_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle21);
	// void() ad_idchthon_idle21 =[ $walk21, ad_idchthon_idle22 ] {ad_idchthon_tracking();};
	game::self ().state (37.0f, G->ad_idchthon_idle22);
	qc::ad_idchthon_tracking ();
}

// ad/ad_mon_bossidchthon.qc:75
void ad_idchthon_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle22);
	// void() ad_idchthon_idle22 =[ $walk22, ad_idchthon_idle23 ] {};
	game::self ().state (38.0f, G->ad_idchthon_idle23);
}

// ad/ad_mon_bossidchthon.qc:76
void ad_idchthon_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle23);
	// void() ad_idchthon_idle23 =[ $walk23, ad_idchthon_idle24 ] {};
	game::self ().state (39.0f, G->ad_idchthon_idle24);
}

// ad/ad_mon_bossidchthon.qc:77
void ad_idchthon_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle24);
	// void() ad_idchthon_idle24 =[ $walk24, ad_idchthon_idle25 ] {};
	game::self ().state (40.0f, G->ad_idchthon_idle25);
}

// ad/ad_mon_bossidchthon.qc:78
void ad_idchthon_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle25);
	// void() ad_idchthon_idle25 =[ $walk25, ad_idchthon_idle26 ] {};
	game::self ().state (41.0f, G->ad_idchthon_idle26);
}

// ad/ad_mon_bossidchthon.qc:79
void ad_idchthon_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle26);
	// void() ad_idchthon_idle26 =[ $walk26, ad_idchthon_idle27 ] {};
	game::self ().state (42.0f, G->ad_idchthon_idle27);
}

// ad/ad_mon_bossidchthon.qc:80
void ad_idchthon_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle27);
	// void() ad_idchthon_idle27 =[ $walk27, ad_idchthon_idle28 ] {};
	game::self ().state (43.0f, G->ad_idchthon_idle28);
}

// ad/ad_mon_bossidchthon.qc:81
void ad_idchthon_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle28);
	// void() ad_idchthon_idle28 =[ $walk28, ad_idchthon_idle29 ] {};
	game::self ().state (44.0f, G->ad_idchthon_idle29);
}

// ad/ad_mon_bossidchthon.qc:82
void ad_idchthon_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle29);
	// void() ad_idchthon_idle29 =[ $walk29, ad_idchthon_idle30 ] {};
	game::self ().state (45.0f, G->ad_idchthon_idle30);
}

// ad/ad_mon_bossidchthon.qc:83
void ad_idchthon_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle30);
	// void() ad_idchthon_idle30 =[ $walk30, ad_idchthon_idle31 ] {};
	game::self ().state (46.0f, G->ad_idchthon_idle31);
}

// ad/ad_mon_bossidchthon.qc:84
void ad_idchthon_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle31);
	// void() ad_idchthon_idle31 =[ $walk31, ad_idchthon_idle1 ] {ad_idchthon_tracking();};
	game::self ().state (47.0f, G->ad_idchthon_idle1);
	qc::ad_idchthon_tracking ();
}

// ad/ad_mon_bossidchthon.qc:88
void ad_idchthon_missile (glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile);
	float ad_projlen;
	int t2 = I (86474); // (read before written on a path: the VM's slot)
	int t1;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy || self.enemy.health < 1 ||
	t1 = QI (QCPP_ENOT (E (G->self)->enemy));
	if (!t1)
	{
		t2 = QI (E (E (G->self)->enemy)->health < 1.0f);
	}
	t1 = QI (QF (t1) || QF (t2));
	// ad_intermission_running > 0 || ad_cinematic_running > 0) {
	t1 = QI (QF (t1) || (G->ad_intermission_running > 0.0f));
	if (QF (t1) || (G->ad_cinematic_running > 0.0f))
	{
		// self.ad_th_stand();
		QCALLD (E (G->self)->ad_th_stand);
		// return;
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::chthon_attack1_wav, 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = bi::vectoangles (E (E (G->self)->enemy)->origin - E (G->self)->origin);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + ad_orgofs_x*v_forward + ad_orgofs_y*v_right + ad_orgofs_z*'0 0 1';
	v0 = E (G->self)->origin + (ad_orgofs.x * G->v_forward);
	v0 = v0 + (ad_orgofs.y * G->v_right);
	ad_org = v0 + (ad_orgofs.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// self.ad_attack_speed = 300;
	game::self ().set (&qfields::ad_attack_speed, 300.0f);
	// if (ad_skill > ad_SKILL_NORMAL) {
	if (G->ad_skill > G->TRUE_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen (E (E (G->self)->enemy)->origin - ad_org) / E (G->self)->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E (E (G->self)->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E (E (G->self)->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E (E (G->self)->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize (ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_LAVA, self.ad_attack_speed);
	qc::ad_Launch_Missile (game::self (), ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_LAVA, E (G->self)->ad_attack_speed);
	// };
}

// ad/ad_mon_bossidchthon.qc:129
void ad_idchthon_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_face);
	// if (!self.enemy) {
	if (!self->enemy)
	{
		// self.enemy = find(world, classname, "player");
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
		// if (!self.enemy) self.enemy = world;
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E (self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E (self->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	// if (self.enemy) ad_ai_face();
	if (self->enemy)
	{
		qc::ad_ai_face (self);
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:147
void ad_idchthon_missile1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile1);
	// void() ad_idchthon_missile1 =[ $attack1, ad_idchthon_missile2 ] {ad_idchthon_face();};
	self.state (57.0f, G->ad_idchthon_missile2);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:148
void ad_idchthon_missile2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile2);
	// void() ad_idchthon_missile2 =[ $attack2, ad_idchthon_missile3 ] {ad_idchthon_face();};
	self.state (58.0f, G->ad_idchthon_missile3);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:149
void ad_idchthon_missile3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile3);
	// void() ad_idchthon_missile3 =[ $attack3, ad_idchthon_missile4 ] {ad_idchthon_face();};
	self.state (59.0f, G->ad_idchthon_missile4);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:150
void ad_idchthon_missile4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile4);
	// void() ad_idchthon_missile4 =[ $attack4, ad_idchthon_missile5 ] {ad_idchthon_face();};
	self.state (60.0f, G->ad_idchthon_missile5);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:151
void ad_idchthon_missile5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile5);
	// void() ad_idchthon_missile5 =[ $attack5, ad_idchthon_missile6 ] {ad_idchthon_face();};
	self.state (61.0f, G->ad_idchthon_missile6);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:152
void ad_idchthon_missile6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile6);
	// void() ad_idchthon_missile6 =[ $attack6, ad_idchthon_missile7 ] {ad_idchthon_face();};
	self.state (62.0f, G->ad_idchthon_missile7);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:153
void ad_idchthon_missile7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile7);
	// void() ad_idchthon_missile7 =[ $attack7, ad_idchthon_missile8 ] {ad_idchthon_face();};
	self.state (63.0f, G->ad_idchthon_missile8);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:154
void ad_idchthon_missile8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile8);
	// void() ad_idchthon_missile8 =[ $attack8, ad_idchthon_missile9 ] {ad_idchthon_face();};
	self.state (64.0f, G->ad_idchthon_missile9);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:155
void ad_idchthon_missile9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile9);
	// void() ad_idchthon_missile9 =[ $attack9, ad_idchthon_missile10 ] {ad_idchthon_missile('100 100 200');};
	game::self ().state (65.0f, G->ad_idchthon_missile10);
	qc::ad_idchthon_missile (glm::vec3 (100.0f, 100.0f, 200.0f));
}

// ad/ad_mon_bossidchthon.qc:156
void ad_idchthon_missile10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile10);
	// void() ad_idchthon_missile10 =[ $attack10, ad_idchthon_missile11 ] {ad_idchthon_face();};
	self.state (66.0f, G->ad_idchthon_missile11);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:157
void ad_idchthon_missile11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile11);
	// void() ad_idchthon_missile11 =[ $attack11, ad_idchthon_missile12 ] {ad_idchthon_face();};
	self.state (67.0f, G->ad_idchthon_missile12);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:158
void ad_idchthon_missile12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile12);
	// void() ad_idchthon_missile12 =[ $attack12, ad_idchthon_missile13 ] {ad_idchthon_face();};
	self.state (68.0f, G->ad_idchthon_missile13);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:159
void ad_idchthon_missile13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile13);
	// void() ad_idchthon_missile13 =[ $attack13, ad_idchthon_missile14 ] {ad_idchthon_face();};
	self.state (69.0f, G->ad_idchthon_missile14);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:160
void ad_idchthon_missile14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile14);
	// void() ad_idchthon_missile14 =[ $attack14, ad_idchthon_missile15 ] {ad_idchthon_face();};
	self.state (70.0f, G->ad_idchthon_missile15);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:161
void ad_idchthon_missile15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile15);
	// void() ad_idchthon_missile15 =[ $attack15, ad_idchthon_missile16 ] {ad_idchthon_face();};
	self.state (71.0f, G->ad_idchthon_missile16);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:162
void ad_idchthon_missile16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile16);
	// void() ad_idchthon_missile16 =[ $attack16, ad_idchthon_missile17 ] {ad_idchthon_face();};
	self.state (72.0f, G->ad_idchthon_missile17);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:163
void ad_idchthon_missile17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile17);
	// void() ad_idchthon_missile17 =[ $attack17, ad_idchthon_missile18 ] {ad_idchthon_face();};
	self.state (73.0f, G->ad_idchthon_missile18);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:164
void ad_idchthon_missile18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile18);
	// void() ad_idchthon_missile18 =[ $attack18, ad_idchthon_missile19 ] {ad_idchthon_face();};
	self.state (74.0f, G->ad_idchthon_missile19);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:165
void ad_idchthon_missile19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile19);
	// void() ad_idchthon_missile19 =[ $attack19, ad_idchthon_missile20 ] {ad_idchthon_face();};
	self.state (75.0f, G->ad_idchthon_missile20);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:166
void ad_idchthon_missile20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile20);
	// void() ad_idchthon_missile20 =[ $attack20, ad_idchthon_missile21 ] {ad_idchthon_missile('100 -100 200');};
	game::self ().state (76.0f, G->ad_idchthon_missile21);
	qc::ad_idchthon_missile (glm::vec3 (100.0f, -100.0f, 200.0f));
}

// ad/ad_mon_bossidchthon.qc:167
void ad_idchthon_missile21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile21);
	// void() ad_idchthon_missile21 =[ $attack21, ad_idchthon_missile22 ] {ad_idchthon_face();};
	self.state (77.0f, G->ad_idchthon_missile22);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:168
void ad_idchthon_missile22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile22);
	// void() ad_idchthon_missile22 =[ $attack22, ad_idchthon_missile23 ] {ad_idchthon_face();};
	self.state (78.0f, G->ad_idchthon_missile23);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:169
void ad_idchthon_missile23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile23);
	// void() ad_idchthon_missile23 =[ $attack23, ad_idchthon_missile1 ] {ad_idchthon_face();};
	self.state (79.0f, G->ad_idchthon_missile1);
	qc::ad_idchthon_face (self);
}

// ad/ad_mon_bossidchthon.qc:172
void ad_idchthon_rise1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise1);
	// void() ad_idchthon_rise1 =[ $rise1, ad_idchthon_rise2 ] {};
	game::self ().state (0.0f, G->ad_idchthon_rise2);
}

// ad/ad_mon_bossidchthon.qc:173
void ad_idchthon_rise2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise2);
	// void() ad_idchthon_rise2 =[ $rise2, ad_idchthon_rise3 ] {
	self.state (1.0f, G->ad_idchthon_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (600736, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:175
void ad_idchthon_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise3);
	// void() ad_idchthon_rise3 =[ $rise3, ad_idchthon_rise4 ] {};
	game::self ().state (2.0f, G->ad_idchthon_rise4);
}

// ad/ad_mon_bossidchthon.qc:176
void ad_idchthon_rise4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise4);
	// void() ad_idchthon_rise4 =[ $rise4, ad_idchthon_rise5 ] {ad_ai_face();};
	self.state (3.0f, G->ad_idchthon_rise5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:177
void ad_idchthon_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise5);
	// void() ad_idchthon_rise5 =[ $rise5, ad_idchthon_rise6 ] {};
	game::self ().state (4.0f, G->ad_idchthon_rise6);
}

// ad/ad_mon_bossidchthon.qc:178
void ad_idchthon_rise6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise6);
	// void() ad_idchthon_rise6 =[ $rise6, ad_idchthon_rise7 ] {ad_ai_face();};
	self.state (5.0f, G->ad_idchthon_rise7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:179
void ad_idchthon_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise7);
	// void() ad_idchthon_rise7 =[ $rise7, ad_idchthon_rise8 ] {};
	game::self ().state (6.0f, G->ad_idchthon_rise8);
}

// ad/ad_mon_bossidchthon.qc:180
void ad_idchthon_rise8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise8);
	// void() ad_idchthon_rise8 =[ $rise8, ad_idchthon_rise9 ] {ad_ai_face();};
	self.state (7.0f, G->ad_idchthon_rise9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:181
void ad_idchthon_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise9);
	// void() ad_idchthon_rise9 =[ $rise9, ad_idchthon_rise10 ] {};
	game::self ().state (8.0f, G->ad_idchthon_rise10);
}

// ad/ad_mon_bossidchthon.qc:182
void ad_idchthon_rise10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise10);
	// void() ad_idchthon_rise10 =[ $rise10, ad_idchthon_rise11 ] {ad_ai_face();};
	self.state (9.0f, G->ad_idchthon_rise11);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:183
void ad_idchthon_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise11);
	// void() ad_idchthon_rise11 =[ $rise11, ad_idchthon_rise12 ] {};
	game::self ().state (10.0f, G->ad_idchthon_rise12);
}

// ad/ad_mon_bossidchthon.qc:184
void ad_idchthon_rise12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise12);
	// void() ad_idchthon_rise12 =[ $rise12, ad_idchthon_rise13 ] {ad_ai_face();};
	self.state (11.0f, G->ad_idchthon_rise13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:185
void ad_idchthon_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise13);
	// void() ad_idchthon_rise13 =[ $rise13, ad_idchthon_rise14 ] {};
	game::self ().state (12.0f, G->ad_idchthon_rise14);
}

// ad/ad_mon_bossidchthon.qc:186
void ad_idchthon_rise14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise14);
	// void() ad_idchthon_rise14 =[ $rise14, ad_idchthon_rise15 ] {ad_ai_face();};
	self.state (13.0f, G->ad_idchthon_rise15);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:187
void ad_idchthon_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise15);
	// void() ad_idchthon_rise15 =[ $rise15, ad_idchthon_rise16 ] {};
	game::self ().state (14.0f, G->ad_idchthon_rise16);
}

// ad/ad_mon_bossidchthon.qc:188
void ad_idchthon_rise16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise16);
	// void() ad_idchthon_rise16 =[ $rise16, ad_idchthon_rise17 ] {ad_ai_face();};
	self.state (15.0f, G->ad_idchthon_rise17);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossidchthon.qc:189
void ad_idchthon_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise17);
	// void() ad_idchthon_rise17 =[ $rise17, ad_idchthon_missile1 ] {};
	game::self ().state (16.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:193
void ad_idchthon_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_awake);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// if (ad_skill == ad_SKILL_EASY) self.health = 1;
	if (G->ad_skill == G->cVR_OffHand)
	{
		self.set (&qfields::health, 1.0f);
		// else self.health = 3;
	}
	else
	{
		self.set (&qfields::health, 3.0f);
		// self.enemy = ad_activator;
	}
	self.set (&qfields::enemy, G->ad_activator);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
	if (G->ad_ext_dppart != 0.0f)
	{
		self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (self->ad_dpp_name));
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte (G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (G->cVR_OffHand, self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (G->cVR_OffHand, self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (G->cVR_OffHand, self->origin.z);
	// sound (self, ad_CHAN_WEAPON, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::chthon_lavasplash_wav, 1.0f, G->TRUE_);
	// ad_idchthon_rise1 ();
	qc::ad_idchthon_rise1 ();
	// };
}

// ad/ad_mon_bossidchthon.qc:221
void ad_idchthon_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka1);
	// void() ad_idchthon_shocka1 =[ $shocka1, ad_idchthon_shocka2 ] {};
	game::self ().state (80.0f, G->ad_idchthon_shocka2);
}

// ad/ad_mon_bossidchthon.qc:222
void ad_idchthon_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka2);
	// void() ad_idchthon_shocka2 =[ $shocka2, ad_idchthon_shocka3 ] {};
	game::self ().state (81.0f, G->ad_idchthon_shocka3);
}

// ad/ad_mon_bossidchthon.qc:223
void ad_idchthon_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka3);
	// void() ad_idchthon_shocka3 =[ $shocka3, ad_idchthon_shocka4 ] {};
	game::self ().state (82.0f, G->ad_idchthon_shocka4);
}

// ad/ad_mon_bossidchthon.qc:224
void ad_idchthon_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka4);
	// void() ad_idchthon_shocka4 =[ $shocka4, ad_idchthon_shocka5 ] {};
	game::self ().state (83.0f, G->ad_idchthon_shocka5);
}

// ad/ad_mon_bossidchthon.qc:225
void ad_idchthon_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka5);
	// void() ad_idchthon_shocka5 =[ $shocka5, ad_idchthon_shocka6 ] {};
	game::self ().state (84.0f, G->ad_idchthon_shocka6);
}

// ad/ad_mon_bossidchthon.qc:226
void ad_idchthon_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka6);
	// void() ad_idchthon_shocka6 =[ $shocka6, ad_idchthon_shocka7 ] {};
	game::self ().state (85.0f, G->ad_idchthon_shocka7);
}

// ad/ad_mon_bossidchthon.qc:227
void ad_idchthon_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka7);
	// void() ad_idchthon_shocka7 =[ $shocka7, ad_idchthon_shocka8 ] {};
	game::self ().state (86.0f, G->ad_idchthon_shocka8);
}

// ad/ad_mon_bossidchthon.qc:228
void ad_idchthon_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka8);
	// void() ad_idchthon_shocka8 =[ $shocka8, ad_idchthon_shocka9 ] {};
	game::self ().state (87.0f, G->ad_idchthon_shocka9);
}

// ad/ad_mon_bossidchthon.qc:229
void ad_idchthon_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka9);
	// void() ad_idchthon_shocka9 =[ $shocka9, ad_idchthon_shocka10 ] {};
	game::self ().state (88.0f, G->ad_idchthon_shocka10);
}

// ad/ad_mon_bossidchthon.qc:230
void ad_idchthon_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka10);
	// void() ad_idchthon_shocka10 =[ $shocka10, ad_idchthon_missile1 ] {};
	game::self ().state (89.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:233
void ad_idchthon_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb1);
	// void() ad_idchthon_shockb1 =[ $shockb1, ad_idchthon_shockb2 ] {};
	game::self ().state (90.0f, G->ad_idchthon_shockb2);
}

// ad/ad_mon_bossidchthon.qc:234
void ad_idchthon_shockb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb2);
	// void() ad_idchthon_shockb2 =[ $shockb2, ad_idchthon_shockb3 ] {};
	game::self ().state (91.0f, G->ad_idchthon_shockb3);
}

// ad/ad_mon_bossidchthon.qc:235
void ad_idchthon_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb3);
	// void() ad_idchthon_shockb3 =[ $shockb3, ad_idchthon_shockb4 ] {};
	game::self ().state (92.0f, G->ad_idchthon_shockb4);
}

// ad/ad_mon_bossidchthon.qc:236
void ad_idchthon_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb4);
	// void() ad_idchthon_shockb4 =[ $shockb4, ad_idchthon_shockb5 ] {};
	game::self ().state (93.0f, G->ad_idchthon_shockb5);
}

// ad/ad_mon_bossidchthon.qc:237
void ad_idchthon_shockb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb5);
	// void() ad_idchthon_shockb5 =[ $shockb5, ad_idchthon_shockb6 ] {};
	game::self ().state (94.0f, G->ad_idchthon_shockb6);
}

// ad/ad_mon_bossidchthon.qc:238
void ad_idchthon_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb6);
	// void() ad_idchthon_shockb6 =[ $shockb6, ad_idchthon_shockb7 ] {};
	game::self ().state (95.0f, G->ad_idchthon_shockb7);
}

// ad/ad_mon_bossidchthon.qc:239
void ad_idchthon_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb7);
	// void() ad_idchthon_shockb7 =[ $shockb1, ad_idchthon_shockb8 ] {};
	game::self ().state (90.0f, G->ad_idchthon_shockb8);
}

// ad/ad_mon_bossidchthon.qc:240
void ad_idchthon_shockb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb8);
	// void() ad_idchthon_shockb8 =[ $shockb2, ad_idchthon_shockb9 ] {};
	game::self ().state (91.0f, G->ad_idchthon_shockb9);
}

// ad/ad_mon_bossidchthon.qc:241
void ad_idchthon_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb9);
	// void() ad_idchthon_shockb9 =[ $shockb3, ad_idchthon_shockb10 ] {};
	game::self ().state (92.0f, G->ad_idchthon_shockb10);
}

// ad/ad_mon_bossidchthon.qc:242
void ad_idchthon_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb10);
	// void() ad_idchthon_shockb10 =[ $shockb4, ad_idchthon_missile1 ] {};
	game::self ().state (93.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:245
void ad_idchthon_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc1);
	// void() ad_idchthon_shockc1 =[ $shockc1, ad_idchthon_shockc2 ] {};
	game::self ().state (96.0f, G->ad_idchthon_shockc2);
}

// ad/ad_mon_bossidchthon.qc:246
void ad_idchthon_shockc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc2);
	// void() ad_idchthon_shockc2 =[ $shockc2, ad_idchthon_shockc3 ] {};
	game::self ().state (97.0f, G->ad_idchthon_shockc3);
}

// ad/ad_mon_bossidchthon.qc:247
void ad_idchthon_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc3);
	// void() ad_idchthon_shockc3 =[ $shockc3, ad_idchthon_shockc4 ] {};
	game::self ().state (98.0f, G->ad_idchthon_shockc4);
}

// ad/ad_mon_bossidchthon.qc:248
void ad_idchthon_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc4);
	// void() ad_idchthon_shockc4 =[ $shockc4, ad_idchthon_shockc5 ] {};
	game::self ().state (99.0f, G->ad_idchthon_shockc5);
}

// ad/ad_mon_bossidchthon.qc:249
void ad_idchthon_shockc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc5);
	// void() ad_idchthon_shockc5 =[ $shockc5, ad_idchthon_shockc6 ] {};
	game::self ().state (100.0f, G->ad_idchthon_shockc6);
}

// ad/ad_mon_bossidchthon.qc:250
void ad_idchthon_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc6);
	// void() ad_idchthon_shockc6 =[ $shockc6, ad_idchthon_shockc7 ] {};
	game::self ().state (101.0f, G->ad_idchthon_shockc7);
}

// ad/ad_mon_bossidchthon.qc:251
void ad_idchthon_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc7);
	// void() ad_idchthon_shockc7 =[ $shockc7, ad_idchthon_shockc8 ] {};
	game::self ().state (102.0f, G->ad_idchthon_shockc8);
}

// ad/ad_mon_bossidchthon.qc:252
void ad_idchthon_shockc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc8);
	// void() ad_idchthon_shockc8 =[ $shockc8, ad_idchthon_shockc9 ] {};
	game::self ().state (103.0f, G->ad_idchthon_shockc9);
}

// ad/ad_mon_bossidchthon.qc:253
void ad_idchthon_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc9);
	// void() ad_idchthon_shockc9 =[ $shockc9, ad_idchthon_shockc10 ] {};
	game::self ().state (104.0f, G->ad_idchthon_shockc10);
}

// ad/ad_mon_bossidchthon.qc:254
void ad_idchthon_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc10);
	// void() ad_idchthon_shockc10 =[ $shockc10, ad_idchthon_death1 ] {};
	game::self ().state (105.0f, G->ad_idchthon_death1);
}

// ad/ad_mon_bossidchthon.qc:258
void ad_lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_fire);
	glm::vec3 ad_p1, ad_p2, v0;
	// if (time >= ad_lightning_end) {
	if (G->time >= G->ad_lightning_end)
	{
		// self = ad_le1;
		G->self = G->ad_le1;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down (game::self ());
		// self = ad_le2;
		G->self = G->ad_le2;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down (game::self ());
		// return;
		return;
	}
	// ad_p1 = (ad_le1.mins + ad_le1.maxs) * 0.5;
	ad_p1 = (E (G->ad_le1)->mins + E (G->ad_le1)->maxs) * 0.5f;
	// ad_p1_z = ad_le1.absmin_z - 16;
	ad_p1.z = E (G->ad_le1)->absmin.z - 16.0f;
	// ad_p2 = (ad_le2.mins + ad_le2.maxs) * 0.5;
	ad_p2 = (E (G->ad_le2)->mins + E (G->ad_le2)->maxs) * 0.5f;
	// ad_p2_z = ad_le2.absmin_z - 16;
	ad_p2.z = E (G->ad_le2)->absmin.z - 16.0f;
	// ad_p2 = ad_p2 - normalize(ad_p2-ad_p1)*100;
	v0 = qbi::normalize (ad_p2 - ad_p1) * 100.0f;
	ad_p2 = ad_p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_lightning_fire;
	game::self ().set (&qfields::think, G->ad_lightning_fire);
	// WriteByte (ad_MSG_ALL, ad_SVC_TEMPENTITY);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_ALL, ad_TE_LIGHTNING3);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (ad_MSG_ALL, world); WriteByte (ad_MSG_ALL, 0);
	qc::WriteEntity (G->VR_ATT_DAGGER_, G->world);
	qc::WriteByte (G->VR_ATT_DAGGER_, 0.0f);
	// WriteCoord (ad_MSG_ALL, ad_p1_x);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p1.x);
	// WriteCoord (ad_MSG_ALL, ad_p1_y);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p1.y);
	// WriteCoord (ad_MSG_ALL, ad_p1_z);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p1.z);
	// WriteCoord (ad_MSG_ALL, ad_p2_x);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p2.x);
	// WriteCoord (ad_MSG_ALL, ad_p2_y);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p2.y);
	// WriteCoord (ad_MSG_ALL, ad_p2_z);
	qc::WriteCoord (G->VR_ATT_DAGGER_, ad_p2.z);
	// };
}

// ad/ad_mon_bossidchthon.qc:295
void ad_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_use);
	float t0, t1;
	// if (ad_lightning_end >= time + 1) return;
	if (G->ad_lightning_end >= (G->time + 1.0f))
	{
		return;
	}
	// ad_le1 = find( world, target, "lightning");
	G->ad_le1 = Ent (bi::find (G->world, fld::target, qstr::lightning).ofs ());
	// ad_le2 = find( ad_le1, target, "lightning");
	G->ad_le2 = Ent (bi::find (G->ad_le1, fld::target, qstr::lightning).ofs ());
	// if (!ad_le1 || !ad_le2) {
	t1 = QCPP_ENOT (G->ad_le2);
	if (QCPP_ENOT (G->ad_le1) || t1)
	{
		// dprint ("\b[CHTHON]\b missing lightning targets\n");
		bi::dprint (qstr::missing_lightning_targets_nl);
		// return;
		return;
	}
	// (ad_le1.state != ad_STATE_TOP && ad_le1.state != ad_STATE_BOTTOM)
	t0 = E (G->ad_le1)->state != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (G->ad_le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (ad_le2.state != ad_STATE_TOP && ad_le2.state != ad_STATE_BOTTOM)
	if (!QI (t0))
	{
		t1 = E (G->ad_le2)->state != G->cVR_OffHand && E (G->ad_le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (ad_le1.state != ad_le2.state) )
	if (!QI (t0))
	{
		t1 = E (G->ad_le1)->state != E (G->ad_le2)->state;
	}
	if (t0 || t1)
	{
		// { return; }
		return;
	}
	// ad_le1.nextthink = -1;
	G->ad_le1.set (&qfields::nextthink, -1.0f);
	// ad_le2.nextthink = -1;
	G->ad_le2.set (&qfields::nextthink, -1.0f);
	// ad_lightning_end = time + 1;
	G->ad_lightning_end = G->time + 1.0f;
	// sound (self, ad_CHAN_VOICE, "misc/power.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// ad_lightning_fire ();
	qc::ad_lightning_fire ();
	// self = find (world, classname, "monster_boss");
	G->self = Ent (bi::find (G->world, fld::classname, qstr::monster_boss).ofs ());
	// if (!self) return;
	if (!G->self)
	{
		return;
	}
	// self.enemy = ad_activator;
	game::self ().set (&qfields::enemy, G->ad_activator);
	// if (ad_le1.state == ad_STATE_TOP && self.health > 0) {
	if (E (G->ad_le1)->state == G->cVR_OffHand && E (G->self)->health > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
		// if (self.health >= 2) ad_idchthon_shocka1();
		if (E (G->self)->health >= 2.0f)
		{
			qc::ad_idchthon_shocka1 ();
			// };
			return;
		}
		// else if (self.health == 1) ad_idchthon_shockb1();
		if (E (G->self)->health == 1.0f)
		{
			qc::ad_idchthon_shockb1 ();
			// };
			return;
		}
		// else if (self.health == 0) ad_idchthon_shockc1();
		if (E (G->self)->health == 0.0f)
		{
			qc::ad_idchthon_shockc1 ();
		}
		// };
	}
}

// ad/ad_mon_bossidchthon.qc:334
void ad_idchthon_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death1);
	// void() ad_idchthon_death1 = [$death1, ad_idchthon_death2] {
	self.state (48.0f, G->ad_idchthon_death2);
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_death_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (601048, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:336
void ad_idchthon_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death2);
	// void() ad_idchthon_death2 = [$death2, ad_idchthon_death3] {};
	game::self ().state (49.0f, G->ad_idchthon_death3);
}

// ad/ad_mon_bossidchthon.qc:337
void ad_idchthon_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death3);
	// void() ad_idchthon_death3 = [$death3, ad_idchthon_death4] {};
	game::self ().state (50.0f, G->ad_idchthon_death4);
}

// ad/ad_mon_bossidchthon.qc:338
void ad_idchthon_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death4);
	// void() ad_idchthon_death4 = [$death4, ad_idchthon_death5] {};
	game::self ().state (51.0f, G->ad_idchthon_death5);
}

// ad/ad_mon_bossidchthon.qc:339
void ad_idchthon_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death5);
	// void() ad_idchthon_death5 = [$death5, ad_idchthon_death6] {};
	game::self ().state (52.0f, G->ad_idchthon_death6);
}

// ad/ad_mon_bossidchthon.qc:340
void ad_idchthon_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death6);
	// void() ad_idchthon_death6 = [$death6, ad_idchthon_death7] {};
	game::self ().state (53.0f, G->ad_idchthon_death7);
}

// ad/ad_mon_bossidchthon.qc:341
void ad_idchthon_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death7);
	// void() ad_idchthon_death7 = [$death7, ad_idchthon_death8] {};
	game::self ().state (54.0f, G->ad_idchthon_death8);
}

// ad/ad_mon_bossidchthon.qc:342
void ad_idchthon_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death8);
	// void() ad_idchthon_death8 = [$death8, ad_idchthon_death9] {};
	game::self ().state (55.0f, G->ad_idchthon_death9);
}

// ad/ad_mon_bossidchthon.qc:343
void ad_idchthon_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death9);
	// void() ad_idchthon_death9 = [$death9, ad_idchthon_death10] {
	self.state (56.0f, G->ad_idchthon_death10);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::chthon_lavasplash_wav, 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte (G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	F (OFS_PARM1) = self->origin.x;
	F (OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL (601079, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	F (OFS_PARM1) = self->origin.y;
	F (OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL (601082, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	F (OFS_PARM1) = self->origin.z;
	F (OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL (601085, 2, qct::WriteCoord);
	// };
}

// ad/ad_mon_bossidchthon.qc:352
void ad_idchthon_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death10);
	// void() ad_idchthon_death10 = [$death9, ad_idchthon_death10] {
	game::self ().state (56.0f, G->ad_idchthon_death10);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// ad_SUB_UseTargets ();
	qc::ad_SUB_UseTargets ();
	// ad_entity_hide(self);
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_mon_bossidchthon.qc:363
void ad_monster_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boss);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_bosschthon_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_LAVA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LAVA));
	// precache_sound ("chthon/attack1.wav");
	bi::precache_sound (qstr::chthon_attack1_wav);
	// precache_sound ("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound ("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// self.ad_pain_sound = "chthon/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::chthon_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "chthon/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::chthon_death1_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// self.ad_sight_sound = "chthon/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::chthon_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("chthon/lavasplash.wav");
	bi::precache_sound (qstr::chthon_lavasplash_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-80 -80 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-80.0f, -80.0f, -24.0f));
	// self.ad_bbmaxs = '80 80 256';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (80.0f, 80.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.health = 3;
	self.set (&qfields::health, 3.0f);
	// self.takedamage = ad_DAMAGE_NO; // Cannot be damaged
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_bouncegrenade = ad_TRUE;  // Grenades bounce off!
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_dpp_name = "TR_BOSSCHTHON";// Lava smoke and sparks
	self.set (&qfields::ad_dpp_name, qstr::tr_bosschthon);
	// self.yaw_speed = 20;   // Fast turner
	self.set (&qfields::yaw_speed, 20.0f);
	// self.ad_deathstring = " was blown apart by Chthon\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_apart_by_chthon_nl);
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// self.ad_th_stand = ad_idchthon_idle1;
	self.set (&qfields::ad_th_stand, G->ad_idchthon_idle1);
	// self.ad_th_walk = ad_idchthon_idle1;
	self.set (&qfields::ad_th_walk, G->ad_idchthon_idle1);
	// self.ad_th_run = ad_idchthon_idle1;
	self.set (&qfields::ad_th_run, G->ad_idchthon_idle1);
	// self.ad_th_missile = ad_idchthon_missile1;
	self.set (&qfields::ad_th_missile, G->ad_idchthon_missile1);
	// self.ad_classtype = ad_CT_MONIDCHTHON;
	self.set (&qfields::ad_classtype, G->ad_CT_MONIDCHTHON);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_idchthon_awake;
	self.set (&qfields::use, G->ad_idchthon_awake);
	// };
}

// ad/ad_mon_bossidchthon.qc:433
void ad_event_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_event_lightning);
	// self.use = ad_lightning_use;
	self.set (&qfields::use, G->ad_lightning_use);
	// };
}

// ad/ad_mon_bossidchthon.qc:452
void ad_teleporttrain_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_target);
	glm::vec3 ad_dir, v0;
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.enemy = find (world, targetname, self.target);
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
		// if (self.enemy) {
		if (self->enemy)
		{
			// ad_dir = normalize(self.enemy.origin - self.origin);
			ad_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
			// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
			self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
			// self.velocity = ad_dir * self.speed;
			v0 = ad_dir * self->speed;
			self.set (&qfields::velocity, v0);
			// self.target = self.enemy.target;
			self.set (&qfields::target, E (self->enemy)->target);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = ad_teleporttrain_next;
			self.set (&qfields::think, G->ad_teleporttrain_next);
			// return;
			return;
		}
		// self.velocity = '0 0 0';
	}
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// };
}

// ad/ad_mon_bossidchthon.qc:478
void ad_teleporttrain_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_next);
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// self.t_length = vlen(self.enemy.origin - self.origin);
	self.set (&qfields::t_length, qbi::vlen (E (self->enemy)->origin - self->origin));
	// if (self.t_length < 64) ad_teleporttrain_target();
	if (self->t_length < 64.0f)
	{
		qc::ad_teleporttrain_target (self);
		// };
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_teleporttrain_next;
	self.set (&qfields::think, G->ad_teleporttrain_next);
	// };
}

// ad/ad_mon_bossidchthon.qc:493
void ad_misc_teleporttrain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_teleporttrain);
	// self.mdl = "progs/teleport.mdl";
	self.set (&qfields::mdl, qstr::progs_teleport_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.use = ad_teleporttrain_target;
	self.set (&qfields::use, G->ad_teleporttrain_target);
	// self.avelocity = ad_vecrand(50,250,ad_FALSE);
	self.set (&qfields::avelocity, qc::ad_vecrand (50.0f, 250.0f, G->cVR_OffHand));
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// setsize (self, ad_VEC_ORIGIN , ad_VEC_ORIGIN);
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (!self.speed) self.speed = 100;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_idchthon_tracking ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_tracking ();
	QCPP_DONEG ();
}
void ad_idchthon_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle1 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle2 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle3 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle4 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle5 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle6 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle7 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle8 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle9 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle10 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle11 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle12 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle13 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle14 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle15 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle16 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle17 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle18 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle19 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle20 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle21 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle22 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle23 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle24 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle25 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle26 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle27 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle28 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle29 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle30 ();
	QCPP_DONEG ();
}
void ad_idchthon_idle31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_idle31 ();
	QCPP_DONEG ();
}
void ad_idchthon_missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_idchthon_face ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_face (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile1 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile2 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile3 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile4 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile5 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile6 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile7 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile8 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile9 ();
	QCPP_DONEG ();
}
void ad_idchthon_missile10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile10 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile11 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile12 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile13 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile14 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile15 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile16 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile17 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile18 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile19 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile20 ();
	QCPP_DONEG ();
}
void ad_idchthon_missile21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile21 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile22 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_missile23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile23 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise1 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise2 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise3 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise4 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise5 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise6 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise7 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise8 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise9 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise10 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise11 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise12 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise13 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise14 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise15 ();
	QCPP_DONEG ();
}
void ad_idchthon_rise16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise16 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_rise17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_rise17 ();
	QCPP_DONEG ();
}
void ad_idchthon_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_awake (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_shocka1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka1 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka2 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka3 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka4 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka5 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka6 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka7 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka8 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka9 ();
	QCPP_DONEG ();
}
void ad_idchthon_shocka10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shocka10 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb1 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb2 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb3 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb4 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb5 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb6 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb7 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb8 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb9 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockb10 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc1 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc2 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc3 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc4 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc5 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc6 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc7 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc8 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc9 ();
	QCPP_DONEG ();
}
void ad_idchthon_shockc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_shockc10 ();
	QCPP_DONEG ();
}
void ad_lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_lightning_fire ();
	QCPP_DONEG ();
}
void ad_lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_lightning_use ();
	QCPP_DONEG ();
}
void ad_idchthon_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death1 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death2 ();
	QCPP_DONEG ();
}
void ad_idchthon_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death3 ();
	QCPP_DONEG ();
}
void ad_idchthon_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death4 ();
	QCPP_DONEG ();
}
void ad_idchthon_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death5 ();
	QCPP_DONEG ();
}
void ad_idchthon_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death6 ();
	QCPP_DONEG ();
}
void ad_idchthon_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death7 ();
	QCPP_DONEG ();
}
void ad_idchthon_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death8 ();
	QCPP_DONEG ();
}
void ad_idchthon_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death9 (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_death10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_death10 ();
	QCPP_DONEG ();
}
void ad_monster_boss ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_boss (game::self ());
	QCPP_DONEG ();
}
void ad_event_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_event_lightning (game::self ());
	QCPP_DONEG ();
}
void ad_teleporttrain_target ()
{
	float* const qg = qcvm->globals;
	qc::ad_teleporttrain_target (game::self ());
	QCPP_DONEG ();
}
void ad_teleporttrain_next ()
{
	float* const qg = qcvm->globals;
	qc::ad_teleporttrain_next (game::self ());
	QCPP_DONEG ();
}
void ad_misc_teleporttrain ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_teleporttrain (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
