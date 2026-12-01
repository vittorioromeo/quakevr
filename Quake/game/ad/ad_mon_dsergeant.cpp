// ad_mon_dsergeant.cpp -- the game code of QuakeC's ad/ad_mon_dsergeant.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dsergeant.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dsergeant.h"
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
constexpr int ad_dsergeant_standA1 = 15033;
constexpr int ad_dsergeant_standA2 = 15034;
constexpr int ad_dsergeant_standA3 = 15035;
constexpr int ad_dsergeant_standA4 = 15036;
constexpr int ad_dsergeant_standA5 = 15037;
constexpr int ad_dsergeant_standA6 = 15038;
constexpr int ad_dsergeant_standA7 = 15039;
constexpr int ad_dsergeant_standA8 = 15040;
constexpr int ad_dsergeant_standA9 = 15041;
constexpr int ad_dsergeant_standA10 = 15042;
constexpr int ad_dsergeant_standA11 = 15043;
constexpr int ad_dsergeant_standA12 = 15044;
constexpr int ad_dsergeant_standB1 = 15045;
constexpr int ad_dsergeant_standB2 = 15046;
constexpr int ad_dsergeant_standB3 = 15047;
constexpr int ad_dsergeant_standB4 = 15048;
constexpr int ad_dsergeant_standB5 = 15049;
constexpr int ad_dsergeant_standB6 = 15050;
constexpr int ad_dsergeant_standB7 = 15051;
constexpr int ad_dsergeant_standB8 = 15052;
constexpr int ad_dsergeant_standB9 = 15053;
constexpr int ad_dsergeant_standB10 = 15054;
constexpr int ad_dsergeant_standB11 = 15055;
constexpr int ad_dsergeant_standB12 = 15056;
constexpr int ad_dsergeant_standB13 = 15057;
constexpr int ad_dsergeant_standB14 = 15058;
constexpr int ad_dsergeant_standB15 = 15059;
constexpr int ad_dsergeant_standB16 = 15060;
constexpr int ad_dsergeant_standB17 = 15061;
constexpr int ad_dsergeant_standB18 = 15062;
constexpr int ad_dsergeant_standB19 = 15063;
constexpr int ad_dsergeant_standB20 = 15064;
constexpr int ad_dsergeant_standB21 = 15065;
constexpr int ad_dsergeant_standB22 = 15066;
constexpr int ad_dsergeant_standB23 = 15067;
constexpr int ad_dsergeant_standB24 = 15068;
constexpr int ad_dsergeant_standC1 = 15069;
constexpr int ad_dsergeant_standC2 = 15070;
constexpr int ad_dsergeant_standC3 = 15071;
constexpr int ad_dsergeant_standC4 = 15072;
constexpr int ad_dsergeant_standC5 = 15073;
constexpr int ad_dsergeant_standC6 = 15074;
constexpr int ad_dsergeant_standC7 = 15075;
constexpr int ad_dsergeant_standC8 = 15076;
constexpr int ad_dsergeant_standC9 = 15077;
constexpr int ad_dsergeant_standC10 = 15078;
constexpr int ad_dsergeant_standC11 = 15079;
constexpr int ad_dsergeant_standC12 = 15080;
constexpr int ad_dsergeant_standC13 = 15081;
constexpr int ad_dsergeant_standC14 = 15082;
constexpr int ad_dsergeant_standC15 = 15083;
constexpr int ad_dsergeant_standC16 = 15084;
constexpr int ad_dsergeant_standC17 = 15085;
constexpr int ad_dsergeant_standC18 = 15086;
constexpr int ad_dsergeant_standC19 = 15087;
constexpr int ad_dsergeant_standC20 = 15088;
constexpr int ad_dsergeant_standC21 = 15089;
constexpr int ad_dsergeant_standC22 = 15090;
constexpr int ad_dsergeant_standC23 = 15091;
constexpr int ad_dsergeant_standC24 = 15092;
constexpr int ad_dsergeant_standD1 = 15093;
constexpr int ad_dsergeant_standD2 = 15094;
constexpr int ad_dsergeant_standD3 = 15095;
constexpr int ad_dsergeant_standD4 = 15096;
constexpr int ad_dsergeant_standD5 = 15097;
constexpr int ad_dsergeant_standD6 = 15098;
constexpr int ad_dsergeant_standD7 = 15099;
constexpr int ad_dsergeant_standD8 = 15100;
constexpr int ad_dsergeant_standD9 = 15101;
constexpr int ad_dsergeant_standD10 = 15102;
constexpr int ad_dsergeant_standD11 = 15103;
constexpr int ad_dsergeant_standD12 = 15104;
constexpr int ad_dsergeant_standD13 = 15105;
constexpr int ad_dsergeant_standD14 = 15106;
constexpr int ad_dsergeant_standD15 = 15107;
constexpr int ad_dsergeant_standD16 = 15108;
constexpr int ad_dsergeant_standD17 = 15109;
constexpr int ad_dsergeant_standD18 = 15110;
constexpr int ad_dsergeant_standD19 = 15111;
constexpr int ad_dsergeant_standD20 = 15112;
constexpr int ad_dsergeant_standD21 = 15113;
constexpr int ad_dsergeant_standD22 = 15114;
constexpr int ad_dsergeant_standD23 = 15115;
constexpr int ad_dsergeant_standD24 = 15116;
constexpr int ad_dsergeant_stand1 = 15117;
constexpr int ad_dsergeant_stand2 = 15118;
constexpr int ad_dsergeant_stand3 = 15119;
constexpr int ad_dsergeant_stand4 = 15120;
constexpr int ad_dsergeant_stand5 = 15121;
constexpr int ad_dsergeant_stand6 = 15122;
constexpr int ad_dsergeant_stand7 = 15123;
constexpr int ad_dsergeant_stand8 = 15124;
constexpr int ad_dsergeant_stand9 = 15125;
constexpr int ad_dsergeant_stand10 = 15126;
constexpr int ad_dsergeant_stand11 = 15127;
constexpr int ad_dsergeant_stand12 = 15128;
constexpr int ad_dsergeant_walk1 = 15129;
constexpr int ad_dsergeant_walk2 = 15130;
constexpr int ad_dsergeant_walk3 = 15131;
constexpr int ad_dsergeant_walk4 = 15132;
constexpr int ad_dsergeant_walk5 = 15133;
constexpr int ad_dsergeant_walk6 = 15134;
constexpr int ad_dsergeant_walk7 = 15135;
constexpr int ad_dsergeant_walk8 = 15136;
constexpr int ad_dsergeant_walk9 = 15137;
constexpr int ad_dsergeant_walk10 = 15138;
constexpr int ad_dsergeant_walk11 = 15139;
constexpr int ad_dsergeant_walk12 = 15140;
constexpr int ad_dsergeant_walk13 = 15141;
constexpr int ad_dsergeant_walk14 = 15142;
constexpr int ad_dsergeant_run1 = 15143;
constexpr int ad_dsergeant_run2 = 15144;
constexpr int ad_dsergeant_run3 = 15145;
constexpr int ad_dsergeant_run4 = 15146;
constexpr int ad_dsergeant_run5 = 15147;
constexpr int ad_dsergeant_run6 = 15148;
constexpr int ad_CheckForSergeantCharge = 15149;
constexpr int ad_dsergeant_char_b1 = 15150;
constexpr int ad_dsergeant_char_b2 = 15151;
constexpr int ad_dsergeant_char_b3 = 15152;
constexpr int ad_dsergeant_char_b4 = 15153;
constexpr int ad_dsergeant_char_b5 = 15154;
constexpr int ad_dsergeant_char_b6 = 15155;
constexpr int ad_dsergeant_char_a1 = 15156;
constexpr int ad_dsergeant_char_a2 = 15157;
constexpr int ad_dsergeant_char_a3 = 15158;
constexpr int ad_dsergeant_char_a4 = 15159;
constexpr int ad_dsergeant_char_a5 = 15160;
constexpr int ad_dsergeant_char_a6 = 15161;
constexpr int ad_dsergeant_char_a7 = 15162;
constexpr int ad_dsergeant_char_a8 = 15163;
constexpr int ad_dsergeant_char_a9 = 15164;
constexpr int ad_dsergeant_char_a10 = 15165;
constexpr int ad_dsergeant_char_a11 = 15166;
constexpr int ad_dsergeant_char_a12 = 15167;
constexpr int ad_dsergeant_charging = 15168;
constexpr int ad_dsergeant_slice1 = 15169;
constexpr int ad_dsergeant_slice2 = 15170;
constexpr int ad_dsergeant_slice3 = 15171;
constexpr int ad_dsergeant_slice4 = 15172;
constexpr int ad_dsergeant_slice5 = 15173;
constexpr int ad_dsergeant_slice6 = 15174;
constexpr int ad_dsergeant_slice7 = 15175;
constexpr int ad_dsergeant_slice8 = 15176;
constexpr int ad_dsergeant_slice9 = 15177;
constexpr int ad_dsergeant_slice10 = 15178;
constexpr int ad_dsergeant_slice11 = 15179;
constexpr int ad_dsergeant_smash1 = 15180;
constexpr int ad_dsergeant_smash3 = 15181;
constexpr int ad_dsergeant_smash4 = 15182;
constexpr int ad_dsergeant_smash5 = 15183;
constexpr int ad_dsergeant_smash6 = 15184;
constexpr int ad_dsergeant_smash7 = 15185;
constexpr int ad_dsergeant_smash8 = 15186;
constexpr int ad_dsergeant_smash9 = 15187;
constexpr int ad_dsergeant_smash10 = 15188;
constexpr int ad_dsergeant_smash11 = 15189;
constexpr int ad_dsergeant_smash12 = 15190;
constexpr int ad_dsergeant_smash13 = 15191;
constexpr int ad_dsergeant_smash14 = 15192;
constexpr int ad_dsergeant_watk1 = 15193;
constexpr int ad_dsergeant_watk2 = 15194;
constexpr int ad_dsergeant_watk3 = 15195;
constexpr int ad_dsergeant_watk4 = 15196;
constexpr int ad_dsergeant_watk5 = 15197;
constexpr int ad_dsergeant_watk6 = 15198;
constexpr int ad_dsergeant_watk7 = 15199;
constexpr int ad_dsergeant_watk8 = 15200;
constexpr int ad_dsergeant_watk9 = 15201;
constexpr int ad_dsergeant_watk10 = 15202;
constexpr int ad_dsergeant_watk11 = 15203;
constexpr int ad_dsergeant_watk12 = 15204;
constexpr int ad_dsergeant_watk13 = 15205;
constexpr int ad_dsergeant_watk14 = 15206;
constexpr int ad_dsergeant_watk15 = 15207;
constexpr int ad_dsergeant_watk16 = 15208;
constexpr int ad_dsergeant_watk17 = 15209;
constexpr int ad_dsergeant_watk18 = 15210;
constexpr int ad_dsergeant_watk19 = 15211;
constexpr int ad_dsergeant_watk20 = 15212;
constexpr int ad_dsergeant_watk21 = 15213;
constexpr int ad_dsergeant_watk22 = 15214;
constexpr int ad_dsergeant_melee = 15215;
constexpr int ad_SergMissile = 15216;
constexpr int ad_dsergeant_magicc1 = 15217;
constexpr int ad_dsergeant_magicc2 = 15218;
constexpr int ad_dsergeant_magicc3 = 15219;
constexpr int ad_dsergeant_magicc4 = 15220;
constexpr int ad_dsergeant_magicc5 = 15221;
constexpr int ad_dsergeant_magicc6 = 15222;
constexpr int ad_dsergeant_magicc7 = 15223;
constexpr int ad_dsergeant_magicc8 = 15224;
constexpr int ad_dsergeant_magicc9 = 15225;
constexpr int ad_dsergeant_magicc10 = 15226;
constexpr int ad_dsergeant_magicc11 = 15227;
constexpr int ad_dsergeant_painA1 = 15228;
constexpr int ad_dsergeant_painA2 = 15229;
constexpr int ad_dsergeant_painA3 = 15230;
constexpr int ad_dsergeant_painA4 = 15231;
constexpr int ad_dsergeant_painA5 = 15232;
constexpr int ad_dsergeant_painD1 = 15233;
constexpr int ad_dsergeant_painD2 = 15234;
constexpr int ad_dsergeant_painD3 = 15235;
constexpr int ad_dsergeant_painD4 = 15236;
constexpr int ad_dsergeant_painD5 = 15237;
constexpr int ad_dsergeant_painD6 = 15238;
constexpr int ad_dsergeant_painD7 = 15239;
constexpr int ad_dsergeant_painD8 = 15240;
constexpr int ad_dsergeant_painD9 = 15241;
constexpr int ad_dsergeant_painD10 = 15242;
constexpr int ad_dsergeant_painD11 = 15243;
constexpr int ad_dsergeant_pain = 15244;
constexpr int ad_dsergeant_die1 = 15245;
constexpr int ad_dsergeant_die2 = 15246;
constexpr int ad_dsergeant_die3 = 15247;
constexpr int ad_dsergeant_die4 = 15248;
constexpr int ad_dsergeant_die5 = 15249;
constexpr int ad_dsergeant_die6 = 15250;
constexpr int ad_dsergeant_die7 = 15251;
constexpr int ad_dsergeant_die8 = 15252;
constexpr int ad_dsergeant_die9 = 15253;
constexpr int ad_dsergeant_die10 = 15254;
constexpr int ad_dsergeant_die11 = 15255;
constexpr int ad_dsergeant_die12 = 15256;
constexpr int ad_dsergeant_dieb1 = 15257;
constexpr int ad_dsergeant_dieb2 = 15258;
constexpr int ad_dsergeant_dieb3 = 15259;
constexpr int ad_dsergeant_dieb4 = 15260;
constexpr int ad_dsergeant_dieb5 = 15261;
constexpr int ad_dsergeant_dieb6 = 15262;
constexpr int ad_dsergeant_dieb7 = 15263;
constexpr int ad_dsergeant_dieb8 = 15264;
constexpr int ad_dsergeant_dieb9 = 15265;
constexpr int ad_dsergeant_dieb10 = 15266;
constexpr int ad_dsergeant_dieb11 = 15267;
constexpr int ad_dsergeant_dieb12 = 15268;
constexpr int ad_dsergeant_dieb13 = 15269;
constexpr int ad_dsergeant_dieb14 = 15270;
constexpr int ad_dsergeant_dieb15 = 15271;
constexpr int ad_dsergeant_dieb16 = 15272;
constexpr int ad_dsergeant_dieb17 = 15273;
constexpr int ad_dsergeant_dieb18 = 15274;
constexpr int ad_dsergeant_dieb19 = 15275;
constexpr int ad_dsergeant_dieb20 = 15276;
constexpr int ad_dsergeant_die = 15277;
constexpr int ad_dsergeant_sword_sound = 15278;
constexpr int ad_dsergeant_grunt_sound = 15279;
constexpr int ad_monster_dsergeant = 15280;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dfury_grunt2_wav {68934}; // "dknight/dfury_grunt2.wav"
constexpr game::StrImm dknight_dfury_grunt3_wav {68930}; // "dknight/dfury_grunt3.wav"
constexpr game::StrImm dknight_dfury_grunt4_wav {68931}; // "dknight/dfury_grunt4.wav"
constexpr game::StrImm dknight_dfury_leap_wav {68932}; // "dknight/dfury_leap.wav"
constexpr game::StrImm dknight_dserg_hbreath_wav {69009}; // "dknight/dserg_hbreath.wav"
constexpr game::StrImm dknight_dserg_magic_wav {69010}; // "dknight/dserg_magic.wav"
constexpr game::StrImm dknight_dserg_sight_wav {69013}; // "dknight/dserg_sight.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dknight_mdl {58022}; // "progs/h_dknight.mdl"
constexpr game::StrImm progs_mon_dsergeant_mdl {69011}; // "progs/mon_dsergeant.mdl"
constexpr game::StrImm progs_w_blueflail_mdl {69012}; // "progs/w_blueflail.mdl"
constexpr game::StrImm was_crushed_by_a_blue_flail {69014}; // " was crushed by a Blue Flail Knight\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dsergeant.qc:91
void ad_dsergeant_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA1);
	// void() ad_dsergeant_standA1 =[ $standA1, ad_dsergeant_standA2 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_dsergeant_standA2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:92
