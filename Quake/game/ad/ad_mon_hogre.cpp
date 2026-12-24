// ad_mon_hogre.cpp -- the game code of QuakeC's ad/ad_mon_hogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_ogre.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogre.h"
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
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogre_stand1 = 16066;
constexpr int ad_hogre_stand2 = 16067;
constexpr int ad_hogre_stand3 = 16068;
constexpr int ad_hogre_stand4 = 16069;
constexpr int ad_hogre_stand5 = 16070;
constexpr int ad_hogre_stand6 = 16071;
constexpr int ad_hogre_stand7 = 16072;
constexpr int ad_hogre_stand8 = 16073;
constexpr int ad_hogre_walkB1 = 16074;
constexpr int ad_hogre_walkB2 = 16075;
constexpr int ad_hogre_walkB3 = 16076;
constexpr int ad_hogre_walkB4 = 16077;
constexpr int ad_hogre_walkB5 = 16078;
constexpr int ad_hogre_walkB6 = 16079;
constexpr int ad_hogre_walkB7 = 16080;
constexpr int ad_hogre_walkB8 = 16081;
constexpr int ad_hogre_walkB9 = 16082;
constexpr int ad_hogre_walkB10 = 16083;
constexpr int ad_hogre_walkB11 = 16084;
constexpr int ad_hogre_walkB12 = 16085;
constexpr int ad_hogre_walk1 = 16086;
constexpr int ad_hogre_walk2 = 16087;
constexpr int ad_hogre_walk3 = 16088;
constexpr int ad_hogre_walk4 = 16089;
constexpr int ad_hogre_walk5 = 16090;
constexpr int ad_hogre_walk6 = 16091;
constexpr int ad_hogre_walk7 = 16092;
constexpr int ad_hogre_walk8 = 16093;
constexpr int ad_hogre_walk9 = 16094;
constexpr int ad_hogre_walk10 = 16095;
constexpr int ad_hogre_walk11 = 16096;
constexpr int ad_hogre_walk12 = 16097;
constexpr int ad_hogre_run1 = 16098;
constexpr int ad_hogre_run2 = 16099;
constexpr int ad_hogre_run3 = 16100;
constexpr int ad_hogre_run4 = 16101;
constexpr int ad_hogre_run5 = 16102;
constexpr int ad_hogre_run6 = 16103;
constexpr int ad_hogre_run7 = 16104;
constexpr int ad_hogre_run8 = 16105;
constexpr int ad_hogre_swing1 = 16106;
constexpr int ad_hogre_swing2 = 16107;
constexpr int ad_hogre_swing3 = 16108;
constexpr int ad_hogre_swing4 = 16109;
constexpr int ad_hogre_swing5 = 16110;
constexpr int ad_hogre_swing6 = 16111;
constexpr int ad_hogre_swing7 = 16112;
constexpr int ad_hogre_swing8 = 16113;
constexpr int ad_hogre_swing9 = 16114;
constexpr int ad_hogre_swing10 = 16115;
constexpr int ad_hogre_swing11 = 16116;
constexpr int ad_hogre_swing12 = 16117;
constexpr int ad_hogre_swing13 = 16118;
constexpr int ad_hogre_swing14 = 16119;
constexpr int ad_hogre_smash1 = 16120;
constexpr int ad_hogre_smash2 = 16121;
constexpr int ad_hogre_smash3 = 16122;
constexpr int ad_hogre_smash4 = 16123;
constexpr int ad_hogre_smash5 = 16124;
constexpr int ad_hogre_smash6 = 16125;
constexpr int ad_hogre_smash7 = 16126;
constexpr int ad_hogre_smash8 = 16127;
constexpr int ad_hogre_smash9 = 16128;
constexpr int ad_hogre_smash10 = 16129;
constexpr int ad_hogre_smash11 = 16130;
constexpr int ad_hogre_smash12 = 16131;
constexpr int ad_hogre_smash13 = 16132;
constexpr int ad_hogre_smash14 = 16133;
constexpr int ad_hogre_thrust1 = 16134;
constexpr int ad_hogre_thrust2 = 16135;
constexpr int ad_hogre_thrust3 = 16136;
constexpr int ad_hogre_thrust4 = 16137;
constexpr int ad_hogre_thrust5 = 16138;
constexpr int ad_hogre_thrust6 = 16139;
constexpr int ad_hogre_thrust7 = 16140;
constexpr int ad_hogre_thrust8 = 16141;
constexpr int ad_hogre_thrust9 = 16142;
constexpr int ad_hogre_thrust10 = 16143;
constexpr int ad_hogre_thrust11 = 16144;
constexpr int ad_hogre_thrust12 = 16145;
constexpr int ad_hogre_thrust13 = 16146;
constexpr int ad_hogre_thrust14 = 16147;
constexpr int ad_hogre_melee = 16148;
constexpr int ad_hogre_shoot1 = 16149;
constexpr int ad_hogre_shoot2 = 16150;
constexpr int ad_hogre_shoot3 = 16151;
constexpr int ad_hogre_shoot4 = 16152;
constexpr int ad_hogre_shoot5 = 16153;
constexpr int ad_hogre_shoot6 = 16154;
constexpr int ad_hogre_shoot7 = 16155;
constexpr int ad_hogre_painA1 = 16156;
constexpr int ad_hogre_painA2 = 16157;
constexpr int ad_hogre_painA3 = 16158;
constexpr int ad_hogre_painA4 = 16159;
constexpr int ad_hogre_painA5 = 16160;
constexpr int ad_hogre_painB1 = 16161;
constexpr int ad_hogre_painB2 = 16162;
constexpr int ad_hogre_painB3 = 16163;
constexpr int ad_hogre_painB4 = 16164;
constexpr int ad_hogre_painB5 = 16165;
constexpr int ad_hogre_painB6 = 16166;
constexpr int ad_hogre_painB7 = 16167;
constexpr int ad_hogre_painB8 = 16168;
constexpr int ad_hogre_painB9 = 16169;
constexpr int ad_hogre_painB10 = 16170;
constexpr int ad_hogre_painB11 = 16171;
constexpr int ad_hogre_painB12 = 16172;
constexpr int ad_hogre_painB13 = 16173;
constexpr int ad_hogre_painC1 = 16174;
constexpr int ad_hogre_painC2 = 16175;
constexpr int ad_hogre_painC3 = 16176;
constexpr int ad_hogre_painC4 = 16177;
constexpr int ad_hogre_painC5 = 16178;
constexpr int ad_hogre_painC6 = 16179;
constexpr int ad_hogre_painC7 = 16180;
constexpr int ad_hogre_painC8 = 16181;
constexpr int ad_hogre_painC9 = 16182;
constexpr int ad_hogre_painC10 = 16183;
constexpr int ad_hogre_painC11 = 16184;
constexpr int ad_hogre_painC12 = 16185;
constexpr int ad_hogre_painC13 = 16186;
constexpr int ad_hogre_painC14 = 16187;
constexpr int ad_hogre_painC15 = 16188;
constexpr int ad_hogre_painC16 = 16189;
constexpr int ad_hogre_painC17 = 16190;
constexpr int ad_hogre_pain = 16191;
constexpr int ad_hogre_dieS1 = 16192;
constexpr int ad_hogre_dieS2 = 16193;
constexpr int ad_hogre_dieS3 = 16194;
constexpr int ad_hogre_dieS4 = 16195;
constexpr int ad_hogre_dieS5 = 16196;
constexpr int ad_hogre_dieS6 = 16197;
constexpr int ad_hogre_dieS7 = 16198;
constexpr int ad_hogre_dieS8 = 16199;
constexpr int ad_hogre_dieS9 = 16200;
constexpr int ad_hogre_dieS10 = 16201;
constexpr int ad_hogre_dieA1 = 16202;
constexpr int ad_hogre_dieA2 = 16203;
constexpr int ad_hogre_dieA3 = 16204;
constexpr int ad_hogre_dieA4 = 16205;
constexpr int ad_hogre_dieA5 = 16206;
constexpr int ad_hogre_dieA6 = 16207;
constexpr int ad_hogre_dieA7 = 16208;
constexpr int ad_hogre_dieA8 = 16209;
constexpr int ad_hogre_dieA9 = 16210;
constexpr int ad_hogre_dieA10 = 16211;
constexpr int ad_hogre_dieB1 = 16212;
constexpr int ad_hogre_dieB2 = 16213;
constexpr int ad_hogre_dieB3 = 16214;
constexpr int ad_hogre_dieB4 = 16215;
constexpr int ad_hogre_dieB5 = 16216;
constexpr int ad_hogre_dieB6 = 16217;
constexpr int ad_hogre_dieB7 = 16218;
constexpr int ad_hogre_dieB8 = 16219;
constexpr int ad_hogre_dieB9 = 16220;
constexpr int ad_hogre_dieB10 = 16221;
constexpr int ad_hogre_dieB11 = 16222;
constexpr int ad_hogre_dieB12 = 16223;
constexpr int ad_hogre_dieB13 = 16224;
constexpr int ad_hogre_dieB14 = 16225;
constexpr int ad_hogre_die = 16226;
constexpr int ad_hogre_sound = 16227;
constexpr int ad_hogre_wakeup1a = 16228;
constexpr int ad_hogre_wakeup2a = 16229;
constexpr int ad_hogre_wakeup3a = 16230;
constexpr int ad_hogre_wakeup4a = 16231;
constexpr int ad_hogre_wakeup5a = 16232;
constexpr int ad_hogre_wakeup6a = 16233;
constexpr int ad_hogre_wakeup7a = 16234;
constexpr int ad_hogre_wakeup8a = 16235;
constexpr int ad_hogre_wakeup9a = 16236;
constexpr int ad_hogre_wakeup1b = 16237;
constexpr int ad_hogre_wakeup2b = 16238;
constexpr int ad_hogre_wakeup3b = 16239;
constexpr int ad_hogre_wakeup4b = 16240;
constexpr int ad_hogre_wakeup5b = 16241;
constexpr int ad_hogre_wakeup6b = 16242;
constexpr int ad_hogre_wakeup7b = 16243;
constexpr int ad_hogre_wakeup8b = 16244;
constexpr int ad_hogre_wakeup9b = 16245;
constexpr int ad_hogre_wakeup1 = 16246;
constexpr int ad_monster_hogre = 16247;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogleap_wav {69220}; // "ogre/ogleap.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogre_mdl {69222}; // "progs/h_hogre.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_hogre_mdl {69221}; // "progs/mon_hogre.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_w_chainsaw_mdl {68741}; // "progs/w_chainsaw.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm was_blown_up_by_an_ogre {69223}; // " was blown up by an Ogre Hunter\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogre.qc:84
void ad_hogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand1);
	// void() ad_hogre_stand1 =[ $stand1, ad_hogre_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_hogre_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:85
