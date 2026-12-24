// ad_mon_hogreham.cpp -- the game code of QuakeC's ad/ad_mon_hogreham.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogre.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogreham.h"
#include "decls/vr.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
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
constexpr int ad_hogreham_stand1 = 16248;
constexpr int ad_hogreham_stand2 = 16249;
constexpr int ad_hogreham_stand3 = 16250;
constexpr int ad_hogreham_stand4 = 16251;
constexpr int ad_hogreham_stand5 = 16252;
constexpr int ad_hogreham_stand6 = 16253;
constexpr int ad_hogreham_stand7 = 16254;
constexpr int ad_hogreham_stand8 = 16255;
constexpr int ad_hogreham_walk1 = 16256;
constexpr int ad_hogreham_walk2 = 16257;
constexpr int ad_hogreham_walk3 = 16258;
constexpr int ad_hogreham_walk4 = 16259;
constexpr int ad_hogreham_walk5 = 16260;
constexpr int ad_hogreham_walk6 = 16261;
constexpr int ad_hogreham_walk7 = 16262;
constexpr int ad_hogreham_walk8 = 16263;
constexpr int ad_hogreham_walk9 = 16264;
constexpr int ad_hogreham_walk10 = 16265;
constexpr int ad_hogreham_walk11 = 16266;
constexpr int ad_hogreham_walk12 = 16267;
constexpr int ad_hogreham_run1 = 16268;
constexpr int ad_hogreham_run2 = 16269;
constexpr int ad_hogreham_run3 = 16270;
constexpr int ad_hogreham_run4 = 16271;
constexpr int ad_hogreham_run5 = 16272;
constexpr int ad_hogreham_run6 = 16273;
constexpr int ad_hogreham_run7 = 16274;
constexpr int ad_hogreham_run8 = 16275;
constexpr int ad_hogreham_swing1 = 16276;
constexpr int ad_hogreham_swing2 = 16277;
constexpr int ad_hogreham_swing3 = 16278;
constexpr int ad_hogreham_swing4 = 16279;
constexpr int ad_hogreham_swing5 = 16280;
constexpr int ad_hogreham_swing6 = 16281;
constexpr int ad_hogreham_swing7 = 16282;
constexpr int ad_hogreham_swing8 = 16283;
constexpr int ad_hogreham_swing9 = 16284;
constexpr int ad_hogreham_swing10 = 16285;
constexpr int ad_hogreham_swing11 = 16286;
constexpr int ad_hogreham_swing12 = 16287;
constexpr int ad_hogreham_swing13 = 16288;
constexpr int ad_hogreham_swing14 = 16289;
constexpr int ad_hogreham_smash1 = 16290;
constexpr int ad_hogreham_smash2 = 16291;
constexpr int ad_hogreham_smash3 = 16292;
constexpr int ad_hogreham_smash4 = 16293;
constexpr int ad_hogreham_smash5 = 16294;
constexpr int ad_hogreham_smash6 = 16295;
constexpr int ad_hogreham_smash7 = 16296;
constexpr int ad_hogreham_smash8 = 16297;
constexpr int ad_hogreham_smash9 = 16298;
constexpr int ad_hogreham_smash10 = 16299;
constexpr int ad_hogreham_smash11 = 16300;
constexpr int ad_hogreham_smash12 = 16301;
constexpr int ad_hogreham_smash13 = 16302;
constexpr int ad_hogreham_smash14 = 16303;
constexpr int ad_hogreham_slam1 = 16304;
constexpr int ad_hogreham_slam2 = 16305;
constexpr int ad_hogreham_slam3 = 16306;
constexpr int ad_hogreham_slam4 = 16307;
constexpr int ad_hogreham_slam5 = 16308;
constexpr int ad_hogreham_slam6 = 16309;
constexpr int ad_hogreham_slam7 = 16310;
constexpr int ad_hogreham_slam8 = 16311;
constexpr int ad_hogreham_slam9 = 16312;
constexpr int ad_hogreham_slam10 = 16313;
constexpr int ad_hogreham_slam11 = 16314;
constexpr int ad_hogreham_slam12 = 16315;
constexpr int ad_hogreham_slam13 = 16316;
constexpr int ad_hogreham_slam14 = 16317;
constexpr int ad_hogreham_slam15 = 16318;
constexpr int ad_hogreham_slam16 = 16319;
constexpr int ad_hogreham_slam17 = 16320;
constexpr int ad_hogreham_melee = 16321;
constexpr int ad_hogreham_shoot1 = 16322;
constexpr int ad_hogreham_shoot2 = 16323;
constexpr int ad_hogreham_shoot3 = 16324;
constexpr int ad_hogreham_shoot4 = 16325;
constexpr int ad_hogreham_shoot5 = 16326;
constexpr int ad_hogreham_shoot6 = 16327;
constexpr int ad_hogreham_shoot7 = 16328;
constexpr int ad_hogreham_painA1 = 16329;
constexpr int ad_hogreham_painA2 = 16330;
constexpr int ad_hogreham_painA3 = 16331;
constexpr int ad_hogreham_painA4 = 16332;
constexpr int ad_hogreham_painA5 = 16333;
constexpr int ad_hogreham_painB1 = 16334;
constexpr int ad_hogreham_painB2 = 16335;
constexpr int ad_hogreham_painB3 = 16336;
constexpr int ad_hogreham_painB4 = 16337;
constexpr int ad_hogreham_painB5 = 16338;
constexpr int ad_hogreham_painB6 = 16339;
constexpr int ad_hogreham_painB7 = 16340;
constexpr int ad_hogreham_painB8 = 16341;
constexpr int ad_hogreham_painB9 = 16342;
constexpr int ad_hogreham_painB10 = 16343;
constexpr int ad_hogreham_painB11 = 16344;
constexpr int ad_hogreham_painB12 = 16345;
constexpr int ad_hogreham_painB13 = 16346;
constexpr int ad_hogreham_painC1 = 16347;
constexpr int ad_hogreham_painC2 = 16348;
constexpr int ad_hogreham_painC3 = 16349;
constexpr int ad_hogreham_painC4 = 16350;
constexpr int ad_hogreham_painC5 = 16351;
constexpr int ad_hogreham_painC6 = 16352;
constexpr int ad_hogreham_painC7 = 16353;
constexpr int ad_hogreham_painC8 = 16354;
constexpr int ad_hogreham_painC9 = 16355;
constexpr int ad_hogreham_painC10 = 16356;
constexpr int ad_hogreham_painC11 = 16357;
constexpr int ad_hogreham_painC12 = 16358;
constexpr int ad_hogreham_painC13 = 16359;
constexpr int ad_hogreham_painC14 = 16360;
constexpr int ad_hogreham_painC15 = 16361;
constexpr int ad_hogreham_painC16 = 16362;
constexpr int ad_hogreham_painC17 = 16363;
constexpr int ad_hogreham_pain = 16364;
constexpr int ad_hogreham_dieA1 = 16365;
constexpr int ad_hogreham_dieA2 = 16366;
constexpr int ad_hogreham_dieA3 = 16367;
constexpr int ad_hogreham_dieA4 = 16368;
constexpr int ad_hogreham_dieA5 = 16369;
constexpr int ad_hogreham_dieA6 = 16370;
constexpr int ad_hogreham_dieA7 = 16371;
constexpr int ad_hogreham_dieA8 = 16372;
constexpr int ad_hogreham_dieA9 = 16373;
constexpr int ad_hogreham_dieA10 = 16374;
constexpr int ad_hogreham_dieB1 = 16375;
constexpr int ad_hogreham_dieB2 = 16376;
constexpr int ad_hogreham_dieB3 = 16377;
constexpr int ad_hogreham_dieB4 = 16378;
constexpr int ad_hogreham_dieB5 = 16379;
constexpr int ad_hogreham_dieB6 = 16380;
constexpr int ad_hogreham_dieB7 = 16381;
constexpr int ad_hogreham_dieB8 = 16382;
constexpr int ad_hogreham_dieB9 = 16383;
constexpr int ad_hogreham_dieB10 = 16384;
constexpr int ad_hogreham_dieB11 = 16385;
constexpr int ad_hogreham_dieB12 = 16386;
constexpr int ad_hogreham_dieB13 = 16387;
constexpr int ad_hogreham_dieB14 = 16388;
constexpr int ad_hogreham_die = 16389;
constexpr int ad_hogreham_sound = 16390;
constexpr int ad_hogreham_wakeup1a = 16391;
constexpr int ad_hogreham_wakeup2a = 16392;
constexpr int ad_hogreham_wakeup3a = 16393;
constexpr int ad_hogreham_wakeup4a = 16394;
constexpr int ad_hogreham_wakeup5a = 16395;
constexpr int ad_hogreham_wakeup6a = 16396;
constexpr int ad_hogreham_wakeup7a = 16397;
constexpr int ad_hogreham_wakeup8a = 16398;
constexpr int ad_hogreham_wakeup9a = 16399;
constexpr int ad_monster_hogreham = 16400;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ham_hit_wav {69224}; // "ogre/ham_hit.wav"
constexpr game::StrImm ogre_ham_swipe_wav {69226}; // "ogre/ham_swipe.wav"
constexpr game::StrImm ogre_ham_wave_wav {69225}; // "ogre/ham_wave.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogreham_mdl {69228}; // "progs/h_hogreham.mdl"
constexpr game::StrImm progs_mon_hogreham_mdl {69227}; // "progs/mon_hogreham.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm progs_w_ogreham_mdl {69229}; // "progs/w_ogreham.mdl"
constexpr game::StrImm was_pulverized_by_a_hammer_ogre {69230}; // " was pulverized by a Hammer Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogreham.qc:73
void ad_hogreham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand1);
	// void() ad_hogreham_stand1 =[ $stand1, ad_hogreham_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_hogreham_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:74