void ad_dsergeant_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA2);
	// void() ad_dsergeant_standA2 =[ $standA2, ad_dsergeant_standA3 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_dsergeant_standA3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:93
void ad_dsergeant_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA3);
	// void() ad_dsergeant_standA3 =[ $standA3, ad_dsergeant_standA4 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_dsergeant_standA4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:94
void ad_dsergeant_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA4);
	// void() ad_dsergeant_standA4 =[ $standA4, ad_dsergeant_standA5 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_dsergeant_standA5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:95
void ad_dsergeant_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA5);
	// void() ad_dsergeant_standA5 =[ $standA5, ad_dsergeant_standA6 ] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_dsergeant_standA6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:96
void ad_dsergeant_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA6);
	// void() ad_dsergeant_standA6 =[ $standA6, ad_dsergeant_standA7 ] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_dsergeant_standA7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:97
void ad_dsergeant_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA7);
	// void() ad_dsergeant_standA7 =[ $standA7, ad_dsergeant_standA8 ] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_dsergeant_standA8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:98
void ad_dsergeant_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA8);
	// void() ad_dsergeant_standA8 =[ $standA8, ad_dsergeant_standA9 ] {ad_ai_stand();};
	game::self ().state (19.0f, G->ad_dsergeant_standA9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:99
void ad_dsergeant_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA9);
	// void() ad_dsergeant_standA9 =[ $standA9, ad_dsergeant_standA10 ] {ad_ai_stand();};
	game::self ().state (20.0f, G->ad_dsergeant_standA10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:100
void ad_dsergeant_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA10);
	// void() ad_dsergeant_standA10 =[ $standA10, ad_dsergeant_standA11 ] {ad_ai_stand();};
	game::self ().state (21.0f, G->ad_dsergeant_standA11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:101
void ad_dsergeant_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA11);
	// void() ad_dsergeant_standA11 =[ $standA11, ad_dsergeant_standA12 ] {ad_ai_stand();};
	game::self ().state (22.0f, G->ad_dsergeant_standA12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:102
void ad_dsergeant_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standA12);
	// void() ad_dsergeant_standA12 =[ $standA12, ad_dsergeant_stand1 ] {ad_ai_stand();};
	game::self ().state (23.0f, G->ad_dsergeant_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:105
void ad_dsergeant_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB1);
	// void() ad_dsergeant_standB1 =[ $standB1, ad_dsergeant_standB2 ] {ad_ai_stand();};
	game::self ().state (24.0f, G->ad_dsergeant_standB2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:106
void ad_dsergeant_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB2);
	// void() ad_dsergeant_standB2 =[ $standB2, ad_dsergeant_standB3 ] {ad_ai_stand();};
	game::self ().state (25.0f, G->ad_dsergeant_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:107
void ad_dsergeant_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB3);
	// void() ad_dsergeant_standB3 =[ $standB3, ad_dsergeant_standB4 ] {ad_ai_stand();};
	game::self ().state (26.0f, G->ad_dsergeant_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:108
void ad_dsergeant_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB4);
	// void() ad_dsergeant_standB4 =[ $standB4, ad_dsergeant_standB5 ] {ad_ai_stand();};
	game::self ().state (27.0f, G->ad_dsergeant_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:109
void ad_dsergeant_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB5);
	// void() ad_dsergeant_standB5 =[ $standB5, ad_dsergeant_standB6 ] {ad_ai_stand();};
	game::self ().state (28.0f, G->ad_dsergeant_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:110
void ad_dsergeant_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB6);
	// void() ad_dsergeant_standB6 =[ $standB6, ad_dsergeant_standB7 ] {ad_ai_stand();};
	game::self ().state (29.0f, G->ad_dsergeant_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:111
void ad_dsergeant_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB7);
	// void() ad_dsergeant_standB7 =[ $standB7, ad_dsergeant_standB8 ] {ad_ai_stand();};
	game::self ().state (30.0f, G->ad_dsergeant_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:112
void ad_dsergeant_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB8);
	// void() ad_dsergeant_standB8 =[ $standB8, ad_dsergeant_standB9 ] {ad_ai_stand();};
	game::self ().state (31.0f, G->ad_dsergeant_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:113
void ad_dsergeant_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB9);
	// void() ad_dsergeant_standB9 =[ $standB9, ad_dsergeant_standB10 ] {ad_ai_stand();};
	game::self ().state (32.0f, G->ad_dsergeant_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:114
void ad_dsergeant_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB10);
	// void() ad_dsergeant_standB10 =[ $standB10, ad_dsergeant_standB11 ] {ad_ai_stand();};
	game::self ().state (33.0f, G->ad_dsergeant_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:115
void ad_dsergeant_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB11);
	// void() ad_dsergeant_standB11 =[ $standB11, ad_dsergeant_standB12 ] {ad_ai_stand();};
	game::self ().state (34.0f, G->ad_dsergeant_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:116
void ad_dsergeant_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB12);
	// void() ad_dsergeant_standB12 =[ $standB12, ad_dsergeant_standB13 ] {ad_ai_stand();};
	game::self ().state (35.0f, G->ad_dsergeant_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:117
void ad_dsergeant_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB13);
	// void() ad_dsergeant_standB13 =[ $standB13, ad_dsergeant_standB14 ] {ad_ai_stand();};
	game::self ().state (36.0f, G->ad_dsergeant_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:118
void ad_dsergeant_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB14);
	// void() ad_dsergeant_standB14 =[ $standB14, ad_dsergeant_standB15 ] {ad_ai_stand();};
	game::self ().state (37.0f, G->ad_dsergeant_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:119
void ad_dsergeant_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB15);
	// void() ad_dsergeant_standB15 =[ $standB15, ad_dsergeant_standB16 ] {ad_ai_stand();};
	game::self ().state (38.0f, G->ad_dsergeant_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:120
void ad_dsergeant_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB16);
	// void() ad_dsergeant_standB16 =[ $standB16, ad_dsergeant_standB17 ] {ad_ai_stand();};
	game::self ().state (39.0f, G->ad_dsergeant_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:121
void ad_dsergeant_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB17);
	// void() ad_dsergeant_standB17 =[ $standB17, ad_dsergeant_standB18 ] {ad_ai_stand();};
	game::self ().state (40.0f, G->ad_dsergeant_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:122
void ad_dsergeant_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB18);
	// void() ad_dsergeant_standB18 =[ $standB18, ad_dsergeant_standB19 ] {ad_ai_stand();};
	game::self ().state (41.0f, G->ad_dsergeant_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:123
void ad_dsergeant_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB19);
	// void() ad_dsergeant_standB19 =[ $standB19, ad_dsergeant_standB20 ] {ad_ai_stand();};
	game::self ().state (42.0f, G->ad_dsergeant_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:124
void ad_dsergeant_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB20);
	// void() ad_dsergeant_standB20 =[ $standB20, ad_dsergeant_standB21 ] {ad_ai_stand();};
	game::self ().state (43.0f, G->ad_dsergeant_standB21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:125
void ad_dsergeant_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB21);
	// void() ad_dsergeant_standB21 =[ $standB21, ad_dsergeant_standB22 ] {ad_ai_stand();};
	game::self ().state (44.0f, G->ad_dsergeant_standB22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:126
void ad_dsergeant_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB22);
	// void() ad_dsergeant_standB22 =[ $standB22, ad_dsergeant_standB23 ] {ad_ai_stand();};
	game::self ().state (45.0f, G->ad_dsergeant_standB23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:127
void ad_dsergeant_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB23);
	// void() ad_dsergeant_standB23 =[ $standB23, ad_dsergeant_standB24 ] {ad_ai_stand();};
	game::self ().state (46.0f, G->ad_dsergeant_standB24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:128
void ad_dsergeant_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standB24);
	// void() ad_dsergeant_standB24 =[ $standB24, ad_dsergeant_stand1 ] {ad_ai_stand();};
	game::self ().state (47.0f, G->ad_dsergeant_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:131
void ad_dsergeant_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC1);
	// void() ad_dsergeant_standC1 =[ $standC1, ad_dsergeant_standC2 ] {ad_ai_stand();};
	game::self ().state (48.0f, G->ad_dsergeant_standC2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:132
void ad_dsergeant_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC2);
	// void() ad_dsergeant_standC2 =[ $standC2, ad_dsergeant_standC3 ] {ad_ai_stand();};
	game::self ().state (49.0f, G->ad_dsergeant_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:133
void ad_dsergeant_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC3);
	// void() ad_dsergeant_standC3 =[ $standC3, ad_dsergeant_standC4 ] {ad_ai_stand();};
	game::self ().state (50.0f, G->ad_dsergeant_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:134
void ad_dsergeant_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC4);
	// void() ad_dsergeant_standC4 =[ $standC4, ad_dsergeant_standC5 ] {ad_ai_stand();};
	game::self ().state (51.0f, G->ad_dsergeant_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:135
void ad_dsergeant_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC5);
	// void() ad_dsergeant_standC5 =[ $standC5, ad_dsergeant_standC6 ] {ad_ai_stand();};
	game::self ().state (52.0f, G->ad_dsergeant_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:136
void ad_dsergeant_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC6);
	// void() ad_dsergeant_standC6 =[ $standC6, ad_dsergeant_standC7 ] {ad_ai_stand();};
	game::self ().state (53.0f, G->ad_dsergeant_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:137
void ad_dsergeant_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC7);
	// void() ad_dsergeant_standC7 =[ $standC7, ad_dsergeant_standC8 ] {ad_ai_stand();};
	game::self ().state (54.0f, G->ad_dsergeant_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:138
void ad_dsergeant_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC8);
	// void() ad_dsergeant_standC8 =[ $standC8, ad_dsergeant_standC9 ] {ad_ai_stand();};
	game::self ().state (55.0f, G->ad_dsergeant_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:139
void ad_dsergeant_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC9);
	// void() ad_dsergeant_standC9 =[ $standC9, ad_dsergeant_standC10 ] {ad_ai_stand();};
	game::self ().state (56.0f, G->ad_dsergeant_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:140
void ad_dsergeant_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC10);
	// void() ad_dsergeant_standC10 =[ $standC10, ad_dsergeant_standC11 ] {ad_ai_stand();};
	game::self ().state (57.0f, G->ad_dsergeant_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:141
void ad_dsergeant_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC11);
	// void() ad_dsergeant_standC11 =[ $standC11, ad_dsergeant_standC12 ] {ad_ai_stand();};
	game::self ().state (58.0f, G->ad_dsergeant_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:142
void ad_dsergeant_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC12);
	// void() ad_dsergeant_standC12 =[ $standC12, ad_dsergeant_standC13 ] {ad_ai_stand();};
	game::self ().state (59.0f, G->ad_dsergeant_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:143
void ad_dsergeant_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC13);
	// void() ad_dsergeant_standC13 =[ $standC13, ad_dsergeant_standC14 ] {ad_ai_stand();};
	game::self ().state (60.0f, G->ad_dsergeant_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:144
void ad_dsergeant_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC14);
	// void() ad_dsergeant_standC14 =[ $standC14, ad_dsergeant_standC15 ] {ad_ai_stand();};
	game::self ().state (61.0f, G->ad_dsergeant_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:145
void ad_dsergeant_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC15);
	// void() ad_dsergeant_standC15 =[ $standC15, ad_dsergeant_standC16 ] {ad_ai_stand();};
	game::self ().state (62.0f, G->ad_dsergeant_standC16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:146
void ad_dsergeant_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC16);
	// void() ad_dsergeant_standC16 =[ $standC16, ad_dsergeant_standC17 ] {ad_ai_stand();};
	game::self ().state (63.0f, G->ad_dsergeant_standC17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:147
void ad_dsergeant_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC17);
	// void() ad_dsergeant_standC17 =[ $standC17, ad_dsergeant_standC18 ] {ad_ai_stand();};
	game::self ().state (64.0f, G->ad_dsergeant_standC18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:148
void ad_dsergeant_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC18);
	// void() ad_dsergeant_standC18 =[ $standC18, ad_dsergeant_standC19 ] {ad_ai_stand();};
	game::self ().state (65.0f, G->ad_dsergeant_standC19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:149
void ad_dsergeant_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC19);
	// void() ad_dsergeant_standC19 =[ $standC19, ad_dsergeant_standC20 ] {ad_ai_stand();};
	game::self ().state (66.0f, G->ad_dsergeant_standC20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:150
void ad_dsergeant_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC20);
	// void() ad_dsergeant_standC20 =[ $standC20, ad_dsergeant_standC21 ] {ad_ai_stand();};
	game::self ().state (67.0f, G->ad_dsergeant_standC21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:151
void ad_dsergeant_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC21);
	// void() ad_dsergeant_standC21 =[ $standC21, ad_dsergeant_standC22 ] {ad_ai_stand();};
	game::self ().state (68.0f, G->ad_dsergeant_standC22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:152
void ad_dsergeant_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC22);
	// void() ad_dsergeant_standC22 =[ $standC22, ad_dsergeant_standC23 ] {ad_ai_stand();};
	game::self ().state (69.0f, G->ad_dsergeant_standC23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:153
void ad_dsergeant_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC23);
	// void() ad_dsergeant_standC23 =[ $standC23, ad_dsergeant_standC24 ] {ad_ai_stand();};
	game::self ().state (70.0f, G->ad_dsergeant_standC24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:154
void ad_dsergeant_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standC24);
	// void() ad_dsergeant_standC24 =[ $standC24, ad_dsergeant_stand1 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_dsergeant_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:158