void ad_hogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand2);
	// void() ad_hogre_stand2 =[ $stand2, ad_hogre_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_hogre_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:86
void ad_hogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand3);
	// void() ad_hogre_stand3 =[ $stand3, ad_hogre_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_hogre_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:87
void ad_hogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand4);
	// void() ad_hogre_stand4 =[ $stand4, ad_hogre_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_hogre_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:88
void ad_hogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand5);
	// void() ad_hogre_stand5 =[ $stand5, ad_hogre_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_hogre_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:89
void ad_hogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand6);
	// void() ad_hogre_stand6 =[ $stand6, ad_hogre_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_hogre_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:90
void ad_hogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand7);
	// void() ad_hogre_stand7 =[ $stand7, ad_hogre_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_hogre_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:91
void ad_hogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand8);
	// void() ad_hogre_stand8 =[ $stand8, ad_hogre_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_hogre_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogre.qc:94
void ad_hogre_walkB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB1);
	// void() ad_hogre_walkB1 =[ $walkB1, ad_hogre_walkB2 ] {ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_hogre_walkB2);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:95
void ad_hogre_walkB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB2);
	// void() ad_hogre_walkB2 =[ $walkB2, ad_hogre_walkB3 ] {ad_ai_walk(6);};
	game::self ().state (21.0f, G->ad_hogre_walkB3);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogre.qc:96
void ad_hogre_walkB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB3);
	// void() ad_hogre_walkB3 =[ $walkB3, ad_hogre_walkB4 ] {ad_monster_idle_sound(); ad_ai_walk(6);};
	game::self ().state (22.0f, G->ad_hogre_walkB4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogre.qc:97
void ad_hogre_walkB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB4);
	// void() ad_hogre_walkB4 =[ $walkB4, ad_hogre_walkB5 ] {ad_ai_walk(4);};
	game::self ().state (23.0f, G->ad_hogre_walkB5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:98
void ad_hogre_walkB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB5);
	// void() ad_hogre_walkB5 =[ $walkB5, ad_hogre_walkB6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	game::self ().state (24.0f, G->ad_hogre_walkB6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogre.qc:99
void ad_hogre_walkB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB6);
	// void() ad_hogre_walkB6 =[ $walkB6, ad_hogre_walkB7 ] {ad_ai_walk(0);};
	game::self ().state (25.0f, G->ad_hogre_walkB7);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogre.qc:100
void ad_hogre_walkB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB7);
	// void() ad_hogre_walkB7 =[ $walkB7, ad_hogre_walkB8 ] {ad_ai_walk(6);};
	game::self ().state (26.0f, G->ad_hogre_walkB8);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogre.qc:101
void ad_hogre_walkB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB8);
	// void() ad_hogre_walkB8 =[ $walkB8, ad_hogre_walkB9 ] {ad_ai_walk(7); ad_hogre_sound(1);};
	game::self ().state (27.0f, G->ad_hogre_walkB9);
	qc::ad_ai_walk (7.0f);
	qc::ad_hogre_sound (game::self (), 1.0f);
}

// ad/ad_mon_hogre.qc:102
void ad_hogre_walkB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB9);
	// void() ad_hogre_walkB9 =[ $walkB9, ad_hogre_walkB10 ] {ad_ai_walk(6);};
	game::self ().state (28.0f, G->ad_hogre_walkB10);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogre.qc:103
void ad_hogre_walkB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB10);
	// void() ad_hogre_walkB10=[ $walkB10, ad_hogre_walkB11 ] {ad_ai_walk(2);};
	game::self ().state (29.0f, G->ad_hogre_walkB11);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hogre.qc:104
void ad_hogre_walkB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB11);
	// void() ad_hogre_walkB11=[ $walkB11, ad_hogre_walkB12 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(0);};
	game::self ().state (30.0f, G->ad_hogre_walkB12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogre.qc:105
void ad_hogre_walkB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB12);
	// void() ad_hogre_walkB12=[ $walkB12, ad_hogre_walk1 ] {ad_ai_walk(4);};
	game::self ().state (31.0f, G->ad_hogre_walk1);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:108
void ad_hogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk1);
	// void() ad_hogre_walk1 =[ $walk1,  ad_hogre_walk2 ] {ad_ai_walk(4);};
	game::self ().state (8.0f, G->ad_hogre_walk2);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:109
void ad_hogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk2);
	// void() ad_hogre_walk2 =[ $walk2,  ad_hogre_walk3 ] {ad_ai_walk(4);};
	game::self ().state (9.0f, G->ad_hogre_walk3);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:110
void ad_hogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk3);
	// void() ad_hogre_walk3 =[ $walk3,  ad_hogre_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	game::self ().state (10.0f, G->ad_hogre_walk4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:111
void ad_hogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk4);
	// void() ad_hogre_walk4 =[ $walk4,  ad_hogre_walk5 ] {ad_ai_walk(4);};
	game::self ().state (11.0f, G->ad_hogre_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:112
void ad_hogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk5);
	// void() ad_hogre_walk5 =[ $walk5,  ad_hogre_walk6 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_hogre_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:113
void ad_hogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk6);
	// void() ad_hogre_walk6 =[ $walk6,  ad_hogre_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_hogre_walk7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:114
void ad_hogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk7);
	// void() ad_hogre_walk7 =[ $walk7,  ad_hogre_walk8 ] {ad_ai_walk(4);};
	game::self ().state (14.0f, G->ad_hogre_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:115
void ad_hogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk8);
	// void() ad_hogre_walk8 =[ $walk8,  ad_hogre_walk9 ] {ad_ai_walk(4);};
	game::self ().state (15.0f, G->ad_hogre_walk9);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:116