void ad_hogreham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand2);
	// void() ad_hogreham_stand2 =[ $stand2, ad_hogreham_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_hogreham_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:75
void ad_hogreham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand3);
	// void() ad_hogreham_stand3 =[ $stand3, ad_hogreham_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_hogreham_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:76
void ad_hogreham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand4);
	// void() ad_hogreham_stand4 =[ $stand4, ad_hogreham_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_hogreham_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:77
void ad_hogreham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand5);
	// void() ad_hogreham_stand5 =[ $stand5, ad_hogreham_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_hogreham_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:78
void ad_hogreham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand6);
	// void() ad_hogreham_stand6 =[ $stand6, ad_hogreham_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_hogreham_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:79
void ad_hogreham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand7);
	// void() ad_hogreham_stand7 =[ $stand7, ad_hogreham_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_hogreham_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:80
void ad_hogreham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand8);
	// void() ad_hogreham_stand8 =[ $stand8, ad_hogreham_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_hogreham_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogreham.qc:83
void ad_hogreham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk1);
	// void() ad_hogreham_walk1 =[ $walk1,  ad_hogreham_walk2 ] {ad_ai_walk(4);};
	game::self ().state (8.0f, G->ad_hogreham_walk2);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:84
void ad_hogreham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk2);
	// void() ad_hogreham_walk2 =[ $walk2,  ad_hogreham_walk3 ] {ad_ai_walk(4);};
	game::self ().state (9.0f, G->ad_hogreham_walk3);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:85
void ad_hogreham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk3);
	// void() ad_hogreham_walk3 =[ $walk3,  ad_hogreham_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	game::self ().state (10.0f, G->ad_hogreham_walk4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:86
void ad_hogreham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk4);
	// void() ad_hogreham_walk4 =[ $walk4,  ad_hogreham_walk5 ] {ad_ai_walk(4);};
	game::self ().state (11.0f, G->ad_hogreham_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:87
void ad_hogreham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk5);
	// void() ad_hogreham_walk5 =[ $walk5,  ad_hogreham_walk6 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_hogreham_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:88
void ad_hogreham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk6);
	// void() ad_hogreham_walk6 =[ $walk6,  ad_hogreham_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_hogreham_walk7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:89
void ad_hogreham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk7);
	// void() ad_hogreham_walk7 =[ $walk7,  ad_hogreham_walk8 ] {ad_ai_walk(4);};
	game::self ().state (14.0f, G->ad_hogreham_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:90
void ad_hogreham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk8);
	// void() ad_hogreham_walk8 =[ $walk8,  ad_hogreham_walk9 ] {ad_ai_walk(4);};
	game::self ().state (15.0f, G->ad_hogreham_walk9);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:91
void ad_hogreham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk9);
	// void() ad_hogreham_walk9 =[ $walk9,  ad_hogreham_walk10 ] {ad_ai_walk(4);};
	game::self ().state (16.0f, G->ad_hogreham_walk10);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:92
void ad_hogreham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk10);
	// void() ad_hogreham_walk10 =[ $walk10, ad_hogreham_walk11 ] {ad_ai_walk(4);};
	game::self ().state (17.0f, G->ad_hogreham_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:93
void ad_hogreham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk11);
	// void() ad_hogreham_walk11 =[ $walk11, ad_hogreham_walk12 ] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_hogreham_walk12);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogreham.qc:94
void ad_hogreham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk12);
	// void() ad_hogreham_walk12 =[ $walk12, ad_hogreham_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(3);};
	game::self ().state (19.0f, G->ad_hogreham_walk1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hogreham.qc:97
void ad_hogreham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run1);
	// void() ad_hogreham_run1 =[ $run1,  ad_hogreham_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	game::self ().state (20.0f, G->ad_hogreham_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogreham.qc:98
void ad_hogreham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run2);
	// void() ad_hogreham_run2 =[ $run2,  ad_hogreham_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	game::self ().state (21.0f, G->ad_hogreham_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogreham.qc:99
void ad_hogreham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run3);
	// void() ad_hogreham_run3 =[ $run3,  ad_hogreham_run4 ] {ad_ai_run(13);};
	game::self ().state (22.0f, G->ad_hogreham_run4);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogreham.qc:100