void ad_dsergeant_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD1);
	// void() ad_dsergeant_standD1 =[ $standD1, ad_dsergeant_standD2 ] {ad_ai_stand();
	game::self ().state (72.0f, G->ad_dsergeant_standD2);
	qc::ad_ai_stand ();
	// sound (self, ad_CHAN_VOICE, "dknight/dserg_hbreath.wav", 1,  ad_ATTN_IDLE);};
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dknight_dserg_hbreath_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_dsergeant.qc:160
void ad_dsergeant_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD2);
	// void() ad_dsergeant_standD2 =[ $standD2, ad_dsergeant_standD3 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_dsergeant_standD3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:161
void ad_dsergeant_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD3);
	// void() ad_dsergeant_standD3 =[ $standD4, ad_dsergeant_standD4 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_dsergeant_standD4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:162
void ad_dsergeant_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD4);
	// void() ad_dsergeant_standD4 =[ $standD6, ad_dsergeant_standD5 ] {ad_ai_stand();};
	game::self ().state (77.0f, G->ad_dsergeant_standD5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:163
void ad_dsergeant_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD5);
	// void() ad_dsergeant_standD5 =[ $standD8, ad_dsergeant_standD6 ] {ad_ai_stand();};
	game::self ().state (79.0f, G->ad_dsergeant_standD6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:164
void ad_dsergeant_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD6);
	// void() ad_dsergeant_standD6 =[ $standD9, ad_dsergeant_standD7 ] {ad_ai_stand();};
	game::self ().state (80.0f, G->ad_dsergeant_standD7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:165
void ad_dsergeant_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD7);
	// void() ad_dsergeant_standD7 =[ $standD10, ad_dsergeant_standD8 ] {ad_ai_stand();};
	game::self ().state (81.0f, G->ad_dsergeant_standD8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:166
void ad_dsergeant_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD8);
	// void() ad_dsergeant_standD8 =[ $standD11, ad_dsergeant_standD9 ] {ad_ai_stand();};
	game::self ().state (82.0f, G->ad_dsergeant_standD9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:167
void ad_dsergeant_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD9);
	// void() ad_dsergeant_standD9 =[ $standD12, ad_dsergeant_standD10 ] {ad_ai_stand();};
	game::self ().state (83.0f, G->ad_dsergeant_standD10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:168
void ad_dsergeant_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD10);
	// void() ad_dsergeant_standD10 =[ $standD13, ad_dsergeant_standD11 ] {ad_ai_stand();};
	game::self ().state (84.0f, G->ad_dsergeant_standD11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:169
void ad_dsergeant_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD11);
	// void() ad_dsergeant_standD11 =[ $standD14, ad_dsergeant_standD12 ] {ad_ai_stand();};
	game::self ().state (85.0f, G->ad_dsergeant_standD12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:170
void ad_dsergeant_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD12);
	// void() ad_dsergeant_standD12 =[ $standD15, ad_dsergeant_standD13 ] {ad_ai_stand();};
	game::self ().state (86.0f, G->ad_dsergeant_standD13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:171
void ad_dsergeant_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD13);
	// void() ad_dsergeant_standD13 =[ $standD16, ad_dsergeant_standD14 ] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_dsergeant_standD14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:172