void ad_hogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk9);
	bool t0;
	// void() ad_hogre_walk9 =[ $walk9,  ad_hogre_walk10] {ad_ai_walk(4); if (random() < 0.1) ad_hogre_sound(1);};
	game::self ().state (16.0f, G->ad_hogre_walk10);
	qc::ad_ai_walk (4.0f);
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogre_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogre.qc:117
void ad_hogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk10);
	// void() ad_hogre_walk10 =[ $walk10, ad_hogre_walk11] {ad_ai_walk(4);};
	game::self ().state (17.0f, G->ad_hogre_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:118
void ad_hogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk11);
	// void() ad_hogre_walk11 =[ $walk11, ad_hogre_walk12] {ad_ai_walk(3);};
	game::self ().state (18.0f, G->ad_hogre_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hogre.qc:119
void ad_hogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk12);
	float t0;
	// void() ad_hogre_walk12 =[ $walk12, ad_hogre_walk1 ] {ad_monster_footstep(ad_FALSE);
	game::self ().state (19.0f, G->ad_hogre_walk1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogre_walkB1;   // Alternative walk
	t0 = qbi::random () < 0.0500000007f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_hogre_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:124
void ad_hogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run1);
	// void() ad_hogre_run1 =[ $run1,  ad_hogre_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	game::self ().state (32.0f, G->ad_hogre_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogre.qc:125
void ad_hogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run2);
	// void() ad_hogre_run2 =[ $run2,  ad_hogre_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	game::self ().state (33.0f, G->ad_hogre_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogre.qc:126
void ad_hogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run3);
	// void() ad_hogre_run3 =[ $run3,  ad_hogre_run4 ] {ad_ai_run(13);};
	game::self ().state (34.0f, G->ad_hogre_run4);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogre.qc:127
void ad_hogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run4);
	// void() ad_hogre_run4 =[ $run4,  ad_hogre_run5 ] {ad_ai_run(13);};
	game::self ().state (35.0f, G->ad_hogre_run5);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogre.qc:128
void ad_hogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run5);
	// void() ad_hogre_run5 =[ $run5,  ad_hogre_run6 ] {ad_ai_run(8);};
	game::self ().state (36.0f, G->ad_hogre_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogre.qc:129
void ad_hogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run6);
	// void() ad_hogre_run6 =[ $run6,  ad_hogre_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	game::self ().state (37.0f, G->ad_hogre_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_hogre.qc:130
void ad_hogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run7);
	// void() ad_hogre_run7 =[ $run7,  ad_hogre_run8 ] {ad_ai_run(18);};
	game::self ().state (38.0f, G->ad_hogre_run8);
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_hogre.qc:131
void ad_hogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run8);
	// void() ad_hogre_run8 =[ $run8,  ad_hogre_run1 ] {ad_ai_run(13);};
	game::self ().state (39.0f, G->ad_hogre_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogre.qc:136
void ad_hogre_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing1);
	// void() ad_hogre_swing1 =[ $swing1, ad_hogre_swing2 ] {ad_ai_charge(10);ad_hogre_sound(2);};
	self.state (40.0f, G->ad_hogre_swing2);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_hogre_sound (self, 2.0f);
}

// ad/ad_mon_hogre.qc:137
void ad_hogre_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing2);
	// void() ad_hogre_swing2 =[ $swing2, ad_hogre_swing3 ] {ad_ai_charge(10);};
	self.state (41.0f, G->ad_hogre_swing3);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_hogre.qc:138
void ad_hogre_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing3);
	// void() ad_hogre_swing3 =[ $swing3, ad_hogre_swing4 ] {ad_ai_charge(6);};
	self.state (42.0f, G->ad_hogre_swing4);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hogre.qc:139
void ad_hogre_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing4);
	// void() ad_hogre_swing4 =[ $swing4, ad_hogre_swing5 ] {ad_ai_charge(6);};
	self.state (43.0f, G->ad_hogre_swing5);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hogre.qc:140
void ad_hogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing5);
	float t0, t1;
	// void() ad_hogre_swing5 =[ $swing5, ad_hogre_swing6 ] {ad_ai_charge(7); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	game::self ().state (44.0f, G->ad_hogre_swing6);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571072, t0);
}

// ad/ad_mon_hogre.qc:141
void ad_hogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing6);
	float t0, t1;
	// void() ad_hogre_swing6 =[ $swing6, ad_hogre_swing7 ] {ad_ai_forward(7); ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (45.0f, G->ad_hogre_swing7);
	qc::ad_ai_forward (game::self (), 7.0f);
	qc::ad_chainsaw (200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571085, t0);
}

// ad/ad_mon_hogre.qc:142
void ad_hogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing7);
	float t0, t1;
	// void() ad_hogre_swing7 =[ $swing7, ad_hogre_swing8 ] {ad_ai_forward(4); ad_chainsaw(0,1);ad_monster_footstep(ad_FALSE); self.angles_y = self.angles_y + random()
	game::self ().state (46.0f, G->ad_hogre_swing8);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571100, t0);
}

// ad/ad_mon_hogre.qc:143
void ad_hogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing8);
	float t0, t1;
	// void() ad_hogre_swing8 =[ $swing8, ad_hogre_swing9 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (47.0f, G->ad_hogre_swing9);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571113, t0);
}

// ad/ad_mon_hogre.qc:144
void ad_hogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing9);
	float t0, t1;
	// void() ad_hogre_swing9 =[ $swing9, ad_hogre_swing10 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (48.0f, G->ad_hogre_swing10);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571126, t0);
}

// ad/ad_mon_hogre.qc:145
void ad_hogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing10);
	float t0, t1;
	// void() ad_hogre_swing10=[ $swing10, ad_hogre_swing11 ] {ad_ai_forward(4); ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (49.0f, G->ad_hogre_swing11);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (-200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571139, t0);
}

// ad/ad_mon_hogre.qc:146
void ad_hogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing11);
	float t0, t1;
	// void() ad_hogre_swing11=[ $swing11, ad_hogre_swing12 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (50.0f, G->ad_hogre_swing12);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571152, t0);
}

// ad/ad_mon_hogre.qc:147
void ad_hogre_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing12);
	// void() ad_hogre_swing12=[ $swing12, ad_hogre_swing13 ] {ad_ai_face();};
	self.state (51.0f, G->ad_hogre_swing13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:148
void ad_hogre_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing13);
	// void() ad_hogre_swing13=[ $swing13, ad_hogre_swing14 ] {ad_ai_face();};
	self.state (52.0f, G->ad_hogre_swing14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:149
void ad_hogre_swing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing14);
	// void() ad_hogre_swing14=[ $swing14, ad_hogre_run1 ] {ad_ai_face();};
	self.state (53.0f, G->ad_hogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:152
void ad_hogre_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash1);
	// void() ad_hogre_smash1 =[ $smash1, ad_hogre_smash2 ] {ad_ai_charge(9);ad_hogre_sound(2);};
	self.state (54.0f, G->ad_hogre_smash2);
	qc::ad_ai_charge (self, 9.0f);
	qc::ad_hogre_sound (self, 2.0f);
}

// ad/ad_mon_hogre.qc:153
void ad_hogre_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash2);
	// void() ad_hogre_smash2 =[ $smash2, ad_hogre_smash3 ] {ad_ai_charge(9);};
	self.state (55.0f, G->ad_hogre_smash3);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hogre.qc:154
void ad_hogre_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash3);
	// void() ad_hogre_smash3 =[ $smash3, ad_hogre_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(9);};
	self.state (56.0f, G->ad_hogre_smash4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hogre.qc:155
void ad_hogre_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash4);
	// void() ad_hogre_smash4 =[ $smash4, ad_hogre_smash5 ] {ad_ai_charge(12);};
	self.state (57.0f, G->ad_hogre_smash5);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogre.qc:156
void ad_hogre_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash5);
	// void() ad_hogre_smash5 =[ $smash5, ad_hogre_smash6 ] {ad_ai_charge(12);};
	self.state (58.0f, G->ad_hogre_smash6);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogre.qc:157
void ad_hogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash6);
	bool t0;
	// void() ad_hogre_smash6 =[ $smash6, ad_hogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	game::self ().state (59.0f, G->ad_hogre_smash7);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 5.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:158