void ad_hogreham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run4);
	// void() ad_hogreham_run4 =[ $run4,  ad_hogreham_run5 ] {ad_ai_run(13);};
	game::self ().state (23.0f, G->ad_hogreham_run5);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogreham.qc:101
void ad_hogreham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run5);
	// void() ad_hogreham_run5 =[ $run5,  ad_hogreham_run6 ] {ad_ai_run(8);};
	game::self ().state (24.0f, G->ad_hogreham_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogreham.qc:102
void ad_hogreham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run6);
	// void() ad_hogreham_run6 =[ $run6,  ad_hogreham_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	game::self ().state (25.0f, G->ad_hogreham_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_hogreham.qc:103
void ad_hogreham_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run7);
	// void() ad_hogreham_run7 =[ $run7,  ad_hogreham_run8 ] {ad_ai_run(18);};
	game::self ().state (26.0f, G->ad_hogreham_run8);
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_hogreham.qc:104
void ad_hogreham_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run8);
	// void() ad_hogreham_run8 =[ $run8,  ad_hogreham_run1 ] {ad_ai_run(13);};
	game::self ().state (27.0f, G->ad_hogreham_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogreham.qc:109
void ad_hogreham_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing1);
	// void() ad_hogreham_swing1 =[ $swing1, ad_hogreham_swing2 ] {ad_ai_charge(4);};
	self.state (28.0f, G->ad_hogreham_swing2);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:110
void ad_hogreham_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing2);
	// void() ad_hogreham_swing2 =[ $swing2, ad_hogreham_swing3 ] {ad_ai_charge(8);ad_hogreham_sound(4);};
	self.state (29.0f, G->ad_hogreham_swing3);
	qc::ad_ai_charge (self, 8.0f);
	qc::ad_hogreham_sound (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:111
void ad_hogreham_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing3);
	// void() ad_hogreham_swing3 =[ $swing3, ad_hogreham_swing4 ] {ad_ai_charge(8);};
	self.state (30.0f, G->ad_hogreham_swing4);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_hogreham.qc:112
void ad_hogreham_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing4);
	// void() ad_hogreham_swing4 =[ $swing4, ad_hogreham_swing5 ] {ad_ai_charge(8);};
	self.state (31.0f, G->ad_hogreham_swing5);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_hogreham.qc:113
void ad_hogreham_swing5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing5);
	// void() ad_hogreham_swing5 =[ $swing5, ad_hogreham_swing6 ] {ad_ai_charge(12);};
	self.state (32.0f, G->ad_hogreham_swing6);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogreham.qc:114
void ad_hogreham_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing6);
	// void() ad_hogreham_swing6 =[ $swing6, ad_hogreham_swing7 ] {ad_ai_forward(14);
	game::self ().state (33.0f, G->ad_hogreham_swing7);
	qc::ad_ai_forward (game::self (), 14.0f);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_hogreham.qc:118
void ad_hogreham_swing7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing7);
	// void() ad_hogreham_swing7 =[ $swing7, ad_hogreham_swing8 ] {ad_ai_forward(7);ad_monster_footstep(ad_FALSE);};
	self.state (34.0f, G->ad_hogreham_swing8);
	qc::ad_ai_forward (self, 7.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogreham.qc:119
void ad_hogreham_swing8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing8);
	// void() ad_hogreham_swing8 =[ $swing8, ad_hogreham_swing9 ] {ad_ai_forward(3);};
	self.state (35.0f, G->ad_hogreham_swing9);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:120
void ad_hogreham_swing9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing9);
	// void() ad_hogreham_swing9 =[ $swing9, ad_hogreham_swing10 ] {ad_ai_forward(3);};
	self.state (36.0f, G->ad_hogreham_swing10);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:121
void ad_hogreham_swing10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing10);
	// void() ad_hogreham_swing10 =[ $swing10, ad_hogreham_swing11 ] {ad_ai_forward(3);};
	self.state (37.0f, G->ad_hogreham_swing11);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:122
void ad_hogreham_swing11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing11);
	// void() ad_hogreham_swing11 =[ $swing11, ad_hogreham_swing12 ] {ad_ai_forward(3);};
	self.state (38.0f, G->ad_hogreham_swing12);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:123
void ad_hogreham_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing12);
	// void() ad_hogreham_swing12 =[ $swing12, ad_hogreham_swing13 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	self.state (39.0f, G->ad_hogreham_swing13);
	qc::ad_ai_face (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogreham.qc:124
void ad_hogreham_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing13);
	// void() ad_hogreham_swing13 =[ $swing13, ad_hogreham_swing14 ] {ad_ai_face();};
	self.state (40.0f, G->ad_hogreham_swing14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:125
void ad_hogreham_swing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing14);
	// void() ad_hogreham_swing14 =[ $swing14, ad_hogreham_run1 ] {ad_ai_face();};
	self.state (41.0f, G->ad_hogreham_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:128
void ad_hogreham_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash1);
	// void() ad_hogreham_smash1 =[ $smash1, ad_hogreham_smash2 ] {ad_ai_charge(10);};
	self.state (42.0f, G->ad_hogreham_smash2);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_hogreham.qc:129
void ad_hogreham_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash2);
	// void() ad_hogreham_smash2 =[ $smash2, ad_hogreham_smash3 ] {ad_ai_charge(10);ad_hogreham_sound(4);};
	self.state (43.0f, G->ad_hogreham_smash3);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_hogreham_sound (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:130
void ad_hogreham_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash3);
	// void() ad_hogreham_smash3 =[ $smash3, ad_hogreham_smash4 ] {ad_ai_charge(10);};
	self.state (44.0f, G->ad_hogreham_smash4);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_hogreham.qc:131
void ad_hogreham_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash4);
	// void() ad_hogreham_smash4 =[ $smash4, ad_hogreham_smash5 ] {ad_ai_charge(8);};
	self.state (45.0f, G->ad_hogreham_smash5);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_hogreham.qc:132
void ad_hogreham_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash5);
	// void() ad_hogreham_smash5 =[ $smash5, ad_hogreham_smash6 ] {ad_ai_charge(6);};
	self.state (46.0f, G->ad_hogreham_smash6);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hogreham.qc:133