void ad_dsergeant_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD14);
	// void() ad_dsergeant_standD14 =[ $standD17, ad_dsergeant_standD15 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_dsergeant_standD15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:173
void ad_dsergeant_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD15);
	// void() ad_dsergeant_standD15 =[ $standD19, ad_dsergeant_standD16 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_dsergeant_standD16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:174
void ad_dsergeant_standD16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD16);
	// void() ad_dsergeant_standD16 =[ $standD21, ad_dsergeant_standD17 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_dsergeant_standD17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:175
void ad_dsergeant_standD17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD17);
	// void() ad_dsergeant_standD17 =[ $standD23, ad_dsergeant_standD18 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_dsergeant_standD18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:176
void ad_dsergeant_standD18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD18);
	// void() ad_dsergeant_standD18 =[ $standD24, ad_dsergeant_standD19 ] {ad_ai_stand();};
	game::self ().state (95.0f, G->ad_dsergeant_standD19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:177
void ad_dsergeant_standD19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD19);
	// void() ad_dsergeant_standD19 =[ $standD25, ad_dsergeant_standD20 ] {ad_ai_stand();};
	game::self ().state (96.0f, G->ad_dsergeant_standD20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:178
void ad_dsergeant_standD20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD20);
	// void() ad_dsergeant_standD20 =[ $standD26, ad_dsergeant_standD21 ] {ad_ai_stand();};
	game::self ().state (97.0f, G->ad_dsergeant_standD21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:179
void ad_dsergeant_standD21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD21);
	// void() ad_dsergeant_standD21 =[ $standD27, ad_dsergeant_standD22 ] {ad_ai_stand();};
	game::self ().state (98.0f, G->ad_dsergeant_standD22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:180
void ad_dsergeant_standD22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD22);
	// void() ad_dsergeant_standD22 =[ $standD28, ad_dsergeant_standD23 ] {ad_ai_stand();};
	game::self ().state (99.0f, G->ad_dsergeant_standD23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:181
void ad_dsergeant_standD23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD23);
	// void() ad_dsergeant_standD23 =[ $standD29, ad_dsergeant_standD24 ] {ad_ai_stand();};
	game::self ().state (100.0f, G->ad_dsergeant_standD24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:182
void ad_dsergeant_standD24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_standD24);
	// void() ad_dsergeant_standD24 =[ $standD30, ad_dsergeant_stand1 ] {ad_ai_stand();};
	game::self ().state (101.0f, G->ad_dsergeant_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:185
void ad_dsergeant_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand1);
	// void() ad_dsergeant_stand1 =[ $stand1, ad_dsergeant_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (0.0f, G->ad_dsergeant_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:186
void ad_dsergeant_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand2);
	// void() ad_dsergeant_stand2 =[ $stand2, ad_dsergeant_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dsergeant_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:187
void ad_dsergeant_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand3);
	// void() ad_dsergeant_stand3 =[ $stand3, ad_dsergeant_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dsergeant_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:188
void ad_dsergeant_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand4);
	// void() ad_dsergeant_stand4 =[ $stand4, ad_dsergeant_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dsergeant_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:189
void ad_dsergeant_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand5);
	// void() ad_dsergeant_stand5 =[ $stand5, ad_dsergeant_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dsergeant_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:190
void ad_dsergeant_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand6);
	// void() ad_dsergeant_stand6 =[ $stand6, ad_dsergeant_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dsergeant_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:191
void ad_dsergeant_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand7);
	// void() ad_dsergeant_stand7 =[ $stand7, ad_dsergeant_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dsergeant_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:192
void ad_dsergeant_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand8);
	// void() ad_dsergeant_stand8 =[ $stand8, ad_dsergeant_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dsergeant_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:193
void ad_dsergeant_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand9);
	// void() ad_dsergeant_stand9 =[ $stand9, ad_dsergeant_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dsergeant_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:194
void ad_dsergeant_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand10);
	// void() ad_dsergeant_stand10 =[ $stand10, ad_dsergeant_stand11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_dsergeant_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:195
void ad_dsergeant_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand11);
	// void() ad_dsergeant_stand11 =[ $stand11, ad_dsergeant_stand12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_dsergeant_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:196
void ad_dsergeant_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_stand12);
	// void() ad_dsergeant_stand12 =[ $stand12, ad_dsergeant_stand1 ] {
	game::self ().state (11.0f, G->ad_dsergeant_stand1);
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		game::self ().set (&qfields::lefty, E (G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			frame.loop ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			F (OFS_RETURN) = qbi::rint (qbi::random () * 4.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dsergeant_standD1;    // Big Sigh
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standD1);
			// else if (self.lip < 2) self.think = ad_dsergeant_standC1; // Look at weapon
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standC1);
			// else if (self.lip < 3) self.think = ad_dsergeant_standA1; // Shoulder hunch
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standA1);
			// else self.think = ad_dsergeant_standB1;           // Look around
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standB1);
			// ad_ai_stand();};
		}
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:212
void ad_dsergeant_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk1);
	// void() ad_dsergeant_walk1 =[ $walk1,  ad_dsergeant_walk2 ] {ad_monster_idle_sound();
	game::self ().state (103.0f, G->ad_dsergeant_walk2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dsergeant.qc:214
void ad_dsergeant_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk2);
	// void() ad_dsergeant_walk2 =[ $walk2,  ad_dsergeant_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (104.0f, G->ad_dsergeant_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dsergeant.qc:215
void ad_dsergeant_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk3);
	// void() ad_dsergeant_walk3 =[ $walk3,  ad_dsergeant_walk4 ] {ad_ai_walk(5);};
	game::self ().state (105.0f, G->ad_dsergeant_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dsergeant.qc:216
void ad_dsergeant_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk4);
	// void() ad_dsergeant_walk4 =[ $walk4,  ad_dsergeant_walk5 ] {ad_ai_walk(4);};
	game::self ().state (106.0f, G->ad_dsergeant_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dsergeant.qc:217
void ad_dsergeant_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk5);
	// void() ad_dsergeant_walk5 =[ $walk5,  ad_dsergeant_walk6 ] {ad_ai_walk(4);};
	game::self ().state (107.0f, G->ad_dsergeant_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dsergeant.qc:218
void ad_dsergeant_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk6);
	// void() ad_dsergeant_walk6 =[ $walk6,  ad_dsergeant_walk7 ] {ad_ai_walk(2);};
	game::self ().state (108.0f, G->ad_dsergeant_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dsergeant.qc:219
void ad_dsergeant_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk7);
	// void() ad_dsergeant_walk7 =[ $walk7,  ad_dsergeant_walk8 ] {ad_ai_walk(2);};
	game::self ().state (109.0f, G->ad_dsergeant_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dsergeant.qc:220
void ad_dsergeant_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk8);
	// void() ad_dsergeant_walk8 =[ $walk8,  ad_dsergeant_walk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (110.0f, G->ad_dsergeant_walk9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dsergeant.qc:221
void ad_dsergeant_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk9);
	// void() ad_dsergeant_walk9 =[ $walk9,  ad_dsergeant_walk10] {ad_ai_walk(3);};
	game::self ().state (111.0f, G->ad_dsergeant_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dsergeant.qc:222
void ad_dsergeant_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk10);
	// void() ad_dsergeant_walk10=[ $walk10, ad_dsergeant_walk11] {ad_ai_walk(4);};
	game::self ().state (112.0f, G->ad_dsergeant_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dsergeant.qc:223
void ad_dsergeant_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk11);
	// void() ad_dsergeant_walk11=[ $walk11, ad_dsergeant_walk12] {ad_ai_walk(3);};
	game::self ().state (113.0f, G->ad_dsergeant_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dsergeant.qc:224
void ad_dsergeant_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk12);
	// void() ad_dsergeant_walk12=[ $walk12, ad_dsergeant_walk13] {ad_ai_walk(4);};
	game::self ().state (114.0f, G->ad_dsergeant_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dsergeant.qc:225
void ad_dsergeant_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk13);
	// void() ad_dsergeant_walk13=[ $walk13, ad_dsergeant_walk14] {ad_ai_walk(6);};
	game::self ().state (115.0f, G->ad_dsergeant_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dsergeant.qc:226
void ad_dsergeant_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_walk14);
	// void() ad_dsergeant_walk14=[ $walk14, ad_dsergeant_walk1 ] {ad_ai_walk(2);};
	game::self ().state (116.0f, G->ad_dsergeant_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dsergeant.qc:229
void ad_dsergeant_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run1);
	// void() ad_dsergeant_run1 =[ $run1, ad_dsergeant_run2 ] {ad_monster_idle_sound();
	game::self ().state (117.0f, G->ad_dsergeant_run2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dsergeant.qc:231
void ad_dsergeant_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run2);
	// void() ad_dsergeant_run2 =[ $run2, ad_dsergeant_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (118.0f, G->ad_dsergeant_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dsergeant.qc:232
void ad_dsergeant_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run3);
	// void() ad_dsergeant_run3 =[ $run3, ad_dsergeant_run4 ] {ad_ai_run(16);};
	game::self ().state (119.0f, G->ad_dsergeant_run4);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dsergeant.qc:233
void ad_dsergeant_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run4);
	// void() ad_dsergeant_run4 =[ $run4, ad_dsergeant_run5 ] {ad_ai_run(14);};
	game::self ().state (120.0f, G->ad_dsergeant_run5);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_dsergeant.qc:234
void ad_dsergeant_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run5);
	// void() ad_dsergeant_run5 =[ $run5, ad_dsergeant_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (121.0f, G->ad_dsergeant_run6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dsergeant.qc:235
void ad_dsergeant_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_run6);
	// void() ad_dsergeant_run6 =[ $run6, ad_dsergeant_run1 ] {ad_ai_run(13);};
	game::self ().state (122.0f, G->ad_dsergeant_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_dsergeant.qc:239
void ad_CheckForSergeantCharge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckForSergeantCharge);
	float t0;
	int t1;
	// self.ad_attack_timer = time + 0.3;
	self.set (&qfields::ad_attack_timer, G->time + 0.300000012f);
	// self.height = fabs(self.origin_z - self.enemy.origin_z);
	self.set (&qfields::height, qbi::fabs (self->origin.z - E (self->enemy)->origin.z));
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.think = self.ad_th_melee;
		self.set (&qfields::think, self->ad_th_melee);
		// };
		return;
	}
	// else if (ad_visblocked(self.enemy) || self.height > ad_MONAI_CHARGEZAXIS) {
	t0 = qc::ad_visblocked (self, self->enemy);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (self->height > G->VR_MELEE_JUMP_);
	}
	if (t0 || QF (t1))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = ad_dsergeant_run1;
		self.set (&qfields::think, G->ad_dsergeant_run1);
	}
	// };
}