void ad_hogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash7);
	bool t0;
	// void() ad_hogre_smash7 =[ $smash7, ad_hogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	game::self ().state (60.0f, G->ad_hogre_smash8);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 5.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:159
void ad_hogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash8);
	float t0;
	// void() ad_hogre_smash8 =[ $smash8, ad_hogre_smash9 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALSE
	game::self ().state (61.0f, G->ad_hogre_smash9);
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:160
void ad_hogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash9);
	float t0;
	// void() ad_hogre_smash9 =[ $smash9, ad_hogre_smash10 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALS
	game::self ().state (62.0f, G->ad_hogre_smash10);
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:161
void ad_hogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash10);
	float t0;
	// void() ad_hogre_smash10=[ $smash10, ad_hogre_smash11 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	game::self ().state (63.0f, G->ad_hogre_smash11);
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:162
void ad_hogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash11);
	float t0, t1;
	// void() ad_hogre_smash11=[ $smash11, ad_hogre_smash12 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	game::self ().state (64.0f, G->ad_hogre_smash12);
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_hogre.qc:164
void ad_hogre_smash12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash12);
	// void() ad_hogre_smash12=[ $smash12, ad_hogre_smash13 ] {ad_ai_face();};
	self.state (65.0f, G->ad_hogre_smash13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:165
void ad_hogre_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash13);
	// void() ad_hogre_smash13=[ $smash13, ad_hogre_smash14 ] {ad_ai_face();};
	self.state (66.0f, G->ad_hogre_smash14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:166
void ad_hogre_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash14);
	// void() ad_hogre_smash14=[ $smash14, ad_hogre_run1 ] {ad_ai_face();};
	self.state (67.0f, G->ad_hogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:169
void ad_hogre_thrust1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust1);
	// void() ad_hogre_thrust1 =[ $thrust1, ad_hogre_thrust2 ] {ad_ai_charge(12);ad_hogre_sound(2);};
	self.state (68.0f, G->ad_hogre_thrust2);
	qc::ad_ai_charge (self, 12.0f);
	qc::ad_hogre_sound (self, 2.0f);
}

// ad/ad_mon_hogre.qc:170
void ad_hogre_thrust2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust2);
	// void() ad_hogre_thrust2 =[ $thrust2, ad_hogre_thrust3 ] {ad_ai_charge(12);};
	self.state (69.0f, G->ad_hogre_thrust3);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogre.qc:171
void ad_hogre_thrust3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust3);
	// void() ad_hogre_thrust3 =[ $thrust3, ad_hogre_thrust4 ] {ad_ai_charge(15);};
	self.state (70.0f, G->ad_hogre_thrust4);
	qc::ad_ai_charge (self, 15.0f);
}

// ad/ad_mon_hogre.qc:172
void ad_hogre_thrust4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust4);
	// void() ad_hogre_thrust4 =[ $thrust4, ad_hogre_thrust5 ] {ad_ai_charge(7);};
	self.state (71.0f, G->ad_hogre_thrust5);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_hogre.qc:173
void ad_hogre_thrust5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust5);
	// void() ad_hogre_thrust5 =[ $thrust5, ad_hogre_thrust6 ] {ad_ai_charge(14);ad_monster_footstep(ad_FALSE);};
	self.state (72.0f, G->ad_hogre_thrust6);
	qc::ad_ai_charge (self, 14.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:174
void ad_hogre_thrust6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust6);
	// void() ad_hogre_thrust6 =[ $thrust6, ad_hogre_thrust7 ] {ad_ai_charge(13);ad_chainsaw(0,2);};
	game::self ().state (73.0f, G->ad_hogre_thrust7);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_chainsaw (0.0f, 2.0f);
}

// ad/ad_mon_hogre.qc:175
void ad_hogre_thrust7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust7);
	// void() ad_hogre_thrust7 =[ $thrust7, ad_hogre_thrust8 ] {ad_ai_charge(15);ad_chainsaw(0,1.75);};
	game::self ().state (74.0f, G->ad_hogre_thrust8);
	qc::ad_ai_charge (game::self (), 15.0f);
	qc::ad_chainsaw (0.0f, 1.75f);
}

// ad/ad_mon_hogre.qc:176
void ad_hogre_thrust8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust8);
	// void() ad_hogre_thrust8 =[ $thrust8, ad_hogre_thrust9 ] {ad_ai_charge(11);ad_chainsaw(0,1.5);};
	game::self ().state (75.0f, G->ad_hogre_thrust9);
	qc::ad_ai_charge (game::self (), 11.0f);
	qc::ad_chainsaw (0.0f, 1.5f);
}

// ad/ad_mon_hogre.qc:177
void ad_hogre_thrust9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust9);
	// void() ad_hogre_thrust9 =[ $thrust9, ad_hogre_thrust10 ] {ad_ai_charge(11);ad_chainsaw(0,1.25);};
	game::self ().state (76.0f, G->ad_hogre_thrust10);
	qc::ad_ai_charge (game::self (), 11.0f);
	qc::ad_chainsaw (0.0f, 1.25f);
}

// ad/ad_mon_hogre.qc:178
void ad_hogre_thrust10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust10);
	// void() ad_hogre_thrust10 =[ $thrust10, ad_hogre_thrust11 ] {ad_ai_face();ad_chainsaw(0,1);};
	game::self ().state (77.0f, G->ad_hogre_thrust11);
	qc::ad_ai_face (game::self ());
	qc::ad_chainsaw (0.0f, 1.0f);
}

// ad/ad_mon_hogre.qc:179
void ad_hogre_thrust11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust11);
	// void() ad_hogre_thrust11 =[ $thrust11, ad_hogre_thrust12 ] {ad_ai_face();ad_chainsaw(0,1);};
	game::self ().state (78.0f, G->ad_hogre_thrust12);
	qc::ad_ai_face (game::self ());
	qc::ad_chainsaw (0.0f, 1.0f);
}

// ad/ad_mon_hogre.qc:180
void ad_hogre_thrust12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust12);
	// void() ad_hogre_thrust12 =[ $thrust12, ad_hogre_thrust13 ] {ad_ai_face();};
	self.state (79.0f, G->ad_hogre_thrust13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:181
void ad_hogre_thrust13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust13);
	// void() ad_hogre_thrust13 =[ $thrust13, ad_hogre_thrust14 ] {ad_ai_face();};
	self.state (80.0f, G->ad_hogre_thrust14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:182
void ad_hogre_thrust14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust14);
	// void() ad_hogre_thrust14 =[ $thrust14, ad_hogre_run1 ] {ad_ai_face();};
	self.state (81.0f, G->ad_hogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:186
void ad_hogre_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_melee);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.2 && ad_skill > ad_SKILL_NORMAL) ad_hogre_thrust1();
	if ((self->lip < 0.200000003f) && (G->ad_skill > G->TRUE_))
	{
		qc::ad_hogre_thrust1 (self);
		// };
		return;
	}
	// else if (self.lip < 0.4) ad_hogre_smash1();
	if (self->lip < 0.400000006f)
	{
		qc::ad_hogre_smash1 (self);
		// };
		return;
	}
	// else ad_hogre_swing1();
	qc::ad_hogre_swing1 (self);
	// };
}

// ad/ad_mon_hogre.qc:196
void ad_hogre_shoot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot1);
	// void() ad_hogre_shoot1 =[ $shootB1,  ad_hogre_shoot2 ] {ad_ai_face();
	self.state (103.0f, G->ad_hogre_shoot2);
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:199
void ad_hogre_shoot2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot2);
	// void() ad_hogre_shoot2 =[ $shootB2,  ad_hogre_shoot3 ] {ad_ai_face();
	self.state (104.0f, G->ad_hogre_shoot3);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:201
void ad_hogre_shoot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot3);
	// void() ad_hogre_shoot3 =[ $shootB3,  ad_hogre_shoot4 ] {ad_ai_face();
	self.state (105.0f, G->ad_hogre_shoot4);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:203
void ad_hogre_shoot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot4);
	// void() ad_hogre_shoot4 =[ $shootB4,  ad_hogre_shoot5 ] {ad_ai_face();
	self.state (106.0f, G->ad_hogre_shoot5);
	qc::ad_ai_face (self);
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin);
}