void ad_hogreham_smash6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash6);
	// void() ad_hogreham_smash6 =[ $smash6, ad_hogreham_smash7 ] {ad_ai_face();};
	self.state (47.0f, G->ad_hogreham_smash7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:134
void ad_hogreham_smash7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash7);
	// void() ad_hogreham_smash7 =[ $smash7, ad_hogreham_smash8 ] {ad_ai_face();};
	self.state (48.0f, G->ad_hogreham_smash8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:135
void ad_hogreham_smash8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash8);
	// void() ad_hogreham_smash8 =[ $smash8, ad_hogreham_smash9 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	self.state (49.0f, G->ad_hogreham_smash9);
	qc::ad_ai_face (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogreham.qc:136
void ad_hogreham_smash9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash9);
	// void() ad_hogreham_smash9 =[ $smash9, ad_hogreham_smash10 ] {ad_ai_face();};
	self.state (50.0f, G->ad_hogreham_smash10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:137
void ad_hogreham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash10);
	glm::vec3 v0;
	// void() ad_hogreham_smash10 =[ $smash10, ad_hogreham_smash11 ] {ad_ai_face();
	game::self ().state (51.0f, G->ad_hogreham_smash11);
	qc::ad_ai_face (game::self ());
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	bi::makevectors (E (G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E (G->self)->origin + (G->v_forward * 56.0f);
	game::self ().set (&qfields::finalangle, v0 + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode (game::self (), E (G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound (G->self, G->TRUE_, qstr::ogre_ham_hit_wav, 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_hogreham.qc:145
void ad_hogreham_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash11);
	// void() ad_hogreham_smash11 =[ $smash11, ad_hogreham_smash12 ] {};
	game::self ().state (52.0f, G->ad_hogreham_smash12);
}

// ad/ad_mon_hogreham.qc:146
void ad_hogreham_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash12);
	// void() ad_hogreham_smash12 =[ $smash12, ad_hogreham_smash13 ] {};
	game::self ().state (53.0f, G->ad_hogreham_smash13);
}

// ad/ad_mon_hogreham.qc:147
void ad_hogreham_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash13);
	// void() ad_hogreham_smash13 =[ $smash13, ad_hogreham_smash14 ] {ad_ai_face();};
	self.state (54.0f, G->ad_hogreham_smash14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:148
void ad_hogreham_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash14);
	// void() ad_hogreham_smash14 =[ $smash14, ad_hogreham_run1 ] {ad_ai_face();};
	self.state (55.0f, G->ad_hogreham_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:157
void ad_hogreham_slam1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam1);
	// void() ad_hogreham_slam1 =[ $slam1,  ad_hogreham_slam2 ] {ad_ai_charge(2);};
	self.state (56.0f, G->ad_hogreham_slam2);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:158
void ad_hogreham_slam2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam2);
	// void() ad_hogreham_slam2 =[ $slam2,  ad_hogreham_slam3 ] {ad_ai_charge(2);};
	self.state (57.0f, G->ad_hogreham_slam3);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:159
void ad_hogreham_slam3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam3);
	// void() ad_hogreham_slam3 =[ $slam3,  ad_hogreham_slam4 ] {ad_ai_charge(2);};
	self.state (58.0f, G->ad_hogreham_slam4);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:160
void ad_hogreham_slam4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam4);
	// void() ad_hogreham_slam4 =[ $slam4,  ad_hogreham_slam5 ] {ad_ai_charge(2);};
	self.state (59.0f, G->ad_hogreham_slam5);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:161
void ad_hogreham_slam5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam5);
	// void() ad_hogreham_slam5 =[ $slam5,  ad_hogreham_slam6 ] {ad_ai_charge(3);};
	self.state (60.0f, G->ad_hogreham_slam6);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:162
void ad_hogreham_slam6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam6);
	// void() ad_hogreham_slam6 =[ $slam6,  ad_hogreham_slam7 ] {ad_ai_charge(3);};
	self.state (61.0f, G->ad_hogreham_slam7);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:163
void ad_hogreham_slam7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam7);
	// void() ad_hogreham_slam7 =[ $slam7,  ad_hogreham_slam8 ] {ad_ai_face();};
	self.state (62.0f, G->ad_hogreham_slam8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:164
void ad_hogreham_slam8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam8);
	// void() ad_hogreham_slam8 =[ $slam8,  ad_hogreham_slam9 ] {ad_ai_face();};
	self.state (63.0f, G->ad_hogreham_slam9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:165
void ad_hogreham_slam9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam9);
	bool t0;
	// void() ad_hogreham_slam9 =[ $slam9,  ad_hogreham_slam10 ] {ad_ai_charge(6);
	self.state (64.0f, G->ad_hogreham_slam10);
	qc::ad_ai_charge (self, 6.0f);
	// if (random() < 0.2) sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_sight_sound, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else ad_hogreham_sound(4);
	qc::ad_hogreham_sound (self, 4.0f);
	// };
}

// ad/ad_mon_hogreham.qc:170
void ad_hogreham_slam10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam10);
	// void() ad_hogreham_slam10 =[ $slam10, ad_hogreham_slam11 ] {ad_ai_charge(8);};
	self.state (65.0f, G->ad_hogreham_slam11);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_hogreham.qc:171
void ad_hogreham_slam11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam11);
	// void() ad_hogreham_slam11 =[ $slam11, ad_hogreham_slam12 ] {ad_ai_charge(8);};
	self.state (66.0f, G->ad_hogreham_slam12);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_hogreham.qc:172
void ad_hogreham_slam12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam12);
	// void() ad_hogreham_slam12 =[ $slam12, ad_hogreham_slam13 ] {ad_ai_charge(4);};
	self.state (67.0f, G->ad_hogreham_slam13);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:173
void ad_hogreham_slam13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam13);
	// void() ad_hogreham_slam13 =[ $slam13, ad_hogreham_slam14 ] {
	game::self ().state (68.0f, G->ad_hogreham_slam14);
	// ad_ai_chargenoturn(4); self.ad_meleehitsound = "ogre/ham_wave.wav";
	qc::ad_ai_chargenoturn (game::self (), 4.0f);
	game::self ().set (&qfields::ad_meleehitsound, qstr::ogre_ham_wave_wav);
	// ad_ai_shockwave(ad_MONAI_HAMMERIMPACT, ad_MONAI_HAMMERDAMAGE, ad_MONAI_HAMMERRADIUS, ad_MONAI_HAMMERFORWARD, ad_MONAI_HAMMERUP);
	qc::ad_ai_shockwave (G->ad_MONAI_HAMMERIMPACT,
	                     G->IID_LAVA_NAILGUN_,
	                     G->FL_ONGROUND_,
	                     G->VR_GRENSHOT_KNOCK_MIN_,
	                     G->VR_SHOVE_FRICTION_);
	// };
}

// ad/ad_mon_hogreham.qc:177
void ad_hogreham_slam14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam14);
	// void() ad_hogreham_slam14 =[ $slam14, ad_hogreham_slam15 ] {ad_ai_chargenoturn(3);};
	self.state (69.0f, G->ad_hogreham_slam15);
	qc::ad_ai_chargenoturn (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:178
void ad_hogreham_slam15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam15);
	// void() ad_hogreham_slam15 =[ $slam15, ad_hogreham_slam16 ] {};
	game::self ().state (70.0f, G->ad_hogreham_slam16);
}

// ad/ad_mon_hogreham.qc:179
void ad_hogreham_slam16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam16);
	// void() ad_hogreham_slam16 =[ $slam16, ad_hogreham_slam17 ] {};
	game::self ().state (71.0f, G->ad_hogreham_slam17);
}