// ad/ad_mon_dsergeant.qc:257
void ad_dsergeant_char_b1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b1);
	// void() ad_dsergeant_char_b1 =[ $char_b1, ad_dsergeant_char_b2 ] {ad_ai_charge(23);
	self.state (217.0f, G->ad_dsergeant_char_b2);
	qc::ad_ai_charge (self, 23.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:259
void ad_dsergeant_char_b2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b2);
	// void() ad_dsergeant_char_b2 =[ $char_b2, ad_dsergeant_char_b3 ] {ad_ai_charge(17);
	self.state (218.0f, G->ad_dsergeant_char_b3);
	qc::ad_ai_charge (self, 17.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:261
void ad_dsergeant_char_b3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b3);
	// void() ad_dsergeant_char_b3 =[ $char_b3, ad_dsergeant_char_b4 ] {ad_ai_charge(12);
	self.state (219.0f, G->ad_dsergeant_char_b4);
	qc::ad_ai_charge (self, 12.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:263
void ad_dsergeant_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b4);
	// void() ad_dsergeant_char_b4 =[ $char_b4, ad_dsergeant_char_b5 ] {ad_ai_charge(22);
	game::self ().state (220.0f, G->ad_dsergeant_char_b5);
	qc::ad_ai_charge (game::self (), 22.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:265
void ad_dsergeant_char_b5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b5);
	// void() ad_dsergeant_char_b5 =[ $char_b5, ad_dsergeant_char_b6 ] {ad_ai_charge(18);
	self.state (221.0f, G->ad_dsergeant_char_b6);
	qc::ad_ai_charge (self, 18.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:267
void ad_dsergeant_char_b6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_b6);
	// void() ad_dsergeant_char_b6 =[ $char_b6, ad_dsergeant_char_b1 ] {ad_ai_charge(8);
	self.state (222.0f, G->ad_dsergeant_char_b1);
	qc::ad_ai_charge (self, 8.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:272
void ad_dsergeant_char_a1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a1);
	// void() ad_dsergeant_char_a1 =[ $char_a1, ad_dsergeant_char_a2 ] {ad_ai_charge(20);
	self.state (205.0f, G->ad_dsergeant_char_a2);
	qc::ad_ai_charge (self, 20.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:274
void ad_dsergeant_char_a2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a2);
	// void() ad_dsergeant_char_a2 =[ $char_a2, ad_dsergeant_char_a3 ] {ad_ai_charge(25);
	self.state (206.0f, G->ad_dsergeant_char_a3);
	qc::ad_ai_charge (self, 25.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:276
void ad_dsergeant_char_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a3);
	// void() ad_dsergeant_char_a3 =[ $char_a3, ad_dsergeant_char_a4 ] {ad_ai_charge(18);
	game::self ().state (207.0f, G->ad_dsergeant_char_a4);
	qc::ad_ai_charge (game::self (), 18.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:278
void ad_dsergeant_char_a4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a4);
	// void() ad_dsergeant_char_a4 =[ $char_a4, ad_dsergeant_char_a5 ] {ad_ai_charge(16);
	self.state (208.0f, G->ad_dsergeant_char_a5);
	qc::ad_ai_charge (self, 16.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:280
void ad_dsergeant_char_a5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a5);
	// void() ad_dsergeant_char_a5 =[ $char_a5, ad_dsergeant_char_a6 ] {ad_ai_charge(14);
	self.state (209.0f, G->ad_dsergeant_char_a6);
	qc::ad_ai_charge (self, 14.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:282
void ad_dsergeant_char_a6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a6);
	// void() ad_dsergeant_char_a6 =[ $char_a6, ad_dsergeant_char_a7 ] {ad_ai_charge(20);
	self.state (210.0f, G->ad_dsergeant_char_a7);
	qc::ad_ai_charge (self, 20.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:284
void ad_dsergeant_char_a7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a7);
	// void() ad_dsergeant_char_a7 =[ $char_a7, ad_dsergeant_char_a8 ] {ad_ai_charge(21);
	self.state (211.0f, G->ad_dsergeant_char_a8);
	qc::ad_ai_charge (self, 21.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:286
void ad_dsergeant_char_a8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a8);
	// void() ad_dsergeant_char_a8 =[ $char_a8, ad_dsergeant_char_a9 ] {ad_ai_charge(13);
	self.state (212.0f, G->ad_dsergeant_char_a9);
	qc::ad_ai_charge (self, 13.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:288
void ad_dsergeant_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a9);
	// void() ad_dsergeant_char_a9 =[ $char_a9, ad_dsergeant_char_a10] { ad_ai_charge(20);
	game::self ().state (213.0f, G->ad_dsergeant_char_a10);
	qc::ad_ai_charge (game::self (), 20.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:290
void ad_dsergeant_char_a10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a10);
	// void() ad_dsergeant_char_a10=[ $char_a10,ad_dsergeant_char_a11] {ad_ai_charge(20);
	self.state (214.0f, G->ad_dsergeant_char_a11);
	qc::ad_ai_charge (self, 20.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:292
void ad_dsergeant_char_a11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a11);
	// void() ad_dsergeant_char_a11=[ $char_a11,ad_dsergeant_char_a12] {ad_ai_charge(18);
	self.state (215.0f, G->ad_dsergeant_char_a12);
	qc::ad_ai_charge (self, 18.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:294
void ad_dsergeant_char_a12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_char_a12);
	// void() ad_dsergeant_char_a12=[ $char_a12,ad_dsergeant_char_b1 ] {ad_ai_charge(16);
	self.state (216.0f, G->ad_dsergeant_char_b1);
	qc::ad_ai_charge (self, 16.0f);
	// ad_CheckForSergeantCharge();};
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:299
void ad_dsergeant_charging ()
{
	const FnFrame frame (fnum::ad_dsergeant_charging);
	bool t0;
	// if (random() < 0.35) ad_dsergeant_char_a1 (); // Slow left+right swing
	t0 = qbi::random () < 0.349999994f;
	if (t0)
	{
		qc::ad_dsergeant_char_a1 (game::self ());
		// };
		return;
	}
	// else ad_dsergeant_char_b1 ();         // fast spin around head
	qc::ad_dsergeant_char_b1 (game::self ());
	// };
}

// ad/ad_mon_dsergeant.qc:306
void ad_dsergeant_slice1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice1);
	// void() ad_dsergeant_slice1 =[ $slice2, ad_dsergeant_slice2 ] {ad_ai_charge(9);};
	self.state (124.0f, G->ad_dsergeant_slice2);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_dsergeant.qc:307
void ad_dsergeant_slice2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice2);
	// void() ad_dsergeant_slice2 =[ $slice4, ad_dsergeant_slice3 ] {ad_ai_charge(6);ad_monster_footstep(ad_FALSE);};
	self.state (126.0f, G->ad_dsergeant_slice3);
	qc::ad_ai_charge (self, 6.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:308
void ad_dsergeant_slice3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice3);
	// void() ad_dsergeant_slice3 =[ $slice5, ad_dsergeant_slice4 ] {ad_ai_charge(13);};
	self.state (127.0f, G->ad_dsergeant_slice4);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dsergeant.qc:309
void ad_dsergeant_slice4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice4);
	// void() ad_dsergeant_slice4 =[ $slice6, ad_dsergeant_slice5 ] {ad_ai_charge(4);
	self.state (128.0f, G->ad_dsergeant_slice5);
	qc::ad_ai_charge (self, 4.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_SIDESWING);};
	qc::ad_dsergeant_grunt_sound (self, G->TRUE_);
}

// ad/ad_mon_dsergeant.qc:311
void ad_dsergeant_slice5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice5);
	// void() ad_dsergeant_slice5 =[ $slice7, ad_dsergeant_slice6 ] {ad_ai_charge(7);ad_monster_footstep(ad_FALSE);};
	self.state (129.0f, G->ad_dsergeant_slice6);
	qc::ad_ai_charge (self, 7.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:312
void ad_dsergeant_slice6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice6);
	// void() ad_dsergeant_slice6 =[ $slice8, ad_dsergeant_slice7 ] {ad_ai_charge(15);ad_dsergeant_sword_sound();};
	self.state (130.0f, G->ad_dsergeant_slice7);
	qc::ad_ai_charge (self, 15.0f);
	qc::ad_dsergeant_sword_sound (self);
}

// ad/ad_mon_dsergeant.qc:313
void ad_dsergeant_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice7);
	// void() ad_dsergeant_slice7 =[ $slice9, ad_dsergeant_slice8 ] {ad_ai_charge(8);
	game::self ().state (131.0f, G->ad_dsergeant_slice8);
	qc::ad_ai_charge (game::self (), 8.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
}

// ad/ad_mon_dsergeant.qc:315
void ad_dsergeant_slice8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice8);
	// void() ad_dsergeant_slice8 =[ $slice10, ad_dsergeant_slice9 ] {ad_ai_charge(2);ad_monster_footstep(ad_FALSE);};
	self.state (132.0f, G->ad_dsergeant_slice9);
	qc::ad_ai_charge (self, 2.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:316
void ad_dsergeant_slice9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice9);
	// void() ad_dsergeant_slice9 =[ $slice11, ad_dsergeant_slice10 ] {ad_ai_charge(0);};
	self.state (133.0f, G->ad_dsergeant_slice10);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:317
void ad_dsergeant_slice10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice10);
	// void() ad_dsergeant_slice10 =[ $slice13, ad_dsergeant_slice11 ] {ad_ai_charge(0);ad_monster_footstep(ad_FALSE);};
	self.state (135.0f, G->ad_dsergeant_slice11);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:318
void ad_dsergeant_slice11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_slice11);
	// void() ad_dsergeant_slice11 =[ $slice14, ad_dsergeant_run1 ] {ad_ai_charge(3);};
	self.state (136.0f, G->ad_dsergeant_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dsergeant.qc:322
void ad_dsergeant_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash1);
	// void() ad_dsergeant_smash1 =[ $smash2, ad_dsergeant_smash3 ] {ad_ai_charge(1);};
	self.state (139.0f, G->ad_dsergeant_smash3);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dsergeant.qc:323
void ad_dsergeant_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash3);
	// void() ad_dsergeant_smash3 =[ $smash3, ad_dsergeant_smash4 ] {ad_ai_charge(13);};
	self.state (140.0f, G->ad_dsergeant_smash4);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dsergeant.qc:324
void ad_dsergeant_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash4);
	// void() ad_dsergeant_smash4 =[ $smash4, ad_dsergeant_smash5 ] {ad_ai_charge(9);ad_monster_footstep(ad_FALSE);};
	self.state (141.0f, G->ad_dsergeant_smash5);
	qc::ad_ai_charge (self, 9.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:325
void ad_dsergeant_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash5);
	// void() ad_dsergeant_smash5 =[ $smash5, ad_dsergeant_smash6 ] {ad_ai_charge(11);
	self.state (142.0f, G->ad_dsergeant_smash6);
	qc::ad_ai_charge (self, 11.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_OVERSMASH);};
	qc::ad_dsergeant_grunt_sound (self, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_dsergeant.qc:327
void ad_dsergeant_smash6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash6);
	// void() ad_dsergeant_smash6 =[ $smash6, ad_dsergeant_smash7 ] {ad_ai_charge(10);ad_dsergeant_sword_sound();};
	self.state (143.0f, G->ad_dsergeant_smash7);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_dsergeant_sword_sound (self);
}