// ad/ad_mon_hogre.qc:205
void ad_hogre_shoot5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot5);
	// void() ad_hogre_shoot5 =[ $shootB5,  ad_hogre_shoot6 ] {ad_ai_face();};
	self.state (107.0f, G->ad_hogre_shoot6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:206
void ad_hogre_shoot6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot6);
	// void() ad_hogre_shoot6 =[ $shootB6,  ad_hogre_shoot7 ] {ad_ai_face();};
	self.state (108.0f, G->ad_hogre_shoot7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:207
void ad_hogre_shoot7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot7);
	// void() ad_hogre_shoot7 =[ $shootB7,  ad_hogre_run1 ] {ad_ai_face();};
	self.state (109.0f, G->ad_hogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogre.qc:212
void ad_hogre_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA1);
	// void() ad_hogre_painA1 =[ $painA1, ad_hogre_painA2 ] {};
	game::self ().state (111.0f, G->ad_hogre_painA2);
}

// ad/ad_mon_hogre.qc:213
void ad_hogre_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA2);
	// void() ad_hogre_painA2 =[ $painA2, ad_hogre_painA3 ] {};
	game::self ().state (112.0f, G->ad_hogre_painA3);
}

// ad/ad_mon_hogre.qc:214
void ad_hogre_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA3);
	// void() ad_hogre_painA3 =[ $painA3, ad_hogre_painA4 ] {};
	game::self ().state (113.0f, G->ad_hogre_painA4);
}

// ad/ad_mon_hogre.qc:215
void ad_hogre_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA4);
	// void() ad_hogre_painA4 =[ $painA4, ad_hogre_painA5 ] {};
	game::self ().state (114.0f, G->ad_hogre_painA5);
}

// ad/ad_mon_hogre.qc:216
void ad_hogre_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA5);
	// void() ad_hogre_painA5 =[ $painA5, ad_hogre_run1  ] {};
	game::self ().state (115.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:221
void ad_hogre_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB1);
	// void() ad_hogre_painB1 =[ $painB1, ad_hogre_painB2 ] {ad_ai_pain(7);};
	game::self ().state (116.0f, G->ad_hogre_painB2);
	qc::ad_ai_pain (game::self (), 7.0f);
}

// ad/ad_mon_hogre.qc:222
void ad_hogre_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB2);
	// void() ad_hogre_painB2 =[ $painB2, ad_hogre_painB3 ] {ad_ai_pain(5);};
	game::self ().state (117.0f, G->ad_hogre_painB3);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogre.qc:223
void ad_hogre_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB3);
	// void() ad_hogre_painB3 =[ $painB3, ad_hogre_painB4 ] {};
	game::self ().state (118.0f, G->ad_hogre_painB4);
}

// ad/ad_mon_hogre.qc:224
void ad_hogre_painB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB4);
	// void() ad_hogre_painB4 =[ $painB4, ad_hogre_painB5 ] {ad_monster_footstep(ad_FALSE); };
	self.state (119.0f, G->ad_hogre_painB5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:225
void ad_hogre_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB5);
	// void() ad_hogre_painB5 =[ $painB5, ad_hogre_painB6 ] {};
	game::self ().state (120.0f, G->ad_hogre_painB6);
}

// ad/ad_mon_hogre.qc:226
void ad_hogre_painB6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB6);
	// void() ad_hogre_painB6 =[ $painB6, ad_hogre_painB7 ] {ad_ai_forward(2);};
	self.state (121.0f, G->ad_hogre_painB7);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:227
void ad_hogre_painB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB7);
	// void() ad_hogre_painB7 =[ $painB7, ad_hogre_painB8 ] {ad_ai_forward(2);};
	self.state (122.0f, G->ad_hogre_painB8);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:228
void ad_hogre_painB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB8);
	// void() ad_hogre_painB8 =[ $painB8, ad_hogre_painB9 ] {ad_ai_forward(2);};
	self.state (123.0f, G->ad_hogre_painB9);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:229
void ad_hogre_painB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB9);
	// void() ad_hogre_painB9 =[ $painB9, ad_hogre_painB10 ] {ad_ai_forward(2);};
	self.state (124.0f, G->ad_hogre_painB10);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:230
void ad_hogre_painB10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB10);
	// void() ad_hogre_painB10 =[ $painB10, ad_hogre_painB11 ] {ad_ai_forward(2);};
	self.state (125.0f, G->ad_hogre_painB11);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:231
void ad_hogre_painB11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB11);
	// void() ad_hogre_painB11 =[ $painB11, ad_hogre_painB12 ] {ad_ai_forward(2);};
	self.state (126.0f, G->ad_hogre_painB12);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:232
void ad_hogre_painB12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB12);
	// void() ad_hogre_painB12 =[ $painB12, ad_hogre_painB13 ] {ad_ai_forward(2);};
	self.state (127.0f, G->ad_hogre_painB13);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:233
void ad_hogre_painB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB13);
	// void() ad_hogre_painB13 =[ $painB13, ad_hogre_run1    ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	self.state (128.0f, G->ad_hogre_run1);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogre.qc:238
void ad_hogre_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC1);
	// void() ad_hogre_painC1 =[ $painC1, ad_hogre_painC2 ] {ad_ai_pain(5);};
	game::self ().state (129.0f, G->ad_hogre_painC2);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogre.qc:239
void ad_hogre_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC2);
	// void() ad_hogre_painC2 =[ $painC2, ad_hogre_painC3 ] {ad_ai_pain(2);};
	game::self ().state (130.0f, G->ad_hogre_painC3);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_hogre.qc:240
void ad_hogre_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC3);
	// void() ad_hogre_painC3 =[ $painC3, ad_hogre_painC4 ] {};
	game::self ().state (131.0f, G->ad_hogre_painC4);
}

// ad/ad_mon_hogre.qc:241
void ad_hogre_painC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC4);
	// void() ad_hogre_painC4 =[ $painC4, ad_hogre_painC5 ] {};
	game::self ().state (132.0f, G->ad_hogre_painC5);
}

// ad/ad_mon_hogre.qc:242
void ad_hogre_painC5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC5);
	// void() ad_hogre_painC5 =[ $painC5, ad_hogre_painC6 ] {ad_hogre_sound(3);}; // Ogre hits floor
	self.state (133.0f, G->ad_hogre_painC6);
	qc::ad_hogre_sound (self, 3.0f);
}

// ad/ad_mon_hogre.qc:243
void ad_hogre_painC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC6);
	// void() ad_hogre_painC6 =[ $painC6, ad_hogre_painC7 ] {};
	game::self ().state (134.0f, G->ad_hogre_painC7);
}

// ad/ad_mon_hogre.qc:244
void ad_hogre_painC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC7);
	// void() ad_hogre_painC7 =[ $painC7, ad_hogre_painC8 ] {};
	game::self ().state (135.0f, G->ad_hogre_painC8);
}

// ad/ad_mon_hogre.qc:245
void ad_hogre_painC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC8);
	// void() ad_hogre_painC8 =[ $painC8, ad_hogre_painC9 ] {};
	game::self ().state (136.0f, G->ad_hogre_painC9);
}

// ad/ad_mon_hogre.qc:246
void ad_hogre_painC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC9);
	// void() ad_hogre_painC9 =[ $painC9, ad_hogre_painC10 ] {};
	game::self ().state (137.0f, G->ad_hogre_painC10);
}

// ad/ad_mon_hogre.qc:247
void ad_hogre_painC10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC10);
	// void() ad_hogre_painC10=[ $painC10, ad_hogre_painC11 ] {ad_monster_footstep(ad_FALSE);};
	self.state (138.0f, G->ad_hogre_painC11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:248
void ad_hogre_painC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC11);
	// void() ad_hogre_painC11=[ $painC11, ad_hogre_painC12 ] {};
	game::self ().state (139.0f, G->ad_hogre_painC12);
}

// ad/ad_mon_hogre.qc:249
void ad_hogre_painC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC12);
	// void() ad_hogre_painC12=[ $painC12, ad_hogre_painC13 ] {};
	game::self ().state (140.0f, G->ad_hogre_painC13);
}

// ad/ad_mon_hogre.qc:250
void ad_hogre_painC13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC13);
	// void() ad_hogre_painC13=[ $painC13, ad_hogre_painC14 ] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	self.state (141.0f, G->ad_hogre_painC14);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogre.qc:251