// ad/ad_mon_hogreham.qc:180
void ad_hogreham_slam17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam17);
	int t0;
	// void() ad_hogreham_slam17 =[ $slam17, ad_hogreham_run1 ] {
	self.state (72.0f, G->ad_hogreham_run1);
	// if (self.enemy.health > 1) {
	if (E (self->enemy)->health > 1.0f)
	{
		// if (ad_visxray(self.enemy, self.view_ofs, self.enemy.view_ofs, ad_FALSE)) {
		t0 = QI (qc::ad_visxray (self, self->enemy, self->view_ofs, E (self->enemy)->view_ofs, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_hogreham.qc:193
void ad_hogreham_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_melee);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.spawnflags & ad_MON_HOGRE_METAL) ad_hogreham_slam1();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_hogreham_slam1 (self);
		// };
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.5) ad_hogreham_smash1();
	if (self->lip < 0.5f)
	{
		qc::ad_hogreham_smash1 (self);
		// };
		return;
	}
	// else ad_hogreham_swing1();
	qc::ad_hogreham_swing1 (self);
	// };
}

// ad/ad_mon_hogreham.qc:207
void ad_hogreham_shoot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot1);
	// void() ad_hogreham_shoot1 =[ $shoot1,  ad_hogreham_shoot2 ] {ad_ai_face();
	self.state (81.0f, G->ad_hogreham_shoot2);
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:210
void ad_hogreham_shoot2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot2);
	// void() ad_hogreham_shoot2 =[ $shoot2,  ad_hogreham_shoot3 ] {ad_ai_face();
	self.state (82.0f, G->ad_hogreham_shoot3);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:212
void ad_hogreham_shoot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot3);
	// void() ad_hogreham_shoot3 =[ $shoot3,  ad_hogreham_shoot4 ] {ad_ai_face();
	self.state (83.0f, G->ad_hogreham_shoot4);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:214
void ad_hogreham_shoot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot4);
	// void() ad_hogreham_shoot4 =[ $shoot4,  ad_hogreham_shoot5 ] {ad_ai_face();
	self.state (84.0f, G->ad_hogreham_shoot5);
	qc::ad_ai_face (self);
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin);
}

// ad/ad_mon_hogreham.qc:216
void ad_hogreham_shoot5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot5);
	// void() ad_hogreham_shoot5 =[ $shoot5,  ad_hogreham_shoot6 ] {ad_ai_face();};
	self.state (85.0f, G->ad_hogreham_shoot6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:217
void ad_hogreham_shoot6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot6);
	// void() ad_hogreham_shoot6 =[ $shoot6,  ad_hogreham_shoot7 ] {ad_ai_face();};
	self.state (86.0f, G->ad_hogreham_shoot7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:218
void ad_hogreham_shoot7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot7);
	// void() ad_hogreham_shoot7 =[ $shoot7,  ad_hogreham_run1 ] {ad_ai_face();};
	self.state (87.0f, G->ad_hogreham_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogreham.qc:223
void ad_hogreham_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA1);
	// void() ad_hogreham_painA1 =[ $painA1, ad_hogreham_painA2 ] {};
	game::self ().state (94.0f, G->ad_hogreham_painA2);
}

// ad/ad_mon_hogreham.qc:224
void ad_hogreham_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA2);
	// void() ad_hogreham_painA2 =[ $painA2, ad_hogreham_painA3 ] {};
	game::self ().state (95.0f, G->ad_hogreham_painA3);
}

// ad/ad_mon_hogreham.qc:225
void ad_hogreham_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA3);
	// void() ad_hogreham_painA3 =[ $painA3, ad_hogreham_painA4 ] {};
	game::self ().state (96.0f, G->ad_hogreham_painA4);
}

// ad/ad_mon_hogreham.qc:226
void ad_hogreham_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA4);
	// void() ad_hogreham_painA4 =[ $painA4, ad_hogreham_painA5 ] {};
	game::self ().state (97.0f, G->ad_hogreham_painA5);
}

// ad/ad_mon_hogreham.qc:227
void ad_hogreham_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA5);
	// void() ad_hogreham_painA5 =[ $painA5, ad_hogreham_run1 ] {};
	game::self ().state (98.0f, G->ad_hogreham_run1);
}

// ad/ad_mon_hogreham.qc:232
void ad_hogreham_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB1);
	// void() ad_hogreham_painB1 =[ $painB1, ad_hogreham_painB2 ] {ad_ai_pain(7);};
	game::self ().state (99.0f, G->ad_hogreham_painB2);
	qc::ad_ai_pain (game::self (), 7.0f);
}

// ad/ad_mon_hogreham.qc:233
void ad_hogreham_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB2);
	// void() ad_hogreham_painB2 =[ $painB2, ad_hogreham_painB3 ] {ad_ai_pain(5);};
	game::self ().state (100.0f, G->ad_hogreham_painB3);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogreham.qc:234
void ad_hogreham_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB3);
	// void() ad_hogreham_painB3 =[ $painB3, ad_hogreham_painB4 ] {};
	game::self ().state (101.0f, G->ad_hogreham_painB4);
}

// ad/ad_mon_hogreham.qc:235
void ad_hogreham_painB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB4);
	// void() ad_hogreham_painB4 =[ $painB4, ad_hogreham_painB5 ] {ad_monster_footstep(ad_FALSE); };
	self.state (102.0f, G->ad_hogreham_painB5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogreham.qc:236
void ad_hogreham_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB5);
	// void() ad_hogreham_painB5 =[ $painB5, ad_hogreham_painB6 ] {};
	game::self ().state (103.0f, G->ad_hogreham_painB6);
}

// ad/ad_mon_hogreham.qc:237
void ad_hogreham_painB6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB6);
	// void() ad_hogreham_painB6 =[ $painB6, ad_hogreham_painB7 ] {ad_ai_forward(2);};
	self.state (104.0f, G->ad_hogreham_painB7);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:238
void ad_hogreham_painB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB7);
	// void() ad_hogreham_painB7 =[ $painB7, ad_hogreham_painB8 ] {ad_ai_forward(2);};
	self.state (105.0f, G->ad_hogreham_painB8);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:239
void ad_hogreham_painB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB8);
	// void() ad_hogreham_painB8 =[ $painB8, ad_hogreham_painB9 ] {ad_ai_forward(2);};
	self.state (106.0f, G->ad_hogreham_painB9);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:240
void ad_hogreham_painB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB9);
	// void() ad_hogreham_painB9 =[ $painB9, ad_hogreham_painB10] {ad_ai_forward(2);};
	self.state (107.0f, G->ad_hogreham_painB10);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:241
void ad_hogreham_painB10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB10);
	// void() ad_hogreham_painB10=[ $painB10, ad_hogreham_painB11] {ad_ai_forward(2);};
	self.state (108.0f, G->ad_hogreham_painB11);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:242
void ad_hogreham_painB11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB11);
	// void() ad_hogreham_painB11=[ $painB11, ad_hogreham_painB12] {ad_ai_forward(2);};
	self.state (109.0f, G->ad_hogreham_painB12);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:243
void ad_hogreham_painB12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB12);
	// void() ad_hogreham_painB12=[ $painB12, ad_hogreham_painB13] {ad_ai_forward(2);};
	self.state (110.0f, G->ad_hogreham_painB13);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:244