// ad/ad_mon_dsergeant.qc:328
void ad_dsergeant_smash7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash7);
	// void() ad_dsergeant_smash7 =[ $smash7, ad_dsergeant_smash8 ] {ad_ai_charge(7);};
	self.state (144.0f, G->ad_dsergeant_smash8);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dsergeant.qc:329
void ad_dsergeant_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash8);
	// void() ad_dsergeant_smash8 =[ $smash8, ad_dsergeant_smash9 ] {ad_ai_charge(12);
	game::self ().state (145.0f, G->ad_dsergeant_smash9);
	qc::ad_ai_charge (game::self (), 12.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);ad_monster_footstep(ad_FALSE);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:331
void ad_dsergeant_smash9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash9);
	// void() ad_dsergeant_smash9 =[ $smash9, ad_dsergeant_smash10 ] {ad_ai_charge(2);};
	self.state (146.0f, G->ad_dsergeant_smash10);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dsergeant.qc:332
void ad_dsergeant_smash10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash10);
	// void() ad_dsergeant_smash10 =[ $smash10, ad_dsergeant_smash11 ] {ad_ai_charge(3);};
	self.state (147.0f, G->ad_dsergeant_smash11);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dsergeant.qc:333
void ad_dsergeant_smash11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash11);
	// void() ad_dsergeant_smash11 =[ $smash11, ad_dsergeant_smash12 ] {ad_ai_charge(0);};
	self.state (148.0f, G->ad_dsergeant_smash12);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:334
void ad_dsergeant_smash12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash12);
	// void() ad_dsergeant_smash12 =[ $smash12, ad_dsergeant_smash13 ] {ad_ai_charge(0);};
	self.state (149.0f, G->ad_dsergeant_smash13);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:335
void ad_dsergeant_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash13);
	// void() ad_dsergeant_smash13 =[ $smash13, ad_dsergeant_smash14 ] {ad_ai_charge(0);};
	self.state (150.0f, G->ad_dsergeant_smash14);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:336
void ad_dsergeant_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_smash14);
	// void() ad_dsergeant_smash14 =[ $smash14, ad_dsergeant_run1 ] {ad_ai_charge(0);};
	self.state (151.0f, G->ad_dsergeant_run1);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:340
void ad_dsergeant_watk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk1);
	// void() ad_dsergeant_watk1 =[ $w_attack1, ad_dsergeant_watk2 ] {ad_ai_charge(2);};
	self.state (153.0f, G->ad_dsergeant_watk2);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dsergeant.qc:341
void ad_dsergeant_watk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk2);
	// void() ad_dsergeant_watk2 =[ $w_attack2, ad_dsergeant_watk3 ] {ad_ai_charge(0);ad_monster_footstep(ad_FALSE);};
	self.state (154.0f, G->ad_dsergeant_watk3);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:342
void ad_dsergeant_watk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk3);
	// void() ad_dsergeant_watk3 =[ $w_attack3, ad_dsergeant_watk4 ] {ad_ai_charge(0);};
	self.state (155.0f, G->ad_dsergeant_watk4);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:343
void ad_dsergeant_watk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk4);
	// void() ad_dsergeant_watk4 =[ $w_attack4, ad_dsergeant_watk5 ] {ad_ai_charge(0);ad_dsergeant_sword_sound();};
	self.state (156.0f, G->ad_dsergeant_watk5);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dsergeant_sword_sound (self);
}

// ad/ad_mon_dsergeant.qc:344
void ad_dsergeant_watk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk5);
	// void() ad_dsergeant_watk5 =[ $w_attack5, ad_dsergeant_watk6 ] {ad_ai_charge(0);
	self.state (157.0f, G->ad_dsergeant_watk6);
	qc::ad_ai_charge (self, 0.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	qc::ad_dsergeant_grunt_sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ad/ad_mon_dsergeant.qc:346
void ad_dsergeant_watk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk6);
	// void() ad_dsergeant_watk6 =[ $w_attack6, ad_dsergeant_watk7 ] {ad_ai_charge(0);};
	self.state (158.0f, G->ad_dsergeant_watk7);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:347
void ad_dsergeant_watk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk7);
	// void() ad_dsergeant_watk7 =[ $w_attack7, ad_dsergeant_watk8 ] {ad_ai_charge(1);
	game::self ().state (159.0f, G->ad_dsergeant_watk8);
	qc::ad_ai_charge (game::self (), 1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_monster_footstep(ad_FALSE);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:349
void ad_dsergeant_watk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk8);
	// void() ad_dsergeant_watk8 =[ $w_attack8, ad_dsergeant_watk9 ] {ad_ai_charge(4);};
	self.state (160.0f, G->ad_dsergeant_watk9);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dsergeant.qc:350
void ad_dsergeant_watk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk9);
	// void() ad_dsergeant_watk9 =[ $w_attack9, ad_dsergeant_watk10] {ad_ai_charge(5);};
	self.state (161.0f, G->ad_dsergeant_watk10);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dsergeant.qc:351
void ad_dsergeant_watk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk10);
	// void() ad_dsergeant_watk10=[ $w_attack10,ad_dsergeant_watk11] {ad_ai_charge(3);};
	self.state (162.0f, G->ad_dsergeant_watk11);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dsergeant.qc:352
void ad_dsergeant_watk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk11);
	// void() ad_dsergeant_watk11=[ $w_attack11,ad_dsergeant_watk12] {ad_ai_charge(2);};
	self.state (163.0f, G->ad_dsergeant_watk12);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dsergeant.qc:353
void ad_dsergeant_watk12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk12);
	// void() ad_dsergeant_watk12=[ $w_attack12,ad_dsergeant_watk13] {ad_ai_charge(2);};
	self.state (164.0f, G->ad_dsergeant_watk13);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dsergeant.qc:354
void ad_dsergeant_watk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk13);
	// void() ad_dsergeant_watk13=[ $w_attack13,ad_dsergeant_watk14] {ad_ai_charge(0);};
	self.state (165.0f, G->ad_dsergeant_watk14);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dsergeant.qc:355
void ad_dsergeant_watk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk14);
	// void() ad_dsergeant_watk14=[ $w_attack14,ad_dsergeant_watk15] {ad_ai_charge(0);
	self.state (166.0f, G->ad_dsergeant_watk15);
	qc::ad_ai_charge (self, 0.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	qc::ad_dsergeant_grunt_sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ad/ad_mon_dsergeant.qc:357
void ad_dsergeant_watk15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk15);
	// void() ad_dsergeant_watk15=[ $w_attack15,ad_dsergeant_watk16] {ad_ai_charge(0);ad_dsergeant_sword_sound();};
	self.state (167.0f, G->ad_dsergeant_watk16);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dsergeant_sword_sound (self);
}

// ad/ad_mon_dsergeant.qc:358
void ad_dsergeant_watk16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk16);
	// void() ad_dsergeant_watk16=[ $w_attack16,ad_dsergeant_watk17] {ad_ai_charge(1);ad_monster_footstep(ad_FALSE);};
	self.state (168.0f, G->ad_dsergeant_watk17);
	qc::ad_ai_charge (self, 1.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:359
void ad_dsergeant_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk17);
	// void() ad_dsergeant_watk17=[ $w_attack17,ad_dsergeant_watk18] {ad_ai_charge(1);
	game::self ().state (169.0f, G->ad_dsergeant_watk18);
	qc::ad_ai_charge (game::self (), 1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
}

// ad/ad_mon_dsergeant.qc:361
void ad_dsergeant_watk18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk18);
	// void() ad_dsergeant_watk18=[ $w_attack18,ad_dsergeant_watk19] {ad_ai_charge(3);};
	self.state (170.0f, G->ad_dsergeant_watk19);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dsergeant.qc:362
void ad_dsergeant_watk19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk19);
	// void() ad_dsergeant_watk19=[ $w_attack19,ad_dsergeant_watk20] {ad_ai_charge(4);};
	self.state (171.0f, G->ad_dsergeant_watk20);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dsergeant.qc:363
void ad_dsergeant_watk20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk20);
	// void() ad_dsergeant_watk20=[ $w_attack20,ad_dsergeant_watk21] {ad_ai_charge(6);};
	self.state (172.0f, G->ad_dsergeant_watk21);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_dsergeant.qc:364
void ad_dsergeant_watk21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk21);
	// void() ad_dsergeant_watk21=[ $w_attack21,ad_dsergeant_watk22] {ad_ai_charge(7);};
	self.state (173.0f, G->ad_dsergeant_watk22);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dsergeant.qc:365
void ad_dsergeant_watk22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_watk22);
	// void() ad_dsergeant_watk22=[ $w_attack22,ad_dsergeant_run1 ] {ad_ai_charge(3);};
	self.state (174.0f, G->ad_dsergeant_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dsergeant.qc:369
void ad_dsergeant_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_melee);
	// self.ad_meleeattack = random();
	self.set (&qfields::ad_meleeattack, qbi::random ());
	// if (self.ad_meleeattack < 0.4) ad_dsergeant_slice1 ();
	if (self->ad_meleeattack < 0.400000006f)
	{
		qc::ad_dsergeant_slice1 (self);
		// };
		return;
	}
	// else if (self.ad_meleeattack < 0.9) ad_dsergeant_smash1 ();
	if (self->ad_meleeattack < 0.899999976f)
	{
		qc::ad_dsergeant_smash1 (self);
		// };
		return;
	}
	// else ad_dsergeant_watk1 ();
	qc::ad_dsergeant_watk1 (self);
	// };
}

// ad/ad_mon_dsergeant.qc:380
void ad_SergMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SergMissile);
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "dknight/dserg_magic.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dknight_dserg_magic_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SERGMISSILE + (ad_skill * ad_SPEED_SERGSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_PARTICLE_STYLE_SRING + (G->ad_skill * G->VR_MELEE_JUMP_));
	// ad_Launch_HomingMissile (self.ad_attack_offset, '0 0 10', ad_CT_PROJ_SERG, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile (self, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SERG, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dsergeant.qc:396
void ad_dsergeant_magicc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc1);
	float t0;
	// void() ad_dsergeant_magicc1 =[ $magicc2, ad_dsergeant_magicc2 ] {ad_ai_face();
	self.state (176.0f, G->ad_dsergeant_magicc2);
	qc::ad_ai_face (self);
	// ad_SUB_AttackFinished (2 + random()*2);
	t0 = qbi::random () * 2.0f;
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// };
}