void ad_hogre_painC14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC14);
	// void() ad_hogre_painC14=[ $painC14, ad_hogre_painC15 ] {ad_ai_forward(4);};
	self.state (142.0f, G->ad_hogre_painC15);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogre.qc:252
void ad_hogre_painC15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC15);
	// void() ad_hogre_painC15=[ $painC15, ad_hogre_painC16 ] {ad_ai_forward(4);};
	self.state (143.0f, G->ad_hogre_painC16);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogre.qc:253
void ad_hogre_painC16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC16);
	// void() ad_hogre_painC16=[ $painC16, ad_hogre_painC17 ] {ad_ai_forward(5);};
	self.state (144.0f, G->ad_hogre_painC17);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_hogre.qc:254
void ad_hogre_painC17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC17);
	// void() ad_hogre_painC17=[ $painC17, ad_hogre_run1 ] {ad_ai_forward(4);};
	self.state (145.0f, G->ad_hogre_run1);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogre.qc:258
void ad_hogre_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_pain);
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
			// if (self.lip < 0.65) ad_hogre_painA1 ();
			if (self->lip < 0.649999976f)
			{
				qc::ad_hogre_painA1 ();
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painB1 ();
				qc::ad_hogre_painB1 ();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painC1 ();
				qc::ad_hogre_painC1 ();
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

// ad/ad_mon_hogre.qc:299
void ad_hogre_dieS1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS1);
	// void() ad_hogre_dieS1 =[ $deathS1, ad_hogre_dieS2 ] {ad_ai_forward(14);};
	self.state (154.0f, G->ad_hogre_dieS2);
	qc::ad_ai_forward (self, 14.0f);
}

// ad/ad_mon_hogre.qc:300
void ad_hogre_dieS2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS2);
	// void() ad_hogre_dieS2 =[ $deathS2, ad_hogre_dieS3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	game::self ().state (155.0f, G->ad_hogre_dieS3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 14.0f);
}

// ad/ad_mon_hogre.qc:301
void ad_hogre_dieS3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS3);
	// void() ad_hogre_dieS3 =[ $deathS3, ad_hogre_dieS4 ] {ad_monster_check_gib();ad_ai_forward(3);
	game::self ().state (156.0f, G->ad_hogre_dieS4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:303
void ad_hogre_dieS4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS4);
	// void() ad_hogre_dieS4 =[ $deathS4, ad_hogre_dieS5 ] {ad_ai_forward(1);};
	self.state (157.0f, G->ad_hogre_dieS5);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:304
void ad_hogre_dieS5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS5);
	// void() ad_hogre_dieS5 =[ $deathS5, ad_hogre_dieS6 ] {ad_ai_forward(1);};
	self.state (158.0f, G->ad_hogre_dieS6);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:305
void ad_hogre_dieS6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS6);
	// void() ad_hogre_dieS6 =[ $deathS6, ad_hogre_dieS7 ] {ad_ai_forward(1);};
	self.state (159.0f, G->ad_hogre_dieS7);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:306
void ad_hogre_dieS7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS7);
	// void() ad_hogre_dieS7 =[ $deathS7, ad_hogre_dieS8 ] {};
	game::self ().state (160.0f, G->ad_hogre_dieS8);
}

// ad/ad_mon_hogre.qc:307
void ad_hogre_dieS8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS8);
	// void() ad_hogre_dieS8 =[ $deathS8, ad_hogre_dieS9 ] {ad_hogre_sound(3);}; // Chainsaw hits floor
	self.state (161.0f, G->ad_hogre_dieS9);
	qc::ad_hogre_sound (self, 3.0f);
}

// ad/ad_mon_hogre.qc:308
void ad_hogre_dieS9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS9);
	// void() ad_hogre_dieS9 =[ $deathS9, ad_hogre_dieS10] {ad_monster_death_postcheck();};
	self.state (162.0f, G->ad_hogre_dieS10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogre.qc:309
void ad_hogre_dieS10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS10);
	// void() ad_hogre_dieS10=[ $deathS10, ad_hogre_dieS10] {ad_monster_deadbody_check();};
	self.state (163.0f, G->ad_hogre_dieS10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogre.qc:314
void ad_hogre_dieA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA1);
	// void() ad_hogre_dieA1 =[ $deathA1, ad_hogre_dieA2 ] {ad_ai_forward(14);};
	self.state (164.0f, G->ad_hogre_dieA2);
	qc::ad_ai_forward (self, 14.0f);
}

// ad/ad_mon_hogre.qc:315
void ad_hogre_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA2);
	// void() ad_hogre_dieA2 =[ $deathA2, ad_hogre_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	game::self ().state (165.0f, G->ad_hogre_dieA3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 14.0f);
}

// ad/ad_mon_hogre.qc:316
void ad_hogre_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA3);
	// void() ad_hogre_dieA3 =[ $deathA3, ad_hogre_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	game::self ().state (166.0f, G->ad_hogre_dieA4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:318
void ad_hogre_dieA4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA4);
	// void() ad_hogre_dieA4 =[ $deathA4, ad_hogre_dieA5 ] {ad_ai_forward(1);};
	self.state (167.0f, G->ad_hogre_dieA5);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:319
void ad_hogre_dieA5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA5);
	// void() ad_hogre_dieA5 =[ $deathA5, ad_hogre_dieA6 ] {ad_ai_forward(1);};
	self.state (168.0f, G->ad_hogre_dieA6);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:320
void ad_hogre_dieA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA6);
	// void() ad_hogre_dieA6 =[ $deathA6, ad_hogre_dieA7 ] {ad_ai_forward(1);};
	self.state (169.0f, G->ad_hogre_dieA7);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogre.qc:321
void ad_hogre_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA7);
	// void() ad_hogre_dieA7 =[ $deathA7, ad_hogre_dieA8 ] {};
	game::self ().state (170.0f, G->ad_hogre_dieA8);
}

// ad/ad_mon_hogre.qc:322
void ad_hogre_dieA8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA8);
	// void() ad_hogre_dieA8 =[ $deathA8, ad_hogre_dieA9 ] {ad_hogre_sound(3);}; // Chainsaw hits floor
	self.state (171.0f, G->ad_hogre_dieA9);
	qc::ad_hogre_sound (self, 3.0f);
}

// ad/ad_mon_hogre.qc:323
void ad_hogre_dieA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA9);
	// void() ad_hogre_dieA9 =[ $deathA9, ad_hogre_dieA10] {ad_monster_death_postcheck();};
	self.state (172.0f, G->ad_hogre_dieA10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogre.qc:324
void ad_hogre_dieA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA10);
	// void() ad_hogre_dieA10=[ $deathA10, ad_hogre_dieA10] {ad_monster_deadbody_check();};
	self.state (173.0f, G->ad_hogre_dieA10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogre.qc:329
void ad_hogre_dieB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB1);
	// void() ad_hogre_dieB1 =[ $deathB1, ad_hogre_dieB2 ] {ad_ai_back(4);};
	self.state (174.0f, G->ad_hogre_dieB2);
	qc::ad_ai_back (self, 4.0f);
}

// ad/ad_mon_hogre.qc:330
void ad_hogre_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB2);
	// void() ad_hogre_dieB2 =[ $deathB2, ad_hogre_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	game::self ().state (175.0f, G->ad_hogre_dieB3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 10.0f);
}

// ad/ad_mon_hogre.qc:331
void ad_hogre_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB3);
	// void() ad_hogre_dieB3 =[ $deathB3, ad_hogre_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	game::self ().state (176.0f, G->ad_hogre_dieB4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:333
void ad_hogre_dieB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB4);
	// void() ad_hogre_dieB4 =[ $deathB4, ad_hogre_dieB5 ] {ad_ai_back(1);};
	self.state (177.0f, G->ad_hogre_dieB5);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogre.qc:334
void ad_hogre_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB5);
	// void() ad_hogre_dieB5 =[ $deathB5, ad_hogre_dieB6 ] {};
	game::self ().state (178.0f, G->ad_hogre_dieB6);
}

// ad/ad_mon_hogre.qc:335
void ad_hogre_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB6);
	// void() ad_hogre_dieB6 =[ $deathB6, ad_hogre_dieB7 ] {};
	game::self ().state (179.0f, G->ad_hogre_dieB7);
}