void ad_hogreham_painB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB13);
	// void() ad_hogreham_painB13=[ $painB13, ad_hogreham_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	self.state (111.0f, G->ad_hogreham_run1);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogreham.qc:249
void ad_hogreham_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC1);
	// void() ad_hogreham_painC1 =[ $painC1, ad_hogreham_painC2 ] {ad_ai_pain(5);};
	game::self ().state (112.0f, G->ad_hogreham_painC2);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogreham.qc:250
void ad_hogreham_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC2);
	// void() ad_hogreham_painC2 =[ $painC2, ad_hogreham_painC3 ] {ad_ai_pain(2);};
	game::self ().state (113.0f, G->ad_hogreham_painC3);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_hogreham.qc:251
void ad_hogreham_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC3);
	// void() ad_hogreham_painC3 =[ $painC3, ad_hogreham_painC4 ] {};
	game::self ().state (114.0f, G->ad_hogreham_painC4);
}

// ad/ad_mon_hogreham.qc:252
void ad_hogreham_painC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC4);
	// void() ad_hogreham_painC4 =[ $painC4, ad_hogreham_painC5 ] {};
	game::self ().state (115.0f, G->ad_hogreham_painC5);
}

// ad/ad_mon_hogreham.qc:253
void ad_hogreham_painC5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC5);
	// void() ad_hogreham_painC5 =[ $painC5, ad_hogreham_painC6 ] {ad_hogreham_sound(3);}; // Ogre hits floor
	self.state (116.0f, G->ad_hogreham_painC6);
	qc::ad_hogreham_sound (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:254
void ad_hogreham_painC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC6);
	// void() ad_hogreham_painC6 =[ $painC6, ad_hogreham_painC7 ] {};
	game::self ().state (117.0f, G->ad_hogreham_painC7);
}

// ad/ad_mon_hogreham.qc:255
void ad_hogreham_painC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC7);
	// void() ad_hogreham_painC7 =[ $painC7, ad_hogreham_painC8 ] {};
	game::self ().state (118.0f, G->ad_hogreham_painC8);
}

// ad/ad_mon_hogreham.qc:256
void ad_hogreham_painC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC8);
	// void() ad_hogreham_painC8 =[ $painC8, ad_hogreham_painC9 ] {};
	game::self ().state (119.0f, G->ad_hogreham_painC9);
}

// ad/ad_mon_hogreham.qc:257
void ad_hogreham_painC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC9);
	// void() ad_hogreham_painC9 =[ $painC9, ad_hogreham_painC10 ] {};
	game::self ().state (120.0f, G->ad_hogreham_painC10);
}

// ad/ad_mon_hogreham.qc:258
void ad_hogreham_painC10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC10);
	// void() ad_hogreham_painC10=[ $painC10, ad_hogreham_painC11 ] {ad_monster_footstep(ad_FALSE);};
	self.state (121.0f, G->ad_hogreham_painC11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogreham.qc:259
void ad_hogreham_painC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC11);
	// void() ad_hogreham_painC11=[ $painC11, ad_hogreham_painC12 ] {};
	game::self ().state (122.0f, G->ad_hogreham_painC12);
}

// ad/ad_mon_hogreham.qc:260
void ad_hogreham_painC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC12);
	// void() ad_hogreham_painC12=[ $painC12, ad_hogreham_painC13 ] {};
	game::self ().state (123.0f, G->ad_hogreham_painC13);
}

// ad/ad_mon_hogreham.qc:261
void ad_hogreham_painC13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC13);
	// void() ad_hogreham_painC13=[ $painC13, ad_hogreham_painC14 ] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	self.state (124.0f, G->ad_hogreham_painC14);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:262
void ad_hogreham_painC14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC14);
	// void() ad_hogreham_painC14=[ $painC14, ad_hogreham_painC15 ] {ad_ai_forward(4);};
	self.state (125.0f, G->ad_hogreham_painC15);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:263
void ad_hogreham_painC15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC15);
	// void() ad_hogreham_painC15=[ $painC15, ad_hogreham_painC16 ] {ad_ai_forward(4);};
	self.state (126.0f, G->ad_hogreham_painC16);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:264
void ad_hogreham_painC16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC16);
	// void() ad_hogreham_painC16=[ $painC16, ad_hogreham_painC17 ] {ad_ai_forward(5);};
	self.state (127.0f, G->ad_hogreham_painC17);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_hogreham.qc:265
void ad_hogreham_painC17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC17);
	// void() ad_hogreham_painC17=[ $painC17, ad_hogreham_run1 ] {ad_ai_forward(4);};
	self.state (128.0f, G->ad_hogreham_run1);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:269
void ad_hogreham_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.65) ad_hogreham_painA1 ();
			if (self->lip < 0.649999976f)
			{
				qc::ad_hogreham_painA1 ();
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painB1 ();
				qc::ad_hogreham_painB1 ();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painC1 ();
				qc::ad_hogreham_painC1 ();
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.3;
				self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
				// ad_hogre_painC1 (); // Fall to ground
				qc::ad_hogre_painC1 ();
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogre_painB1 (); // Stagger backwards
			qc::ad_hogre_painB1 ();
		}
		// };
	}
}

// ad/ad_mon_hogreham.qc:308
void ad_hogreham_dieA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA1);
	// void() ad_hogreham_dieA1 =[ $deathA1, ad_hogreham_dieA2 ] {ad_ai_forward(14);};
	self.state (137.0f, G->ad_hogreham_dieA2);
	qc::ad_ai_forward (self, 14.0f);
}

// ad/ad_mon_hogreham.qc:309
void ad_hogreham_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA2);
	// void() ad_hogreham_dieA2 =[ $deathA2, ad_hogreham_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	game::self ().state (138.0f, G->ad_hogreham_dieA3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 14.0f);
}

// ad/ad_mon_hogreham.qc:310
void ad_hogreham_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA3);
	// void() ad_hogreham_dieA3 =[ $deathA3, ad_hogreham_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	game::self ().state (139.0f, G->ad_hogreham_dieA4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogreham.qc:312
void ad_hogreham_dieA4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA4);
	// void() ad_hogreham_dieA4 =[ $deathA4, ad_hogreham_dieA5 ] {ad_ai_forward(1);};
	self.state (140.0f, G->ad_hogreham_dieA5);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogreham.qc:313
void ad_hogreham_dieA5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA5);
	// void() ad_hogreham_dieA5 =[ $deathA5, ad_hogreham_dieA6 ] {ad_ai_forward(1);};
	self.state (141.0f, G->ad_hogreham_dieA6);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogreham.qc:314
void ad_hogreham_dieA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA6);
	// void() ad_hogreham_dieA6 =[ $deathA6, ad_hogreham_dieA7 ] {ad_ai_forward(1);};
	self.state (142.0f, G->ad_hogreham_dieA7);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogreham.qc:315