// ad/ad_mon_dsergeant.qc:400
void ad_dsergeant_magicc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc2);
	// void() ad_dsergeant_magicc2 =[ $magicc3, ad_dsergeant_magicc3 ] {ad_ai_face();};
	self.state (177.0f, G->ad_dsergeant_magicc3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:401
void ad_dsergeant_magicc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc3);
	// void() ad_dsergeant_magicc3 =[ $magicc4, ad_dsergeant_magicc4 ] {ad_ai_face();};
	self.state (178.0f, G->ad_dsergeant_magicc4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:402
void ad_dsergeant_magicc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc4);
	// void() ad_dsergeant_magicc4 =[ $magicc5, ad_dsergeant_magicc5 ] {ad_ai_face();};
	self.state (179.0f, G->ad_dsergeant_magicc5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:403
void ad_dsergeant_magicc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc5);
	// void() ad_dsergeant_magicc5 =[ $magicc6, ad_dsergeant_magicc6 ] {ad_ai_face();};
	self.state (180.0f, G->ad_dsergeant_magicc6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:404
void ad_dsergeant_magicc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc6);
	// void() ad_dsergeant_magicc6 =[ $magicc7, ad_dsergeant_magicc7 ] {ad_ai_face();};
	self.state (181.0f, G->ad_dsergeant_magicc7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:405
void ad_dsergeant_magicc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc7);
	// void() ad_dsergeant_magicc7 =[ $magicc8, ad_dsergeant_magicc8 ] {ad_ai_face();};
	self.state (182.0f, G->ad_dsergeant_magicc8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:406
void ad_dsergeant_magicc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc8);
	// void() ad_dsergeant_magicc8 =[ $magicc9, ad_dsergeant_magicc9 ] {ad_SergMissile();};
	self.state (183.0f, G->ad_dsergeant_magicc9);
	qc::ad_SergMissile (self);
}

// ad/ad_mon_dsergeant.qc:407
void ad_dsergeant_magicc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc9);
	// void() ad_dsergeant_magicc9 =[ $magicc11, ad_dsergeant_magicc10] {ad_ai_face();};
	self.state (185.0f, G->ad_dsergeant_magicc10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:408
void ad_dsergeant_magicc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc10);
	// void() ad_dsergeant_magicc10 =[ $magicc12, ad_dsergeant_magicc11] {ad_ai_face();};
	self.state (186.0f, G->ad_dsergeant_magicc11);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:409
void ad_dsergeant_magicc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_magicc11);
	// void() ad_dsergeant_magicc11 =[ $magicc13, ad_dsergeant_run1] {ad_ai_face();};
	self.state (187.0f, G->ad_dsergeant_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dsergeant.qc:413
void ad_dsergeant_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painA1);
	// void() ad_dsergeant_painA1 =[ $painA1,  ad_dsergeant_painA2 ] {};
	game::self ().state (189.0f, G->ad_dsergeant_painA2);
}

// ad/ad_mon_dsergeant.qc:414
void ad_dsergeant_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painA2);
	// void() ad_dsergeant_painA2 =[ $painA2,  ad_dsergeant_painA3 ] {};
	game::self ().state (190.0f, G->ad_dsergeant_painA3);
}

// ad/ad_mon_dsergeant.qc:415
void ad_dsergeant_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painA3);
	// void() ad_dsergeant_painA3 =[ $painA3,  ad_dsergeant_painA4 ] {};
	game::self ().state (191.0f, G->ad_dsergeant_painA4);
}

// ad/ad_mon_dsergeant.qc:416
void ad_dsergeant_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painA4);
	// void() ad_dsergeant_painA4 =[ $painA4,  ad_dsergeant_painA5 ] {};
	game::self ().state (192.0f, G->ad_dsergeant_painA5);
}

// ad/ad_mon_dsergeant.qc:417
void ad_dsergeant_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painA5);
	// void() ad_dsergeant_painA5 =[ $painA5,  ad_dsergeant_run1 ] {};
	game::self ().state (193.0f, G->ad_dsergeant_run1);
}

// ad/ad_mon_dsergeant.qc:420
void ad_dsergeant_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD1);
	// void() ad_dsergeant_painD1 =[ $painD1,  ad_dsergeant_painD2 ] {};
	game::self ().state (194.0f, G->ad_dsergeant_painD2);
}

// ad/ad_mon_dsergeant.qc:421
void ad_dsergeant_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD2);
	// void() ad_dsergeant_painD2 =[ $painD2,  ad_dsergeant_painD3 ] {};
	game::self ().state (195.0f, G->ad_dsergeant_painD3);
}

// ad/ad_mon_dsergeant.qc:422
void ad_dsergeant_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD3);
	// void() ad_dsergeant_painD3 =[ $painD3,  ad_dsergeant_painD4 ] {};
	game::self ().state (196.0f, G->ad_dsergeant_painD4);
}

// ad/ad_mon_dsergeant.qc:423
void ad_dsergeant_painD4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD4);
	// void() ad_dsergeant_painD4 =[ $painD4,  ad_dsergeant_painD5 ] {ad_monster_footstep(ad_FALSE);};
	self.state (197.0f, G->ad_dsergeant_painD5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:424
void ad_dsergeant_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD5);
	// void() ad_dsergeant_painD5 =[ $painD5,  ad_dsergeant_painD6 ] {};
	game::self ().state (198.0f, G->ad_dsergeant_painD6);
}

// ad/ad_mon_dsergeant.qc:425
void ad_dsergeant_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD6);
	// void() ad_dsergeant_painD6 =[ $painD6,  ad_dsergeant_painD7 ] {};
	game::self ().state (199.0f, G->ad_dsergeant_painD7);
}

// ad/ad_mon_dsergeant.qc:426
void ad_dsergeant_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD7);
	// void() ad_dsergeant_painD7 =[ $painD7,  ad_dsergeant_painD8 ] {};
	game::self ().state (200.0f, G->ad_dsergeant_painD8);
}

// ad/ad_mon_dsergeant.qc:427
void ad_dsergeant_painD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD8);
	// void() ad_dsergeant_painD8 =[ $painD8,  ad_dsergeant_painD9 ] {ad_monster_footstep(ad_FALSE);};
	self.state (201.0f, G->ad_dsergeant_painD9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:428
void ad_dsergeant_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD9);
	// void() ad_dsergeant_painD9 =[ $painD9,  ad_dsergeant_painD10 ] {};
	game::self ().state (202.0f, G->ad_dsergeant_painD10);
}

// ad/ad_mon_dsergeant.qc:429
void ad_dsergeant_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD10);
	// void() ad_dsergeant_painD10 =[ $painD10,  ad_dsergeant_painD11 ] {};
	game::self ().state (203.0f, G->ad_dsergeant_painD11);
}

// ad/ad_mon_dsergeant.qc:430
void ad_dsergeant_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_painD11);
	// void() ad_dsergeant_painD11 =[ $painD11,  ad_dsergeant_run1 ] {};
	game::self ().state (204.0f, G->ad_dsergeant_run1);
}

// ad/ad_mon_dsergeant.qc:433
void ad_dsergeant_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_pain);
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
			// if (random() < 0.85) ad_dsergeant_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_dsergeant_painA1 ();
				// else {
				return;
			}
			// ad_dsergeant_painD1 ();     // Cool stumble
			qc::ad_dsergeant_painD1 ();
			// self.ad_pain_finished = time + 2;   // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dsergeant_painD1 ();
			qc::ad_dsergeant_painD1 ();
		}
		// };
	}
}

// ad/ad_mon_dsergeant.qc:459
void ad_dsergeant_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die1);
	// void() ad_dsergeant_die1 =[ $death1, ad_dsergeant_die2 ] {ad_ai_forward(10);};
	self.state (223.0f, G->ad_dsergeant_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dsergeant.qc:460
void ad_dsergeant_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die2);
	// void() ad_dsergeant_die2 =[ $death2, ad_dsergeant_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (224.0f, G->ad_dsergeant_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dsergeant.qc:461
void ad_dsergeant_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die3);
	// void() ad_dsergeant_die3 =[ $death3, ad_dsergeant_die4 ] {ad_monster_check_gib();
	game::self ().state (225.0f, G->ad_dsergeant_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dsergeant.qc:463
void ad_dsergeant_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die4);
	// void() ad_dsergeant_die4 =[ $death4, ad_dsergeant_die5 ] {};
	game::self ().state (226.0f, G->ad_dsergeant_die5);
}

// ad/ad_mon_dsergeant.qc:464
void ad_dsergeant_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die5);
	// void() ad_dsergeant_die5 =[ $death5, ad_dsergeant_die6 ] {};
	game::self ().state (227.0f, G->ad_dsergeant_die6);
}

// ad/ad_mon_dsergeant.qc:465
void ad_dsergeant_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die6);
	// void() ad_dsergeant_die6 =[ $death6, ad_dsergeant_die7 ] {
	self.state (228.0f, G->ad_dsergeant_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_CHAIN, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_CHAIN), 1.0f, G->TRUE_);
}

// ad/ad_mon_dsergeant.qc:467
void ad_dsergeant_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die7);
	// void() ad_dsergeant_die7 =[ $death7, ad_dsergeant_die8 ] {};
	game::self ().state (229.0f, G->ad_dsergeant_die8);
}

// ad/ad_mon_dsergeant.qc:468
void ad_dsergeant_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die8);
	// void() ad_dsergeant_die8 =[ $death8, ad_dsergeant_die9 ] {ad_ai_forward(10);};
	self.state (230.0f, G->ad_dsergeant_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dsergeant.qc:469
void ad_dsergeant_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die9);
	// void() ad_dsergeant_die9 =[ $death9, ad_dsergeant_die10 ] {ad_ai_forward(11);};
	self.state (231.0f, G->ad_dsergeant_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dsergeant.qc:470
void ad_dsergeant_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die10);
	// void() ad_dsergeant_die10 =[ $death10, ad_dsergeant_die11 ] {};
	game::self ().state (232.0f, G->ad_dsergeant_die11);
}

// ad/ad_mon_dsergeant.qc:471
void ad_dsergeant_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die11);
	// void() ad_dsergeant_die11 =[ $death11, ad_dsergeant_die12 ] {ad_monster_death_postcheck();};
	self.state (233.0f, G->ad_dsergeant_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dsergeant.qc:472
void ad_dsergeant_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die12);
	// void() ad_dsergeant_die12 =[ $death12, ad_dsergeant_die12 ] {ad_monster_deadbody_check();};
	self.state (234.0f, G->ad_dsergeant_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dsergeant.qc:474
void ad_dsergeant_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb1);
	// void() ad_dsergeant_dieb1 =[ $deathb1, ad_dsergeant_dieb2 ] {};
	game::self ().state (235.0f, G->ad_dsergeant_dieb2);
}

// ad/ad_mon_dsergeant.qc:475
void ad_dsergeant_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb2);
	// void() ad_dsergeant_dieb2 =[ $deathb2, ad_dsergeant_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (236.0f, G->ad_dsergeant_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dsergeant.qc:476
void ad_dsergeant_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb3);
	// void() ad_dsergeant_dieb3 =[ $deathb3, ad_dsergeant_dieb4 ] {ad_monster_check_gib();
	game::self ().state (237.0f, G->ad_dsergeant_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dsergeant.qc:478
void ad_dsergeant_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb4);
	// void() ad_dsergeant_dieb4 =[ $deathb4, ad_dsergeant_dieb5 ] {};
	game::self ().state (238.0f, G->ad_dsergeant_dieb5);
}

// ad/ad_mon_dsergeant.qc:479
void ad_dsergeant_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb5);
	// void() ad_dsergeant_dieb5 =[ $deathb5, ad_dsergeant_dieb6 ] {};
	game::self ().state (239.0f, G->ad_dsergeant_dieb6);
}