// ad/ad_mon_hogre.qc:336
void ad_hogre_dieB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB7);
	// void() ad_hogre_dieB7 =[ $deathB7, ad_hogre_dieB8 ] {ad_ai_back(1);};
	self.state (180.0f, G->ad_hogre_dieB8);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogre.qc:337
void ad_hogre_dieB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB8);
	// void() ad_hogre_dieB8 =[ $deathB8, ad_hogre_dieB9 ] {ad_ai_back(1);};
	self.state (181.0f, G->ad_hogre_dieB9);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogre.qc:338
void ad_hogre_dieB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB9);
	// void() ad_hogre_dieB9 =[ $deathB9, ad_hogre_dieB10] {ad_hogre_sound(3);}; // Chainsaw
	self.state (182.0f, G->ad_hogre_dieB10);
	qc::ad_hogre_sound (self, 3.0f);
}

// ad/ad_mon_hogre.qc:339
void ad_hogre_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB10);
	// void() ad_hogre_dieB10=[ $deathB10, ad_hogre_dieB11] {};
	game::self ().state (183.0f, G->ad_hogre_dieB11);
}

// ad/ad_mon_hogre.qc:340
void ad_hogre_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB11);
	// void() ad_hogre_dieB11=[ $deathB11, ad_hogre_dieB12] {};
	game::self ().state (184.0f, G->ad_hogre_dieB12);
}

// ad/ad_mon_hogre.qc:341
void ad_hogre_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB12);
	// void() ad_hogre_dieB12=[ $deathB12, ad_hogre_dieB13] {};
	game::self ().state (185.0f, G->ad_hogre_dieB13);
}

// ad/ad_mon_hogre.qc:342
void ad_hogre_dieB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB13);
	// void() ad_hogre_dieB13=[ $deathB13, ad_hogre_dieB14] {ad_monster_death_postcheck();};
	self.state (186.0f, G->ad_hogre_dieB14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogre.qc:343
void ad_hogre_dieB14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB14);
	// void() ad_hogre_dieB14=[ $deathB14, ad_hogre_dieB14] {ad_monster_deadbody_check();};
	self.state (187.0f, G->ad_hogre_dieB14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogre.qc:347
void ad_hogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_die);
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
		// if (self.lip < 0.05) ad_hogre_dieS1();
		if (E (G->self)->lip < 0.0500000007f)
		{
			qc::ad_hogre_dieS1 (game::self ());
			// };
			return;
		}
		// else if (self.lip < 0.5) ad_hogre_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			qc::ad_hogre_dieA1 (game::self ());
			// };
			return;
		}
		// else ad_hogre_dieB1();
		qc::ad_hogre_dieB1 (game::self ());
	}
	// };
}

// ad/ad_mon_hogre.qc:362
void ad_hogre_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_sound);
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
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_WEAPON, "ogre/ogleap.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 4.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogleap_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_hogre.qc:374
void ad_hogre_wakeup1a (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup1a);
	// void() ad_hogre_wakeup1a =[ $smash7, ad_hogre_wakeup2a ] {ad_monster_sightsound();};
	self.state (60.0f, G->ad_hogre_wakeup2a);
	qc::ad_monster_sightsound (self);
}

// ad/ad_mon_hogre.qc:375
void ad_hogre_wakeup2a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup2a);
	// void() ad_hogre_wakeup2a =[ $smash6, ad_hogre_wakeup3a ] {};
	game::self ().state (59.0f, G->ad_hogre_wakeup3a);
}

// ad/ad_mon_hogre.qc:376
void ad_hogre_wakeup3a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup3a);
	// void() ad_hogre_wakeup3a =[ $smash8, ad_hogre_wakeup4a ] {};
	game::self ().state (61.0f, G->ad_hogre_wakeup4a);
}

// ad/ad_mon_hogre.qc:377
void ad_hogre_wakeup4a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup4a);
	// void() ad_hogre_wakeup4a =[ $smash9, ad_hogre_wakeup5a ] {};
	game::self ().state (62.0f, G->ad_hogre_wakeup5a);
}

// ad/ad_mon_hogre.qc:378
void ad_hogre_wakeup5a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup5a);
	// void() ad_hogre_wakeup5a =[ $smash10, ad_hogre_wakeup6a ] {};
	game::self ().state (63.0f, G->ad_hogre_wakeup6a);
}

// ad/ad_mon_hogre.qc:379
void ad_hogre_wakeup6a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup6a);
	// void() ad_hogre_wakeup6a =[ $smash11, ad_hogre_wakeup7a ] {};
	game::self ().state (64.0f, G->ad_hogre_wakeup7a);
}

// ad/ad_mon_hogre.qc:380
void ad_hogre_wakeup7a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup7a);
	// void() ad_hogre_wakeup7a =[ $smash12, ad_hogre_wakeup8a ] {};
	game::self ().state (65.0f, G->ad_hogre_wakeup8a);
}

// ad/ad_mon_hogre.qc:381
void ad_hogre_wakeup8a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup8a);
	// void() ad_hogre_wakeup8a =[ $smash13, ad_hogre_wakeup9a ] {};
	game::self ().state (66.0f, G->ad_hogre_wakeup9a);
}

// ad/ad_mon_hogre.qc:382
void ad_hogre_wakeup9a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup9a);
	// void() ad_hogre_wakeup9a =[ $smash14, ad_hogre_run1 ] {};
	game::self ().state (67.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:384
void ad_hogre_wakeup1b (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup1b);
	// void() ad_hogre_wakeup1b =[ $thrust7, ad_hogre_wakeup2b ] {ad_monster_sightsound();};
	self.state (74.0f, G->ad_hogre_wakeup2b);
	qc::ad_monster_sightsound (self);
}

// ad/ad_mon_hogre.qc:385
void ad_hogre_wakeup2b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup2b);
	// void() ad_hogre_wakeup2b =[ $thrust6, ad_hogre_wakeup3b ] {};
	game::self ().state (73.0f, G->ad_hogre_wakeup3b);
}

// ad/ad_mon_hogre.qc:386
void ad_hogre_wakeup3b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup3b);
	// void() ad_hogre_wakeup3b =[ $thrust8, ad_hogre_wakeup4b ] {};
	game::self ().state (75.0f, G->ad_hogre_wakeup4b);
}

// ad/ad_mon_hogre.qc:387
void ad_hogre_wakeup4b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup4b);
	// void() ad_hogre_wakeup4b =[ $thrust9, ad_hogre_wakeup5b ] {};
	game::self ().state (76.0f, G->ad_hogre_wakeup5b);
}

// ad/ad_mon_hogre.qc:388
void ad_hogre_wakeup5b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup5b);
	// void() ad_hogre_wakeup5b =[ $thrust10, ad_hogre_wakeup6b ] {};
	game::self ().state (77.0f, G->ad_hogre_wakeup6b);
}

// ad/ad_mon_hogre.qc:389
void ad_hogre_wakeup6b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup6b);
	// void() ad_hogre_wakeup6b =[ $thrust11, ad_hogre_wakeup7b ] {};
	game::self ().state (78.0f, G->ad_hogre_wakeup7b);
}

// ad/ad_mon_hogre.qc:390
void ad_hogre_wakeup7b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup7b);
	// void() ad_hogre_wakeup7b =[ $thrust12, ad_hogre_wakeup8b ] {};
	game::self ().state (79.0f, G->ad_hogre_wakeup8b);
}

// ad/ad_mon_hogre.qc:391
void ad_hogre_wakeup8b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup8b);
	// void() ad_hogre_wakeup8b =[ $thrust13, ad_hogre_wakeup9b ] {};
	game::self ().state (80.0f, G->ad_hogre_wakeup9b);
}