void ad_hogreham_dieA7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA7);
	// void() ad_hogreham_dieA7 =[ $deathA7, ad_hogreham_dieA8 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	self.state (143.0f, G->ad_hogreham_dieA8);
	qc::ad_hogreham_sound (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:316
void ad_hogreham_dieA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA8);
	// void() ad_hogreham_dieA8 =[ $deathA8, ad_hogreham_dieA9 ] {};
	game::self ().state (144.0f, G->ad_hogreham_dieA9);
}

// ad/ad_mon_hogreham.qc:317
void ad_hogreham_dieA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA9);
	// void() ad_hogreham_dieA9 =[ $deathA9, ad_hogreham_dieA10 ] {ad_monster_death_postcheck();};
	self.state (145.0f, G->ad_hogreham_dieA10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogreham.qc:318
void ad_hogreham_dieA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA10);
	// void() ad_hogreham_dieA10 =[ $deathA10, ad_hogreham_dieA10 ] {ad_monster_deadbody_check();};
	self.state (146.0f, G->ad_hogreham_dieA10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogreham.qc:321
void ad_hogreham_dieB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB1);
	// void() ad_hogreham_dieB1 =[ $deathB1, ad_hogreham_dieB2 ] {ad_ai_back(4);};
	self.state (147.0f, G->ad_hogreham_dieB2);
	qc::ad_ai_back (self, 4.0f);
}

// ad/ad_mon_hogreham.qc:322
void ad_hogreham_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB2);
	// void() ad_hogreham_dieB2 =[ $deathB2, ad_hogreham_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	game::self ().state (148.0f, G->ad_hogreham_dieB3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 10.0f);
}

// ad/ad_mon_hogreham.qc:323
void ad_hogreham_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB3);
	// void() ad_hogreham_dieB3 =[ $deathB3, ad_hogreham_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);};
	game::self ().state (149.0f, G->ad_hogreham_dieB4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 3.0f);
}

// ad/ad_mon_hogreham.qc:324
void ad_hogreham_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB4);
	const Ent self = game::self ();
	// void() ad_hogreham_dieB4 =[ $deathB4, ad_hogreham_dieB5 ] {ad_ai_back(1);
	self.state (150.0f, G->ad_hogreham_dieB5);
	qc::ad_ai_back (self, 1.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	self.set (&qfields::solid, 0.0f);
	if (!QI (self->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogreham.qc:326
void ad_hogreham_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB5);
	// void() ad_hogreham_dieB5 =[ $deathB5, ad_hogreham_dieB6 ] {};
	game::self ().state (151.0f, G->ad_hogreham_dieB6);
}

// ad/ad_mon_hogreham.qc:327
void ad_hogreham_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB6);
	// void() ad_hogreham_dieB6 =[ $deathB6, ad_hogreham_dieB7 ] {};
	game::self ().state (152.0f, G->ad_hogreham_dieB7);
}

// ad/ad_mon_hogreham.qc:328
void ad_hogreham_dieB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB7);
	// void() ad_hogreham_dieB7 =[ $deathB7, ad_hogreham_dieB8 ] {ad_ai_back(1);};
	self.state (153.0f, G->ad_hogreham_dieB8);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogreham.qc:329
void ad_hogreham_dieB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB8);
	// void() ad_hogreham_dieB8 =[ $deathB8, ad_hogreham_dieB9 ] {ad_ai_back(1);};
	self.state (154.0f, G->ad_hogreham_dieB9);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogreham.qc:330
void ad_hogreham_dieB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB9);
	// void() ad_hogreham_dieB9 =[ $deathB9, ad_hogreham_dieB10 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	self.state (155.0f, G->ad_hogreham_dieB10);
	qc::ad_hogreham_sound (self, 3.0f);
}

// ad/ad_mon_hogreham.qc:331
void ad_hogreham_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB10);
	// void() ad_hogreham_dieB10 =[ $deathB10, ad_hogreham_dieB11 ] {};
	game::self ().state (156.0f, G->ad_hogreham_dieB11);
}

// ad/ad_mon_hogreham.qc:332
void ad_hogreham_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB11);
	// void() ad_hogreham_dieB11 =[ $deathB11, ad_hogreham_dieB12 ] {};
	game::self ().state (157.0f, G->ad_hogreham_dieB12);
}

// ad/ad_mon_hogreham.qc:333
void ad_hogreham_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB12);
	// void() ad_hogreham_dieB12 =[ $deathB12, ad_hogreham_dieB13 ] {};
	game::self ().state (158.0f, G->ad_hogreham_dieB13);
}

// ad/ad_mon_hogreham.qc:334
void ad_hogreham_dieB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB13);
	// void() ad_hogreham_dieB13 =[ $deathB13, ad_hogreham_dieB14 ] {ad_monster_death_postcheck();};
	self.state (159.0f, G->ad_hogreham_dieB14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogreham.qc:335
void ad_hogreham_dieB14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB14);
	// void() ad_hogreham_dieB14 =[ $deathB14, ad_hogreham_dieB14 ] {ad_monster_deadbody_check();};
	self.state (160.0f, G->ad_hogreham_dieB14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogreham.qc:338
void ad_hogreham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.5) ad_hogreham_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			qc::ad_hogreham_dieA1 (game::self ());
			// };
			return;
		}
		// else ad_hogreham_dieB1();
		qc::ad_hogreham_dieB1 (game::self ());
	}
	// };
}

// ad/ad_mon_hogreham.qc:352
void ad_hogreham_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_sound);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_VOICE, "ogre/ham_swipe.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 4.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ham_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_hogreham.qc:364
void ad_hogreham_wakeup1a (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup1a);
	// void() ad_hogreham_wakeup1a =[ $smash7,  ad_hogreham_wakeup2a ] {ad_monster_sightsound();};
	self.state (48.0f, G->ad_hogreham_wakeup2a);
	qc::ad_monster_sightsound (self);
}

// ad/ad_mon_hogreham.qc:365
void ad_hogreham_wakeup2a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup2a);
	// void() ad_hogreham_wakeup2a =[ $smash6,  ad_hogreham_wakeup3a ] {};
	game::self ().state (47.0f, G->ad_hogreham_wakeup3a);
}

// ad/ad_mon_hogreham.qc:366
void ad_hogreham_wakeup3a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup3a);
	// void() ad_hogreham_wakeup3a =[ $smash8,  ad_hogreham_wakeup4a ] {};
	game::self ().state (49.0f, G->ad_hogreham_wakeup4a);
}

// ad/ad_mon_hogreham.qc:367
void ad_hogreham_wakeup4a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup4a);
	// void() ad_hogreham_wakeup4a =[ $smash9,  ad_hogreham_wakeup5a ] {};
	game::self ().state (50.0f, G->ad_hogreham_wakeup5a);
}

// ad/ad_mon_hogreham.qc:368
void ad_hogreham_wakeup5a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup5a);
	// void() ad_hogreham_wakeup5a =[ $smash10,  ad_hogreham_wakeup6a ] {};
	game::self ().state (51.0f, G->ad_hogreham_wakeup6a);
}