// ad/ad_mon_dsergeant.qc:480
void ad_dsergeant_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb6);
	// void() ad_dsergeant_dieb6 =[ $deathb6, ad_dsergeant_dieb7 ] {};
	game::self ().state (240.0f, G->ad_dsergeant_dieb7);
}

// ad/ad_mon_dsergeant.qc:481
void ad_dsergeant_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb7);
	// void() ad_dsergeant_dieb7 =[ $deathb7, ad_dsergeant_dieb8 ] {};
	game::self ().state (241.0f, G->ad_dsergeant_dieb8);
}

// ad/ad_mon_dsergeant.qc:482
void ad_dsergeant_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb8);
	// void() ad_dsergeant_dieb8 =[ $deathb8, ad_dsergeant_dieb9 ] {};
	game::self ().state (242.0f, G->ad_dsergeant_dieb9);
}

// ad/ad_mon_dsergeant.qc:483
void ad_dsergeant_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb9);
	// void() ad_dsergeant_dieb9 =[ $deathb9, ad_dsergeant_dieb10 ] {
	self.state (243.0f, G->ad_dsergeant_dieb10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_CHAIN, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_CHAIN), 1.0f, G->TRUE_);
}

// ad/ad_mon_dsergeant.qc:485
void ad_dsergeant_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb10);
	// void() ad_dsergeant_dieb10 =[ $deathb10, ad_dsergeant_dieb11 ] {};
	game::self ().state (244.0f, G->ad_dsergeant_dieb11);
}

// ad/ad_mon_dsergeant.qc:486
void ad_dsergeant_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb11);
	// void() ad_dsergeant_dieb11 =[ $deathb11, ad_dsergeant_dieb12 ] {};
	game::self ().state (245.0f, G->ad_dsergeant_dieb12);
}

// ad/ad_mon_dsergeant.qc:487
void ad_dsergeant_dieb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb12);
	// void() ad_dsergeant_dieb12 =[ $deathb12, ad_dsergeant_dieb13 ] {};
	game::self ().state (246.0f, G->ad_dsergeant_dieb13);
}

// ad/ad_mon_dsergeant.qc:488
void ad_dsergeant_dieb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb13);
	// void() ad_dsergeant_dieb13 =[ $deathb13, ad_dsergeant_dieb14 ] {};
	game::self ().state (247.0f, G->ad_dsergeant_dieb14);
}

// ad/ad_mon_dsergeant.qc:489
void ad_dsergeant_dieb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb14);
	// void() ad_dsergeant_dieb14 =[ $deathb14, ad_dsergeant_dieb15 ] {};
	game::self ().state (248.0f, G->ad_dsergeant_dieb15);
}

// ad/ad_mon_dsergeant.qc:490
void ad_dsergeant_dieb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb15);
	// void() ad_dsergeant_dieb15 =[ $deathb15, ad_dsergeant_dieb16 ] {};
	game::self ().state (249.0f, G->ad_dsergeant_dieb16);
}

// ad/ad_mon_dsergeant.qc:491
void ad_dsergeant_dieb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb16);
	// void() ad_dsergeant_dieb16 =[ $deathb16, ad_dsergeant_dieb17 ] {};
	game::self ().state (250.0f, G->ad_dsergeant_dieb17);
}

// ad/ad_mon_dsergeant.qc:492
void ad_dsergeant_dieb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb17);
	// void() ad_dsergeant_dieb17 =[ $deathb17, ad_dsergeant_dieb18 ] {};
	game::self ().state (251.0f, G->ad_dsergeant_dieb18);
}

// ad/ad_mon_dsergeant.qc:493
void ad_dsergeant_dieb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb18);
	// void() ad_dsergeant_dieb18 =[ $deathb18, ad_dsergeant_dieb19 ] {};
	game::self ().state (252.0f, G->ad_dsergeant_dieb19);
}

// ad/ad_mon_dsergeant.qc:494
void ad_dsergeant_dieb19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb19);
	// void() ad_dsergeant_dieb19 =[ $deathb19, ad_dsergeant_dieb20 ] {ad_monster_death_postcheck();};
	self.state (253.0f, G->ad_dsergeant_dieb20);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dsergeant.qc:495
void ad_dsergeant_dieb20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_dieb20);
	// void() ad_dsergeant_dieb20 =[ $deathb20, ad_dsergeant_dieb20 ] {ad_monster_deadbody_check();};
	self.state (254.0f, G->ad_dsergeant_dieb20);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dsergeant.qc:498
void ad_dsergeant_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "hknight/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::hknight_death1_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dsergeant_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dsergeant_die1 (game::self ());
			// };
			return;
		}
		// else ad_dsergeant_dieb1 ();
		qc::ad_dsergeant_dieb1 ();
	}
	// };
}

// ad/ad_mon_dsergeant.qc:512
void ad_dsergeant_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_sword_sound);
	// self.ad_meleecontact = ad_TRUE;
	self.set (&qfields::ad_meleecontact, G->TRUE_);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dsergeant.qc:523
void ad_dsergeant_grunt_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_grunt_sound);
	float t0;
	// if (ad_soundtype == ad_DSERG_SOUND_SIDESWING)
	if (ad_soundtype == G->TRUE_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt2.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DSERG_SOUND_OVERSMASH)
	if (ad_soundtype == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_leap.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_leap_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// self.ad_weaponswitch = 0.6 + random()*0.4;
	t0 = qbi::random () * 0.400000006f;
	self.set (&qfields::ad_weaponswitch, 0.600000024f + t0);
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt3_wav, self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt4_wav, self->ad_weaponswitch, G->TRUE_);
	// };
}

// ad/ad_mon_dsergeant.qc:539
void ad_monster_dsergeant ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dsergeant);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dsergeant.mdl";   // Blue badass!
	self.set (&qfields::mdl, qstr::progs_mon_dsergeant_mdl);
	// self.ad_headmdl = "progs/h_dknight.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_dknight_mdl);
	// self.ad_gib1mdl = "progs/w_blueflail.mdl";   // Unique weapon
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_blueflail_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_SERG);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SERG));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib2skin = self.ad_gib3skin = 3;    // Sergeant skin
	self.set (&qfields::ad_gib3skin, 3.0f);
	self.set (&qfields::ad_gib2skin, 3.0f);
	// self.ad_gib1sound = ad_GIB_IMPACT_CHAIN;
	self.set (&qfields::ad_gib1sound, G->IID_V_SPHERE_);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("dknight/dserg_hbreath.wav"); // Special long sigh (idle animation)
	bi::precache_sound (qstr::dknight_dserg_hbreath_wav);
	// precache_sound ("dknight/dserg_magic.wav");  // New Spike ball launch sound
	bi::precache_sound (qstr::dknight_dserg_magic_wav);
	// precache_sound ("hknight/death1.wav");
	bi::precache_sound (qstr::hknight_death1_wav);
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_sight_sound = "dknight/dserg_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::dknight_dserg_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY2;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY2));
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (self->ad_meleehitsound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// precache_sound ("dknight/dfury_grunt2.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt2_wav);
	// precache_sound ("dknight/dfury_grunt3.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt3_wav);
	// precache_sound ("dknight/dfury_grunt4.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt4_wav);
	// precache_sound ("dknight/dfury_leap.wav");
	bi::precache_sound (qstr::dknight_dfury_leap_wav);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		bi::precache_model (Str (G->ad_MODEL_PROJ_SHALGRN));
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;  // Shalrath level
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -60;
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 80;    // Take a lot to go into pain
	self.set (&qfields::ad_pain_flinch, 80.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Shambler like pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // Double damage to other monsters
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy Player feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '0 0 10';
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was crushed by a Blue Flail Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_crushed_by_a_blue_flail);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DSergeantCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DSergeantCheckAttack);
	// self.ad_th_stand = ad_dsergeant_stand1;
	self.set (&qfields::ad_th_stand, G->ad_dsergeant_stand1);
	// self.ad_th_walk = ad_dsergeant_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dsergeant_walk1);
	// self.ad_th_run = ad_dsergeant_run1;
	self.set (&qfields::ad_th_run, G->ad_dsergeant_run1);
	// self.ad_th_melee = ad_dsergeant_melee;
	self.set (&qfields::ad_th_melee, G->ad_dsergeant_melee);
	// self.ad_th_missile = ad_dsergeant_magicc1;
	self.set (&qfields::ad_th_missile, G->ad_dsergeant_magicc1);
	// self.ad_th_pain = ad_dsergeant_pain;
	self.set (&qfields::ad_th_pain, G->ad_dsergeant_pain);
	// self.ad_th_die = ad_dsergeant_die;
	self.set (&qfields::ad_th_die, G->ad_dsergeant_die);
	// self.ad_th_charge = ad_dsergeant_charging;
	self.set (&qfields::ad_th_charge, G->ad_dsergeant_charging);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// self.ad_classtype = ad_CT_MONDSERG;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDSERG);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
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
void ad_dsergeant_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standA12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB13 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB14 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB15 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB16 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB17 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB18 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB19 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB20 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB21 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB22 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB23 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standB24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standB24 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC13 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC14 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC15 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC16 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC17 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC18 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC19 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC20 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC21 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC22 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC23 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standC24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standC24 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD13 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD14 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD15 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD16 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD17 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD18 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD19 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD20 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD21 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD22 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD23 ();
	QCPP_DONEG ();
}
void ad_dsergeant_standD24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_standD24 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_stand12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk13 ();
	QCPP_DONEG ();
}
void ad_dsergeant_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_walk14 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_run6 ();
	QCPP_DONEG ();
}
void ad_CheckForSergeantCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckForSergeantCharge (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_b1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_b2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b2 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_b3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b3 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_b4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_char_b5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_b6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_b6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a2 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_char_a4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a7 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_char_a10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a10 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_char_a12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_char_a12 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_charging ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_charging ();
	QCPP_DONEG ();
}
void ad_dsergeant_slice1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice2 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice3 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_slice8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice10 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_slice11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_slice11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash7 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash10 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash12 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash13 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk2 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk3 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_watk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk10 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk12 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk13 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk14 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk15 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk16 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk17 ();
	QCPP_DONEG ();
}
void ad_dsergeant_watk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk18 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk19 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk20 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk21 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_watk22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_watk22 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_melee (game::self ());
	QCPP_DONEG ();
}
void ad_SergMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_SergMissile (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc2 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc3 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc5 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc7 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc10 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_magicc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_magicc11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painA1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painA2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painA3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painA4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painA5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD4 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_painD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_painD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD9 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_painD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_painD11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dsergeant_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb1 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb2 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb3 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb4 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb5 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb6 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb7 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb8 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb10 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb11 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb12 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb13 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb14 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb15 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb16 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb17 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb18 ();
	QCPP_DONEG ();
}
void ad_dsergeant_dieb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb19 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_dieb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_dieb20 (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die ();
	QCPP_DONEG ();
}
void ad_dsergeant_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_grunt_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_grunt_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_dsergeant ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dsergeant ();
	QCPP_DONEG ();
}
} // namespace qct