// ad/ad_mon_hogre.qc:392
void ad_hogre_wakeup9b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup9b);
	// void() ad_hogre_wakeup9b =[ $thrust14, ad_hogre_run1 ] {};
	game::self ().state (81.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:394
void ad_hogre_wakeup1 ()
{
	const FnFrame frame (fnum::ad_hogre_wakeup1);
	bool t0;
	// if (random() < 0.7) ad_hogre_wakeup1a(); // More over head swing than thrust
	t0 = qbi::random () < 0.699999988f;
	if (t0)
	{
		qc::ad_hogre_wakeup1a (game::self ());
		// };
		return;
	}
	// else ad_hogre_wakeup1b();
	qc::ad_hogre_wakeup1b (game::self ());
	// };
}

// ad/ad_mon_hogre.qc:410
void ad_monster_hogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogre);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreCleaver) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogre.mdl";   // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogre_mdl);
	// self.ad_headmdl = "progs/h_hogre.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogre_mdl);
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl";  // Chainsaw
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_chainsaw_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model ("progs/ogre.mdl");   // Precache for upgrade
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model ("progs/h_ogre.mdl");  // Load/Quickload need this
	bi::precache_model (qstr::progs_h_ogre_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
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
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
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
	// precache_sound ("ogre/ogleap.wav");  // Leap Attack
	bi::precache_sound (qstr::ogre_ogleap_wav);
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
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_deathstring = " was blown up by an Ogre Hunter\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_up_by_an_ogre);
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
	}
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
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogre_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogre_stand1);
	// self.ad_th_walk = ad_hogre_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogre_walk1);
	// self.ad_th_run = ad_hogre_run1;
	self.set (&qfields::ad_th_run, G->ad_hogre_run1);
	// self.ad_th_die = ad_hogre_die;
	self.set (&qfields::ad_th_die, G->ad_hogre_die);
	// self.ad_th_melee = ad_hogre_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogre_melee);
	// self.ad_th_missile = ad_hogre_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogre_shoot1);
	// self.ad_th_pain = ad_hogre_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogre_pain);
	// self.ad_th_wakeup = ad_hogre_wakeup1;
	self.set (&qfields::ad_th_wakeup, G->ad_hogre_wakeup1);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGRE;  // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGRE);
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
void ad_hogre_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand1 ();
	QCPP_DONEG ();
}
void ad_hogre_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand2 ();
	QCPP_DONEG ();
}
void ad_hogre_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand3 ();
	QCPP_DONEG ();
}
void ad_hogre_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand4 ();
	QCPP_DONEG ();
}
void ad_hogre_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand5 ();
	QCPP_DONEG ();
}
void ad_hogre_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand6 ();
	QCPP_DONEG ();
}
void ad_hogre_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand7 ();
	QCPP_DONEG ();
}
void ad_hogre_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_stand8 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB1 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB2 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB3 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB4 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB5 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB6 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB7 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB8 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB9 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB10 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB11 ();
	QCPP_DONEG ();
}
void ad_hogre_walkB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walkB12 ();
	QCPP_DONEG ();
}
void ad_hogre_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk1 ();
	QCPP_DONEG ();
}
void ad_hogre_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk2 ();
	QCPP_DONEG ();
}
void ad_hogre_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk3 ();
	QCPP_DONEG ();
}
void ad_hogre_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk4 ();
	QCPP_DONEG ();
}
void ad_hogre_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk5 ();
	QCPP_DONEG ();
}
void ad_hogre_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk6 ();
	QCPP_DONEG ();
}
void ad_hogre_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk7 ();
	QCPP_DONEG ();
}
void ad_hogre_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk8 ();
	QCPP_DONEG ();
}
void ad_hogre_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk9 ();
	QCPP_DONEG ();
}
void ad_hogre_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk10 ();
	QCPP_DONEG ();
}
void ad_hogre_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk11 ();
	QCPP_DONEG ();
}
void ad_hogre_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_walk12 ();
	QCPP_DONEG ();
}
void ad_hogre_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run1 ();
	QCPP_DONEG ();
}
void ad_hogre_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run2 ();
	QCPP_DONEG ();
}
void ad_hogre_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run3 ();
	QCPP_DONEG ();
}
void ad_hogre_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run4 ();
	QCPP_DONEG ();
}
void ad_hogre_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run5 ();
	QCPP_DONEG ();
}
void ad_hogre_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run6 ();
	QCPP_DONEG ();
}
void ad_hogre_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run7 ();
	QCPP_DONEG ();
}
void ad_hogre_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_run8 ();
	QCPP_DONEG ();
}
void ad_hogre_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing5 ();
	QCPP_DONEG ();
}
void ad_hogre_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing6 ();
	QCPP_DONEG ();
}
void ad_hogre_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing7 ();
	QCPP_DONEG ();
}
void ad_hogre_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing8 ();
	QCPP_DONEG ();
}
void ad_hogre_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing9 ();
	QCPP_DONEG ();
}
void ad_hogre_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing10 ();
	QCPP_DONEG ();
}
void ad_hogre_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing11 ();
	QCPP_DONEG ();
}
void ad_hogre_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_swing14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash6 ();
	QCPP_DONEG ();
}
void ad_hogre_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash7 ();
	QCPP_DONEG ();
}
void ad_hogre_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash8 ();
	QCPP_DONEG ();
}
void ad_hogre_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash9 ();
	QCPP_DONEG ();
}
void ad_hogre_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash10 ();
	QCPP_DONEG ();
}
void ad_hogre_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash11 ();
	QCPP_DONEG ();
}
void ad_hogre_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust6 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust7 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust8 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust9 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust10 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust11 ();
	QCPP_DONEG ();
}
void ad_hogre_thrust12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_thrust14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_thrust14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_shoot7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_shoot7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painA1 ();
	QCPP_DONEG ();
}
void ad_hogre_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painA2 ();
	QCPP_DONEG ();
}
void ad_hogre_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painA3 ();
	QCPP_DONEG ();
}
void ad_hogre_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painA4 ();
	QCPP_DONEG ();
}
void ad_hogre_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painA5 ();
	QCPP_DONEG ();
}
void ad_hogre_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB1 ();
	QCPP_DONEG ();
}
void ad_hogre_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB2 ();
	QCPP_DONEG ();
}
void ad_hogre_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB3 ();
	QCPP_DONEG ();
}
void ad_hogre_painB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB5 ();
	QCPP_DONEG ();
}
void ad_hogre_painB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC1 ();
	QCPP_DONEG ();
}
void ad_hogre_painC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC2 ();
	QCPP_DONEG ();
}
void ad_hogre_painC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC3 ();
	QCPP_DONEG ();
}
void ad_hogre_painC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC4 ();
	QCPP_DONEG ();
}
void ad_hogre_painC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC6 ();
	QCPP_DONEG ();
}
void ad_hogre_painC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC7 ();
	QCPP_DONEG ();
}
void ad_hogre_painC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC8 ();
	QCPP_DONEG ();
}
void ad_hogre_painC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC9 ();
	QCPP_DONEG ();
}
void ad_hogre_painC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC11 ();
	QCPP_DONEG ();
}
void ad_hogre_painC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC12 ();
	QCPP_DONEG ();
}
void ad_hogre_painC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC15 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC16 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_painC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_painC17 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogre_dieS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS2 ();
	QCPP_DONEG ();
}
void ad_hogre_dieS3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS3 ();
	QCPP_DONEG ();
}
void ad_hogre_dieS4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS7 ();
	QCPP_DONEG ();
}
void ad_hogre_dieS8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieS10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieS10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA2 ();
	QCPP_DONEG ();
}
void ad_hogre_dieA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA3 ();
	QCPP_DONEG ();
}
void ad_hogre_dieA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA7 ();
	QCPP_DONEG ();
}
void ad_hogre_dieA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieA10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB2 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB3 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB5 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB6 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB10 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB11 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB12 ();
	QCPP_DONEG ();
}
void ad_hogre_dieB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_dieB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_dieB14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_die ();
	QCPP_DONEG ();
}
void ad_hogre_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hogre_wakeup1a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup1a (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_wakeup2a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup2a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup3a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup3a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup4a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup4a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup5a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup5a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup6a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup6a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup7a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup7a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup8a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup8a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup9a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup9a ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup1b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup1b (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_wakeup2b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup2b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup3b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup3b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup4b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup4b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup5b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup5b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup6b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup6b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup7b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup7b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup8b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup8b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup9b ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup9b ();
	QCPP_DONEG ();
}
void ad_hogre_wakeup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup1 ();
	QCPP_DONEG ();
}
void ad_monster_hogre ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogre ();
	QCPP_DONEG ();
}
} // namespace qct