// ad/ad_mon_hogreham.qc:369
void ad_hogreham_wakeup6a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup6a);
	// void() ad_hogreham_wakeup6a =[ $smash11,  ad_hogreham_wakeup7a ] {};
	game::self ().state (52.0f, G->ad_hogreham_wakeup7a);
}

// ad/ad_mon_hogreham.qc:370
void ad_hogreham_wakeup7a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup7a);
	// void() ad_hogreham_wakeup7a =[ $smash12,  ad_hogreham_wakeup8a ] {};
	game::self ().state (53.0f, G->ad_hogreham_wakeup8a);
}

// ad/ad_mon_hogreham.qc:371
void ad_hogreham_wakeup8a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup8a);
	// void() ad_hogreham_wakeup8a =[ $smash13,  ad_hogreham_wakeup9a ] {};
	game::self ().state (54.0f, G->ad_hogreham_wakeup9a);
}

// ad/ad_mon_hogreham.qc:372
void ad_hogreham_wakeup9a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup9a);
	// void() ad_hogreham_wakeup9a =[ $smash14,  ad_hogreham_run1 ] {};
	game::self ().state (55.0f, G->ad_hogreham_run1);
}

// ad/ad_mon_hogreham.qc:385
void ad_monster_hogreham ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogreham);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreHammer) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogreham.mdl";  // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogreham_mdl);
	// self.ad_headmdl = "progs/h_hogreham.mdl";  // Large head
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogreham_mdl);
	// self.ad_gib1mdl = "progs/w_ogreham.mdl";  // Ogre Hammer (3 skins)
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_ogreham_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);  // Death sound
	bi::precache_sound (self->ad_death_sound);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);  // Pain
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ham_swipe.wav"); // hammer swipe
	bi::precache_sound (qstr::ogre_ham_swipe_wav);
	// precache_sound ("ogre/ham_hit.wav"); // hammer hit ground
	bi::precache_sound (qstr::ogre_ham_hit_wav);
	// precache_sound ("ogre/ham_wave.wav"); // hammer shockwave
	bi::precache_sound (qstr::ogre_ham_wave_wav);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound (self.ad_meleehitsound); // hammer hit
	bi::precache_sound (self->ad_meleehitsound);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 300;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 300.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.ad_gib1skin = 1;
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
		// else {
		// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	}
	else
	{
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
		}
		// self.ad_gib4mdl = "";
	}
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 100;
	self.set (&qfields::ad_pain_flinch, 100.0f);
	// self.ad_pain_timeout = 2;  // High pain resistance
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_longanim = ad_FALSE;
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Hammer range
	self.set (&qfields::ad_meleerange, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_movespeed = 0;      // Cannot be turret
	self.set (&qfields::ad_movespeed, 0.0f);
	// self.ad_deathstring = " was pulverized by a Hammer Ogre\n";
	self.set (&qfields::ad_deathstring, qstr::was_pulverized_by_a_hammer_ogre);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreHamCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreHamCheckAttack);
	// self.ad_th_stand = ad_hogreham_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogreham_stand1);
	// self.ad_th_walk = ad_hogreham_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogreham_walk1);
	// self.ad_th_run = ad_hogreham_run1;
	self.set (&qfields::ad_th_run, G->ad_hogreham_run1);
	// self.ad_th_die = ad_hogreham_die;
	self.set (&qfields::ad_th_die, G->ad_hogreham_die);
	// self.ad_th_melee = ad_hogreham_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogreham_melee);
	// self.ad_th_missile = ad_hogreham_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogreham_shoot1);
	// self.ad_th_pain = ad_hogreham_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogreham_pain);
	// self.ad_th_wakeup = ad_hogreham_wakeup1a;
	self.set (&qfields::ad_th_wakeup, G->ad_hogreham_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 4.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREHAM; // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGREHAM);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogreham_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand1 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand2 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand3 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand4 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand5 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand6 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand7 ();
	QCPP_DONEG ();
}
void ad_hogreham_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_stand8 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk1 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk2 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk3 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk4 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk5 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk6 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk7 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk8 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk9 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk10 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk11 ();
	QCPP_DONEG ();
}
void ad_hogreham_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_walk12 ();
	QCPP_DONEG ();
}
void ad_hogreham_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run1 ();
	QCPP_DONEG ();
}
void ad_hogreham_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run2 ();
	QCPP_DONEG ();
}
void ad_hogreham_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run3 ();
	QCPP_DONEG ();
}
void ad_hogreham_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run4 ();
	QCPP_DONEG ();
}
void ad_hogreham_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run5 ();
	QCPP_DONEG ();
}
void ad_hogreham_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run6 ();
	QCPP_DONEG ();
}
void ad_hogreham_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run7 ();
	QCPP_DONEG ();
}
void ad_hogreham_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_run8 ();
	QCPP_DONEG ();
}
void ad_hogreham_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing6 ();
	QCPP_DONEG ();
}
void ad_hogreham_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_swing14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash10 ();
	QCPP_DONEG ();
}
void ad_hogreham_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash11 ();
	QCPP_DONEG ();
}
void ad_hogreham_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash12 ();
	QCPP_DONEG ();
}
void ad_hogreham_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam13 ();
	QCPP_DONEG ();
}
void ad_hogreham_slam14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_slam15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam15 ();
	QCPP_DONEG ();
}
void ad_hogreham_slam16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam16 ();
	QCPP_DONEG ();
}
void ad_hogreham_slam17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_slam17 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_shoot7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_shoot7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painA1 ();
	QCPP_DONEG ();
}
void ad_hogreham_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painA2 ();
	QCPP_DONEG ();
}
void ad_hogreham_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painA3 ();
	QCPP_DONEG ();
}
void ad_hogreham_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painA4 ();
	QCPP_DONEG ();
}
void ad_hogreham_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painA5 ();
	QCPP_DONEG ();
}
void ad_hogreham_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB1 ();
	QCPP_DONEG ();
}
void ad_hogreham_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB2 ();
	QCPP_DONEG ();
}
void ad_hogreham_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB3 ();
	QCPP_DONEG ();
}
void ad_hogreham_painB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB5 ();
	QCPP_DONEG ();
}
void ad_hogreham_painB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC1 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC2 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC3 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC4 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC6 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC7 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC8 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC9 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC11 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC12 ();
	QCPP_DONEG ();
}
void ad_hogreham_painC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC15 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC16 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_painC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_painC17 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogreham_dieA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA2 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA3 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA8 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieA10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB2 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB3 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB4 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB5 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB6 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB10 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB11 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB12 ();
	QCPP_DONEG ();
}
void ad_hogreham_dieB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_dieB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_dieB14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_die ();
	QCPP_DONEG ();
}
void ad_hogreham_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hogreham_wakeup1a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup1a (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_wakeup2a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup2a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup3a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup3a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup4a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup4a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup5a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup5a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup6a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup6a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup7a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup7a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup8a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup8a ();
	QCPP_DONEG ();
}
void ad_hogreham_wakeup9a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_wakeup9a ();
	QCPP_DONEG ();
}
void ad_monster_hogreham ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogreham ();
	QCPP_DONEG ();
}
} // namespace qct
