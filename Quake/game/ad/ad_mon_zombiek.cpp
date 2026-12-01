// ad_mon_zombiek.cpp -- the game code of QuakeC's ad/ad_mon_zombiek.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_zombiek.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lefty = 471;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int health = 48;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_zombiek_standB1 = 17805;
constexpr int ad_zombiek_standB2 = 17806;
constexpr int ad_zombiek_standB3 = 17807;
constexpr int ad_zombiek_standB4 = 17808;
constexpr int ad_zombiek_standB5 = 17809;
constexpr int ad_zombiek_standB6 = 17810;
constexpr int ad_zombiek_standB7 = 17811;
constexpr int ad_zombiek_standB8 = 17812;
constexpr int ad_zombiek_standB9 = 17813;
constexpr int ad_zombiek_standB10 = 17814;
constexpr int ad_zombiek_standB11 = 17815;
constexpr int ad_zombiek_standB12 = 17816;
constexpr int ad_zombiek_standB13 = 17817;
constexpr int ad_zombiek_standB14 = 17818;
constexpr int ad_zombiek_standB15 = 17819;
constexpr int ad_zombiek_standB16 = 17820;
constexpr int ad_zombiek_standB17 = 17821;
constexpr int ad_zombiek_standB18 = 17822;
constexpr int ad_zombiek_standB19 = 17823;
constexpr int ad_zombiek_standB20 = 17824;
constexpr int ad_zombiek_standC1 = 17825;
constexpr int ad_zombiek_standC2 = 17826;
constexpr int ad_zombiek_standC3 = 17827;
constexpr int ad_zombiek_standC4 = 17828;
constexpr int ad_zombiek_standC5 = 17829;
constexpr int ad_zombiek_standC6 = 17830;
constexpr int ad_zombiek_standC7 = 17831;
constexpr int ad_zombiek_standC8 = 17832;
constexpr int ad_zombiek_standC9 = 17833;
constexpr int ad_zombiek_standC10 = 17834;
constexpr int ad_zombiek_standC11 = 17835;
constexpr int ad_zombiek_standC12 = 17836;
constexpr int ad_zombiek_standC13 = 17837;
constexpr int ad_zombiek_standC14 = 17838;
constexpr int ad_zombiek_standC15 = 17839;
constexpr int ad_zombiek_standD1 = 17840;
constexpr int ad_zombiek_standD2 = 17841;
constexpr int ad_zombiek_standD3 = 17842;
constexpr int ad_zombiek_standD4 = 17843;
constexpr int ad_zombiek_standD5 = 17844;
constexpr int ad_zombiek_standD6 = 17845;
constexpr int ad_zombiek_standD7 = 17846;
constexpr int ad_zombiek_standD8 = 17847;
constexpr int ad_zombiek_standD9 = 17848;
constexpr int ad_zombiek_standD10 = 17849;
constexpr int ad_zombiek_standD11 = 17850;
constexpr int ad_zombiek_standD12 = 17851;
constexpr int ad_zombiek_standD13 = 17852;
constexpr int ad_zombiek_standD14 = 17853;
constexpr int ad_zombiek_standD15 = 17854;
constexpr int ad_zombiek_standE1 = 17855;
constexpr int ad_zombiek_standE2 = 17856;
constexpr int ad_zombiek_standE3 = 17857;
constexpr int ad_zombiek_standE4 = 17858;
constexpr int ad_zombiek_standE5 = 17859;
constexpr int ad_zombiek_standE6 = 17860;
constexpr int ad_zombiek_standE7 = 17861;
constexpr int ad_zombiek_standE8 = 17862;
constexpr int ad_zombiek_standE9 = 17863;
constexpr int ad_zombiek_standE10 = 17864;
constexpr int ad_zombiek_standE11 = 17865;
constexpr int ad_zombiek_standE12 = 17866;
constexpr int ad_zombiek_standE13 = 17867;
constexpr int ad_zombiek_standE14 = 17868;
constexpr int ad_zombiek_standE15 = 17869;
constexpr int ad_zombiek_standE16 = 17870;
constexpr int ad_zombiek_standE17 = 17871;
constexpr int ad_zombiek_standE18 = 17872;
constexpr int ad_zombiek_standE19 = 17873;
constexpr int ad_zombiek_standE20 = 17874;
constexpr int ad_zombiek_standE21 = 17875;
constexpr int ad_zombiek_standE22 = 17876;
constexpr int ad_zombiek_standE23 = 17877;
constexpr int ad_zombiek_standE24 = 17878;
constexpr int ad_zombiek_standE25 = 17879;
constexpr int ad_zombiek_standE26 = 17880;
constexpr int ad_zombiek_standE27 = 17881;
constexpr int ad_zombiek_standE28 = 17882;
constexpr int ad_zombiek_standE29 = 17883;
constexpr int ad_zombiek_standE30 = 17884;
constexpr int ad_zombiek_stand1 = 17885;
constexpr int ad_zombiek_stand2 = 17886;
constexpr int ad_zombiek_stand3 = 17887;
constexpr int ad_zombiek_stand4 = 17888;
constexpr int ad_zombiek_stand5 = 17889;
constexpr int ad_zombiek_stand6 = 17890;
constexpr int ad_zombiek_stand7 = 17891;
constexpr int ad_zombiek_stand8 = 17892;
constexpr int ad_zombiek_stand9 = 17893;
constexpr int ad_zombiek_stand10 = 17894;
constexpr int ad_zombiek_stand11 = 17895;
constexpr int ad_zombiek_stand12 = 17896;
constexpr int ad_zombiek_stand13 = 17897;
constexpr int ad_zombiek_stand14 = 17898;
constexpr int ad_zombiek_stand15 = 17899;
constexpr int ad_zombiek_walk1 = 17900;
constexpr int ad_zombiek_walk2 = 17901;
constexpr int ad_zombiek_walk3 = 17902;
constexpr int ad_zombiek_walk4 = 17903;
constexpr int ad_zombiek_walk5 = 17904;
constexpr int ad_zombiek_walk6 = 17905;
constexpr int ad_zombiek_walk7 = 17906;
constexpr int ad_zombiek_walk8 = 17907;
constexpr int ad_zombiek_walk9 = 17908;
constexpr int ad_zombiek_walk10 = 17909;
constexpr int ad_zombiek_walk11 = 17910;
constexpr int ad_zombiek_walk12 = 17911;
constexpr int ad_zombiek_walk13 = 17912;
constexpr int ad_zombiek_walk14 = 17913;
constexpr int ad_zombiek_run1 = 17914;
constexpr int ad_zombiek_run2 = 17915;
constexpr int ad_zombiek_run3 = 17916;
constexpr int ad_zombiek_run4 = 17917;
constexpr int ad_zombiek_run5 = 17918;
constexpr int ad_zombiek_run6 = 17919;
constexpr int ad_zombiek_run7 = 17920;
constexpr int ad_zombiek_run8 = 17921;
constexpr int ad_zombiek_run9 = 17922;
constexpr int ad_zombiek_run10 = 17923;
constexpr int ad_zombiek_run11 = 17924;
constexpr int ad_zombiek_attb1 = 17925;
constexpr int ad_zombiek_attb6 = 17926;
constexpr int ad_zombiek_attb8 = 17927;
constexpr int ad_zombiek_attb9 = 17928;
constexpr int ad_zombiek_attb10 = 17929;
constexpr int ad_zombiek_attb11 = 17930;
constexpr int ad_zombiek_attb12 = 17931;
constexpr int ad_zombiek_attb13 = 17932;
constexpr int ad_zombiek_attb14 = 17933;
constexpr int ad_zombiek_attb15 = 17934;
constexpr int ad_zombiek_attb16 = 17935;
constexpr int ad_zombiek_attb17 = 17936;
constexpr int ad_zombiek_attc1 = 17937;
constexpr int ad_zombiek_attc4 = 17938;
constexpr int ad_zombiek_attc5 = 17939;
constexpr int ad_zombiek_attc6 = 17940;
constexpr int ad_zombiek_attc7 = 17941;
constexpr int ad_zombiek_attc8 = 17942;
constexpr int ad_zombiek_attc9 = 17943;
constexpr int ad_zombiek_attc10 = 17944;
constexpr int ad_zombiek_attc11 = 17945;
constexpr int ad_zombiek_attc12 = 17946;
constexpr int ad_zombiek_attc13 = 17947;
constexpr int ad_zombiek_attc14 = 17948;
constexpr int ad_zombiek_melee = 17949;
constexpr int ad_zombiek_JumpTouch = 17950;
constexpr int ad_zombiek_jump1 = 17951;
constexpr int ad_zombiek_jump2 = 17952;
constexpr int ad_zombiek_jump3 = 17953;
constexpr int ad_zombiek_jump4 = 17954;
constexpr int ad_zombiek_jump5 = 17955;
constexpr int ad_zombiek_jump6 = 17956;
constexpr int ad_zombiek_jump7 = 17957;
constexpr int ad_zombiek_jump8 = 17958;
constexpr int ad_zombiek_jump9 = 17959;
constexpr int ad_zombiek_jump10 = 17960;
constexpr int ad_zombiek_jump11 = 17961;
constexpr int ad_zombiek_jump12 = 17962;
constexpr int ad_zombiek_jump13 = 17963;
constexpr int ad_zombiek_jump14 = 17964;
constexpr int ad_zombiek_jump15 = 17965;
constexpr int ad_zombiek_jump16 = 17966;
constexpr int ad_zombiek_jump18 = 17967;
constexpr int ad_zombiek_paina1 = 17968;
constexpr int ad_zombiek_paina2 = 17969;
constexpr int ad_zombiek_paina3 = 17970;
constexpr int ad_zombiek_paina4 = 17971;
constexpr int ad_zombiek_paina5 = 17972;
constexpr int ad_zombiek_paina6 = 17973;
constexpr int ad_zombiek_paina7 = 17974;
constexpr int ad_zombiek_paina8 = 17975;
constexpr int ad_zombiek_paina9 = 17976;
constexpr int ad_zombiek_paina10 = 17977;
constexpr int ad_zombiek_paina11 = 17978;
constexpr int ad_zombiek_paina12 = 17979;
constexpr int ad_zombiek_painb1 = 17980;
constexpr int ad_zombiek_painb2 = 17981;
constexpr int ad_zombiek_painb3 = 17982;
constexpr int ad_zombiek_painb4 = 17983;
constexpr int ad_zombiek_painb5 = 17984;
constexpr int ad_zombiek_painb6 = 17985;
constexpr int ad_zombiek_painb7 = 17986;
constexpr int ad_zombiek_painb8 = 17987;
constexpr int ad_zombiek_painb9 = 17988;
constexpr int ad_zombiek_painb10 = 17989;
constexpr int ad_zombiek_painb11 = 17990;
constexpr int ad_zombiek_painb12 = 17991;
constexpr int ad_zombiek_painb13 = 17992;
constexpr int ad_zombiek_painb14 = 17993;
constexpr int ad_zombiek_painb15 = 17994;
constexpr int ad_zombiek_painb16 = 17995;
constexpr int ad_zombiek_painb17 = 17996;
constexpr int ad_zombiek_painb18 = 17997;
constexpr int ad_zombiek_painb19 = 17998;
constexpr int ad_zombiek_painb20 = 17999;
constexpr int ad_zombiek_painb21 = 18000;
constexpr int ad_zombiek_painb22 = 18001;
constexpr int ad_zombiek_painb23 = 18002;
constexpr int ad_zombiek_painb24 = 18003;
constexpr int ad_zombiek_painb25 = 18004;
constexpr int ad_zombiek_painc1 = 18005;
constexpr int ad_zombiek_painc2 = 18006;
constexpr int ad_zombiek_painc3 = 18007;
constexpr int ad_zombiek_painc4 = 18008;
constexpr int ad_zombiek_painc5 = 18009;
constexpr int ad_zombiek_painc6 = 18010;
constexpr int ad_zombiek_painc7 = 18011;
constexpr int ad_zombiek_painc8 = 18012;
constexpr int ad_zombiek_painc9 = 18013;
constexpr int ad_zombiek_painc10 = 18014;
constexpr int ad_zombiek_painc11 = 18015;
constexpr int ad_zombiek_painc12 = 18016;
constexpr int ad_zombiek_painc13 = 18017;
constexpr int ad_zombiek_painc14 = 18018;
constexpr int ad_zombiek_painc15 = 18019;
constexpr int ad_zombiek_painc16 = 18020;
constexpr int ad_zombiek_painc17 = 18021;
constexpr int ad_zombiek_painc18 = 18022;
constexpr int ad_zombiek_painc19 = 18023;
constexpr int ad_zombiek_painc20 = 18024;
constexpr int ad_zombiek_painc21 = 18025;
constexpr int ad_zombiek_paind1 = 18026;
constexpr int ad_zombiek_paind2 = 18027;
constexpr int ad_zombiek_paind3 = 18028;
constexpr int ad_zombiek_paind4 = 18029;
constexpr int ad_zombiek_paind5 = 18030;
constexpr int ad_zombiek_paind6 = 18031;
constexpr int ad_zombiek_paind7 = 18032;
constexpr int ad_zombiek_paind8 = 18033;
constexpr int ad_zombiek_paind9 = 18034;
constexpr int ad_zombiek_paind10 = 18035;
constexpr int ad_zombiek_paind11 = 18036;
constexpr int ad_zombiek_paind12 = 18037;
constexpr int ad_zombiek_paind13 = 18038;
constexpr int ad_zombiek_paind14 = 18039;
constexpr int ad_zombiek_paind15 = 18040;
constexpr int ad_zombiek_paind16 = 18041;
constexpr int ad_zombiek_paind17 = 18042;
constexpr int ad_zombiek_paind18 = 18043;
constexpr int ad_zombiek_paind19 = 18044;
constexpr int ad_zombiek_paind20 = 18045;
constexpr int ad_zombiek_paind21 = 18046;
constexpr int ad_zombiek_paind22 = 18047;
constexpr int ad_zombiek_paind23 = 18048;
constexpr int ad_zombiek_painw10 = 18049;
constexpr int ad_zombiek_painw11 = 18050;
constexpr int ad_zombiek_painw12 = 18051;
constexpr int ad_zombiek_painw13 = 18052;
constexpr int ad_zombiek_painw14 = 18053;
constexpr int ad_zombiek_painw15 = 18054;
constexpr int ad_zombiek_painw16 = 18055;
constexpr int ad_zombiek_painw17 = 18056;
constexpr int ad_zombiek_painw18 = 18057;
constexpr int ad_zombiek_painw19 = 18058;
constexpr int ad_zombiek_painw20 = 18059;
constexpr int ad_zombiek_painw21 = 18060;
constexpr int ad_zombiek_paine1 = 18061;
constexpr int ad_zombiek_paine2 = 18062;
constexpr int ad_zombiek_paine3 = 18063;
constexpr int ad_zombiek_paine4 = 18064;
constexpr int ad_zombiek_paine5 = 18065;
constexpr int ad_zombiek_paine6 = 18066;
constexpr int ad_zombiek_paine7 = 18067;
constexpr int ad_zombiek_paine8 = 18068;
constexpr int ad_zombiek_paine9 = 18069;
constexpr int ad_zombiek_paine10 = 18070;
constexpr int ad_zombiek_paine11 = 18071;
constexpr int ad_zombiek_paine12 = 18072;
constexpr int ad_zombiek_paine13 = 18073;
constexpr int ad_zombiek_paine14 = 18074;
constexpr int ad_zombiek_paine15 = 18075;
constexpr int ad_zombiek_paine16 = 18076;
constexpr int ad_zombiek_paine17 = 18077;
constexpr int ad_zombiek_paine18 = 18078;
constexpr int ad_zombiek_paine19 = 18079;
constexpr int ad_zombiek_paine20 = 18080;
constexpr int ad_zombiek_paine21 = 18081;
constexpr int ad_zombiek_paine22 = 18082;
constexpr int ad_zombiek_paine23 = 18083;
constexpr int ad_zombiek_paine24 = 18084;
constexpr int ad_zombiek_paine25 = 18085;
constexpr int ad_zombiek_paine26 = 18086;
constexpr int ad_zombiek_paine27 = 18087;
constexpr int ad_zombiek_paine28 = 18088;
constexpr int ad_zombiek_paine29 = 18089;
constexpr int ad_zombiek_paine30 = 18090;
constexpr int ad_zombiek_paine31 = 18091;
constexpr int ad_zombiek_pain = 18092;
constexpr int ad_zombiek_wakeup = 18093;
constexpr int ad_zombiek_onground = 18094;
constexpr int ad_zombiek_knockdown = 18095;
constexpr int ad_zombiek_sound = 18096;
constexpr int ad_zombiek_die = 18097;
constexpr int ad_monster_zombiek = 18098;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_h_zombiek_mdl {58021}; // "progs/h_zombiek.mdl"
constexpr game::StrImm progs_mon_zombiek_mdl {69696}; // "progs/mon_zombiek.mdl"
constexpr game::StrImm progs_w_zombiesword_mdl {69697}; // "progs/w_zombiesword.mdl"
constexpr game::StrImm was_cornered_by_a_zombie_knight {69699}; // " was cornered by a Zombie Knight\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_zk_sight_wav {69698}; // "zombie/zk_sight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_zombiek.qc:78
void ad_zombiek_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB1);
	// void() ad_zombiek_standB1 =[ $idleb1,  ad_zombiek_standB2 ] {ad_ai_stand();};
	game::self ().state (203.0f, G->ad_zombiek_standB2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:79
void ad_zombiek_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB2);
	// void() ad_zombiek_standB2 =[ $idleb2,  ad_zombiek_standB3 ] {ad_ai_stand();};
	game::self ().state (204.0f, G->ad_zombiek_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:80
void ad_zombiek_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB3);
	// void() ad_zombiek_standB3 =[ $idleb3,  ad_zombiek_standB4 ] {ad_ai_stand();};
	game::self ().state (205.0f, G->ad_zombiek_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:81
void ad_zombiek_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB4);
	// void() ad_zombiek_standB4 =[ $idleb4,  ad_zombiek_standB5 ] {ad_ai_stand();};
	game::self ().state (206.0f, G->ad_zombiek_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:82
void ad_zombiek_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB5);
	// void() ad_zombiek_standB5 =[ $idleb5,  ad_zombiek_standB6 ] {ad_ai_stand();};
	game::self ().state (207.0f, G->ad_zombiek_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:83
void ad_zombiek_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB6);
	// void() ad_zombiek_standB6 =[ $idleb6,  ad_zombiek_standB7 ] {ad_ai_stand();};
	game::self ().state (208.0f, G->ad_zombiek_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:84
void ad_zombiek_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB7);
	// void() ad_zombiek_standB7 =[ $idleb7,  ad_zombiek_standB8 ] {ad_ai_stand();};
	game::self ().state (209.0f, G->ad_zombiek_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:85
void ad_zombiek_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB8);
	// void() ad_zombiek_standB8 =[ $idleb8,  ad_zombiek_standB9 ] {ad_ai_stand();};
	game::self ().state (210.0f, G->ad_zombiek_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:86
void ad_zombiek_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB9);
	// void() ad_zombiek_standB9 =[ $idleb9,  ad_zombiek_standB10 ] {ad_ai_stand();};
	game::self ().state (211.0f, G->ad_zombiek_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:87
void ad_zombiek_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB10);
	// void() ad_zombiek_standB10 =[ $idleb10,  ad_zombiek_standB11 ] {ad_ai_stand();};
	game::self ().state (212.0f, G->ad_zombiek_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:88
void ad_zombiek_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB11);
	// void() ad_zombiek_standB11 =[ $idleb11,  ad_zombiek_standB12 ] {ad_ai_stand();};
	game::self ().state (213.0f, G->ad_zombiek_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:89
void ad_zombiek_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB12);
	// void() ad_zombiek_standB12 =[ $idleb12,  ad_zombiek_standB13 ] {ad_ai_stand();};
	game::self ().state (214.0f, G->ad_zombiek_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:90
void ad_zombiek_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB13);
	// void() ad_zombiek_standB13 =[ $idleb13,  ad_zombiek_standB14 ] {ad_ai_stand();};
	game::self ().state (215.0f, G->ad_zombiek_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:91
void ad_zombiek_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB14);
	// void() ad_zombiek_standB14 =[ $idleb14,  ad_zombiek_standB15 ] {ad_ai_stand();};
	game::self ().state (216.0f, G->ad_zombiek_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:92
void ad_zombiek_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB15);
	// void() ad_zombiek_standB15 =[ $idleb15,  ad_zombiek_standB16 ] {ad_ai_stand();};
	game::self ().state (217.0f, G->ad_zombiek_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:93
void ad_zombiek_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB16);
	// void() ad_zombiek_standB16 =[ $idleb16,  ad_zombiek_standB17 ] {ad_ai_stand();};
	game::self ().state (218.0f, G->ad_zombiek_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:94
void ad_zombiek_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB17);
	// void() ad_zombiek_standB17 =[ $idleb17,  ad_zombiek_standB18 ] {ad_ai_stand();};
	game::self ().state (219.0f, G->ad_zombiek_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:95
void ad_zombiek_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB18);
	// void() ad_zombiek_standB18 =[ $idleb18,  ad_zombiek_standB19 ] {ad_ai_stand();};
	game::self ().state (220.0f, G->ad_zombiek_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:96
void ad_zombiek_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB19);
	// void() ad_zombiek_standB19 =[ $idleb19,  ad_zombiek_standB20 ] {ad_ai_stand();};
	game::self ().state (221.0f, G->ad_zombiek_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:97
void ad_zombiek_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standB20);
	// void() ad_zombiek_standB20 =[ $idleb20,  ad_zombiek_stand1 ] {ad_ai_stand();};
	game::self ().state (222.0f, G->ad_zombiek_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:100
void ad_zombiek_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC1);
	// void() ad_zombiek_standC1 =[ $idlec1,  ad_zombiek_standC2 ] {ad_ai_stand();};
	game::self ().state (223.0f, G->ad_zombiek_standC2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:101
void ad_zombiek_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC2);
	// void() ad_zombiek_standC2 =[ $idlec2,  ad_zombiek_standC3 ] {ad_ai_stand();};
	game::self ().state (224.0f, G->ad_zombiek_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:102
void ad_zombiek_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC3);
	// void() ad_zombiek_standC3 =[ $idlec3,  ad_zombiek_standC4 ] {ad_ai_stand();};
	game::self ().state (225.0f, G->ad_zombiek_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:103
void ad_zombiek_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC4);
	// void() ad_zombiek_standC4 =[ $idlec4,  ad_zombiek_standC5 ] {ad_ai_stand();};
	game::self ().state (226.0f, G->ad_zombiek_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:104
void ad_zombiek_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC5);
	// void() ad_zombiek_standC5 =[ $idlec5,  ad_zombiek_standC6 ] {ad_ai_stand();};
	game::self ().state (227.0f, G->ad_zombiek_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:105
void ad_zombiek_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC6);
	// void() ad_zombiek_standC6 =[ $idlec6,  ad_zombiek_standC7 ] {ad_ai_stand();};
	game::self ().state (228.0f, G->ad_zombiek_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:106
void ad_zombiek_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC7);
	// void() ad_zombiek_standC7 =[ $idlec7,  ad_zombiek_standC8 ] {ad_ai_stand();};
	game::self ().state (229.0f, G->ad_zombiek_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:107
void ad_zombiek_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC8);
	// void() ad_zombiek_standC8 =[ $idlec8,  ad_zombiek_standC9 ] {ad_ai_stand();};
	game::self ().state (230.0f, G->ad_zombiek_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:108
void ad_zombiek_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC9);
	// void() ad_zombiek_standC9 =[ $idlec9,  ad_zombiek_standC10 ] {ad_ai_stand();};
	game::self ().state (231.0f, G->ad_zombiek_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:109
void ad_zombiek_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC10);
	// void() ad_zombiek_standC10 =[ $idlec10,  ad_zombiek_standC11 ] {ad_ai_stand();};
	game::self ().state (232.0f, G->ad_zombiek_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:110
void ad_zombiek_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC11);
	// void() ad_zombiek_standC11 =[ $idlec11,  ad_zombiek_standC12 ] {ad_ai_stand();};
	game::self ().state (233.0f, G->ad_zombiek_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:111
void ad_zombiek_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC12);
	// void() ad_zombiek_standC12 =[ $idlec12,  ad_zombiek_standC13 ] {ad_ai_stand();};
	game::self ().state (234.0f, G->ad_zombiek_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:112
void ad_zombiek_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC13);
	// void() ad_zombiek_standC13 =[ $idlec13,  ad_zombiek_standC14 ] {ad_ai_stand();};
	game::self ().state (235.0f, G->ad_zombiek_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:113
void ad_zombiek_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC14);
	// void() ad_zombiek_standC14 =[ $idlec14,  ad_zombiek_standC15 ] {ad_ai_stand();};
	game::self ().state (236.0f, G->ad_zombiek_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:114
void ad_zombiek_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standC15);
	// void() ad_zombiek_standC15 =[ $idlec15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	game::self ().state (237.0f, G->ad_zombiek_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:117
void ad_zombiek_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD1);
	// void() ad_zombiek_standD1 =[ $idled1,  ad_zombiek_standD2 ] {ad_ai_stand();};
	game::self ().state (238.0f, G->ad_zombiek_standD2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:118
void ad_zombiek_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD2);
	// void() ad_zombiek_standD2 =[ $idled2,  ad_zombiek_standD3 ] {ad_ai_stand();};
	game::self ().state (239.0f, G->ad_zombiek_standD3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:119
void ad_zombiek_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD3);
	// void() ad_zombiek_standD3 =[ $idled3,  ad_zombiek_standD4 ] {ad_ai_stand();};
	game::self ().state (240.0f, G->ad_zombiek_standD4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:120
void ad_zombiek_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD4);
	// void() ad_zombiek_standD4 =[ $idled4,  ad_zombiek_standD5 ] {ad_ai_stand();};
	game::self ().state (241.0f, G->ad_zombiek_standD5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:121
void ad_zombiek_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD5);
	// void() ad_zombiek_standD5 =[ $idled5,  ad_zombiek_standD6 ] {ad_ai_stand();};
	game::self ().state (242.0f, G->ad_zombiek_standD6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:122
void ad_zombiek_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD6);
	// void() ad_zombiek_standD6 =[ $idled6,  ad_zombiek_standD7 ] {ad_ai_stand();};
	game::self ().state (243.0f, G->ad_zombiek_standD7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:123
void ad_zombiek_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD7);
	// void() ad_zombiek_standD7 =[ $idled7,  ad_zombiek_standD8 ] {ad_ai_stand();};
	game::self ().state (244.0f, G->ad_zombiek_standD8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:124
void ad_zombiek_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD8);
	// void() ad_zombiek_standD8 =[ $idled8,  ad_zombiek_standD9 ] {ad_ai_stand();};
	game::self ().state (245.0f, G->ad_zombiek_standD9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:125
void ad_zombiek_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD9);
	// void() ad_zombiek_standD9 =[ $idled9,  ad_zombiek_standD10 ] {ad_ai_stand();};
	game::self ().state (246.0f, G->ad_zombiek_standD10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:126
void ad_zombiek_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD10);
	// void() ad_zombiek_standD10 =[ $idled10,  ad_zombiek_standD11 ] {ad_ai_stand();};
	game::self ().state (247.0f, G->ad_zombiek_standD11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:127
void ad_zombiek_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD11);
	// void() ad_zombiek_standD11 =[ $idled11,  ad_zombiek_standD12 ] {ad_ai_stand();};
	game::self ().state (248.0f, G->ad_zombiek_standD12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:128
void ad_zombiek_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD12);
	// void() ad_zombiek_standD12 =[ $idled12,  ad_zombiek_standD13 ] {ad_ai_stand();};
	game::self ().state (249.0f, G->ad_zombiek_standD13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:129
void ad_zombiek_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD13);
	// void() ad_zombiek_standD13 =[ $idled13,  ad_zombiek_standD14 ] {ad_ai_stand();};
	game::self ().state (250.0f, G->ad_zombiek_standD14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:130
void ad_zombiek_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD14);
	// void() ad_zombiek_standD14 =[ $idled14,  ad_zombiek_standD15 ] {ad_ai_stand();};
	game::self ().state (251.0f, G->ad_zombiek_standD15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:131
void ad_zombiek_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standD15);
	// void() ad_zombiek_standD15 =[ $idled15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	game::self ().state (252.0f, G->ad_zombiek_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:134
void ad_zombiek_standE1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE1);
	// void() ad_zombiek_standE1 =[ $idlec1,  ad_zombiek_standE2 ] {ad_ai_stand();};
	game::self ().state (223.0f, G->ad_zombiek_standE2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:135
void ad_zombiek_standE2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE2);
	// void() ad_zombiek_standE2 =[ $idlec2,  ad_zombiek_standE3 ] {ad_ai_stand();};
	game::self ().state (224.0f, G->ad_zombiek_standE3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:136
void ad_zombiek_standE3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE3);
	// void() ad_zombiek_standE3 =[ $idlec3,  ad_zombiek_standE4 ] {ad_ai_stand();};
	game::self ().state (225.0f, G->ad_zombiek_standE4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:137
void ad_zombiek_standE4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE4);
	// void() ad_zombiek_standE4 =[ $idlec4,  ad_zombiek_standE5 ] {ad_ai_stand();};
	game::self ().state (226.0f, G->ad_zombiek_standE5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:138
void ad_zombiek_standE5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE5);
	// void() ad_zombiek_standE5 =[ $idlec5,  ad_zombiek_standE6 ] {ad_ai_stand();};
	game::self ().state (227.0f, G->ad_zombiek_standE6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:139
void ad_zombiek_standE6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE6);
	// void() ad_zombiek_standE6 =[ $idlec6,  ad_zombiek_standE7 ] {ad_ai_stand();};
	game::self ().state (228.0f, G->ad_zombiek_standE7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:140
void ad_zombiek_standE7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE7);
	// void() ad_zombiek_standE7 =[ $idlec7,  ad_zombiek_standE8 ] {ad_ai_stand();};
	game::self ().state (229.0f, G->ad_zombiek_standE8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:141
void ad_zombiek_standE8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE8);
	// void() ad_zombiek_standE8 =[ $idlec8,  ad_zombiek_standE9 ] {ad_ai_stand();};
	game::self ().state (230.0f, G->ad_zombiek_standE9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:142
void ad_zombiek_standE9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE9);
	// void() ad_zombiek_standE9 =[ $idlec9,  ad_zombiek_standE10 ] {ad_ai_stand();};
	game::self ().state (231.0f, G->ad_zombiek_standE10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:143
void ad_zombiek_standE10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE10);
	// void() ad_zombiek_standE10 =[ $idlec10,  ad_zombiek_standE11 ] {ad_ai_stand();};
	game::self ().state (232.0f, G->ad_zombiek_standE11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:144
void ad_zombiek_standE11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE11);
	// void() ad_zombiek_standE11 =[ $idlec11,  ad_zombiek_standE12 ] {ad_ai_stand();};
	game::self ().state (233.0f, G->ad_zombiek_standE12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:145
void ad_zombiek_standE12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE12);
	// void() ad_zombiek_standE12 =[ $idlec12,  ad_zombiek_standE13 ] {ad_ai_stand();};
	game::self ().state (234.0f, G->ad_zombiek_standE13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:146
void ad_zombiek_standE13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE13);
	// void() ad_zombiek_standE13 =[ $idlec13,  ad_zombiek_standE14 ] {ad_ai_stand();};
	game::self ().state (235.0f, G->ad_zombiek_standE14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:147
void ad_zombiek_standE14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE14);
	// void() ad_zombiek_standE14 =[ $idlec14,  ad_zombiek_standE15 ] {ad_ai_stand();};
	game::self ().state (236.0f, G->ad_zombiek_standE15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:148
void ad_zombiek_standE15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE15);
	// void() ad_zombiek_standE15 =[ $idlec15,  ad_zombiek_standE16 ] {ad_ai_stand();};
	game::self ().state (237.0f, G->ad_zombiek_standE16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:149
void ad_zombiek_standE16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE16);
	// void() ad_zombiek_standE16 =[ $idled1,  ad_zombiek_standE17 ] {ad_ai_stand();};
	game::self ().state (238.0f, G->ad_zombiek_standE17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:150
void ad_zombiek_standE17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE17);
	// void() ad_zombiek_standE17 =[ $idled2,  ad_zombiek_standE18 ] {ad_ai_stand();};
	game::self ().state (239.0f, G->ad_zombiek_standE18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:151
void ad_zombiek_standE18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE18);
	// void() ad_zombiek_standE18 =[ $idled3,  ad_zombiek_standE19 ] {ad_ai_stand();};
	game::self ().state (240.0f, G->ad_zombiek_standE19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:152
void ad_zombiek_standE19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE19);
	// void() ad_zombiek_standE19 =[ $idled4,  ad_zombiek_standE20 ] {ad_ai_stand();};
	game::self ().state (241.0f, G->ad_zombiek_standE20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:153
void ad_zombiek_standE20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE20);
	// void() ad_zombiek_standE20 =[ $idled5,  ad_zombiek_standE21 ] {ad_ai_stand();};
	game::self ().state (242.0f, G->ad_zombiek_standE21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:154
void ad_zombiek_standE21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE21);
	// void() ad_zombiek_standE21 =[ $idled6,  ad_zombiek_standE22 ] {ad_ai_stand();};
	game::self ().state (243.0f, G->ad_zombiek_standE22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:155
void ad_zombiek_standE22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE22);
	// void() ad_zombiek_standE22 =[ $idled7,  ad_zombiek_standE23 ] {ad_ai_stand();};
	game::self ().state (244.0f, G->ad_zombiek_standE23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:156
void ad_zombiek_standE23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE23);
	// void() ad_zombiek_standE23 =[ $idled8,  ad_zombiek_standE24 ] {ad_ai_stand();};
	game::self ().state (245.0f, G->ad_zombiek_standE24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:157
void ad_zombiek_standE24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE24);
	// void() ad_zombiek_standE24 =[ $idled9,  ad_zombiek_standE25 ] {ad_ai_stand();};
	game::self ().state (246.0f, G->ad_zombiek_standE25);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:158
void ad_zombiek_standE25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE25);
	// void() ad_zombiek_standE25 =[ $idled10,  ad_zombiek_standE26 ] {ad_ai_stand();};
	game::self ().state (247.0f, G->ad_zombiek_standE26);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:159
void ad_zombiek_standE26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE26);
	// void() ad_zombiek_standE26 =[ $idled11,  ad_zombiek_standE27 ] {ad_ai_stand();};
	game::self ().state (248.0f, G->ad_zombiek_standE27);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:160
void ad_zombiek_standE27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE27);
	// void() ad_zombiek_standE27 =[ $idled12,  ad_zombiek_standE28 ] {ad_ai_stand();};
	game::self ().state (249.0f, G->ad_zombiek_standE28);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:161
void ad_zombiek_standE28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE28);
	// void() ad_zombiek_standE28 =[ $idled13,  ad_zombiek_standE29 ] {ad_ai_stand();};
	game::self ().state (250.0f, G->ad_zombiek_standE29);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:162
void ad_zombiek_standE29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE29);
	// void() ad_zombiek_standE29 =[ $idled14,  ad_zombiek_standE30 ] {ad_ai_stand();};
	game::self ().state (251.0f, G->ad_zombiek_standE30);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:163
void ad_zombiek_standE30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_standE30);
	// void() ad_zombiek_standE30 =[ $idled15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	game::self ().state (252.0f, G->ad_zombiek_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:166
void ad_zombiek_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand1);
	// void() ad_zombiek_stand1 =[ $stand1,  ad_zombiek_stand2 ] {ad_ai_stand();};
	game::self ().state (0.0f, G->ad_zombiek_stand2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:167
void ad_zombiek_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand2);
	// void() ad_zombiek_stand2 =[ $stand2,  ad_zombiek_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_zombiek_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:168
void ad_zombiek_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand3);
	// void() ad_zombiek_stand3 =[ $stand3,  ad_zombiek_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_zombiek_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:169
void ad_zombiek_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand4);
	// void() ad_zombiek_stand4 =[ $stand4,  ad_zombiek_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_zombiek_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:170
void ad_zombiek_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand5);
	// void() ad_zombiek_stand5 =[ $stand5,  ad_zombiek_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_zombiek_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:171
void ad_zombiek_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand6);
	// void() ad_zombiek_stand6 =[ $stand6,  ad_zombiek_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_zombiek_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:172
void ad_zombiek_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand7);
	// void() ad_zombiek_stand7 =[ $stand7,  ad_zombiek_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_zombiek_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:173
void ad_zombiek_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand8);
	// void() ad_zombiek_stand8 =[ $stand8,  ad_zombiek_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_zombiek_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:174
void ad_zombiek_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand9);
	// void() ad_zombiek_stand9 =[ $stand9,  ad_zombiek_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_zombiek_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:175
void ad_zombiek_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand10);
	// void() ad_zombiek_stand10 =[ $stand10,  ad_zombiek_stand11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_zombiek_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:176
void ad_zombiek_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand11);
	// void() ad_zombiek_stand11 =[ $stand11,  ad_zombiek_stand12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_zombiek_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:177
void ad_zombiek_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand12);
	// void() ad_zombiek_stand12 =[ $stand12,  ad_zombiek_stand13 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_zombiek_stand13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:178
void ad_zombiek_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand13);
	// void() ad_zombiek_stand13 =[ $stand13,  ad_zombiek_stand14 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_zombiek_stand14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:179
void ad_zombiek_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand14);
	// void() ad_zombiek_stand14 =[ $stand14,  ad_zombiek_stand15 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_zombiek_stand15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_zombiek.qc:180
void ad_zombiek_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_stand15);
	// void() ad_zombiek_stand15 =[ $stand15,  ad_zombiek_stand1 ] {
	game::self ().state (14.0f, G->ad_zombiek_stand1);
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		// if (self.lip < 1) self.think = ad_zombiek_standB1;    // Pick brains!
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standB1);
			// else if (self.lip < 2) self.think = ad_zombiek_standE1; // Look BOTH
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standE1);
			// else if (self.lip < 3) self.think = ad_zombiek_standC1; // Look LEFT
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standC1);
			// else self.think = ad_zombiek_standD1;          // Look RIGHT
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standD1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_zombiek.qc:198
void ad_zombiek_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk1);
	// void() ad_zombiek_walk1 =[ $walk1,  ad_zombiek_walk2 ] {
	game::self ().state (15.0f, G->ad_zombiek_walk2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(1);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:200
void ad_zombiek_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk2);
	// void() ad_zombiek_walk2 =[ $walk2,  ad_zombiek_walk3 ] {ad_ai_walk(1);};
	game::self ().state (16.0f, G->ad_zombiek_walk3);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:201
void ad_zombiek_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk3);
	// void() ad_zombiek_walk3 =[ $walk3,  ad_zombiek_walk4 ] {ad_ai_walk(4);};
	game::self ().state (17.0f, G->ad_zombiek_walk4);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_zombiek.qc:202
void ad_zombiek_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk4);
	// void() ad_zombiek_walk4 =[ $walk4,  ad_zombiek_walk5 ] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_zombiek_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_zombiek.qc:203
void ad_zombiek_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk5);
	// void() ad_zombiek_walk5 =[ $walk5,  ad_zombiek_walk6 ] {ad_ai_walk(2);};
	game::self ().state (19.0f, G->ad_zombiek_walk6);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_zombiek.qc:204
void ad_zombiek_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk6);
	// void() ad_zombiek_walk6 =[ $walk6,  ad_zombiek_walk7 ] {ad_ai_walk(1);};
	game::self ().state (20.0f, G->ad_zombiek_walk7);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:205
void ad_zombiek_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk7);
	// void() ad_zombiek_walk7 =[ $walk7,  ad_zombiek_walk8 ] {ad_ai_walk(1);};
	game::self ().state (21.0f, G->ad_zombiek_walk8);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:206
void ad_zombiek_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk8);
	// void() ad_zombiek_walk8 =[ $walk8,  ad_zombiek_walk9 ] {ad_ai_walk(1);ad_monster_footstep(ad_FALSE);};
	game::self ().state (22.0f, G->ad_zombiek_walk9);
	qc::ad_ai_walk (1.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:207
void ad_zombiek_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk9);
	// void() ad_zombiek_walk9 =[ $walk9,  ad_zombiek_walk10] {ad_ai_walk(1);};
	game::self ().state (23.0f, G->ad_zombiek_walk10);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:208
void ad_zombiek_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk10);
	// void() ad_zombiek_walk10 =[ $walk10, ad_zombiek_walk11] {ad_ai_walk(1);};
	game::self ().state (24.0f, G->ad_zombiek_walk11);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:209
void ad_zombiek_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk11);
	// void() ad_zombiek_walk11 =[ $walk11, ad_zombiek_walk12] {ad_ai_walk(1);};
	game::self ().state (25.0f, G->ad_zombiek_walk12);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:210
void ad_zombiek_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk12);
	// void() ad_zombiek_walk12 =[ $walk12, ad_zombiek_walk13] {ad_ai_walk(1);ad_monster_footstep(ad_TRUE);}; // Scrapping Clubfoot
	game::self ().state (26.0f, G->ad_zombiek_walk13);
	qc::ad_ai_walk (1.0f);
	qc::ad_monster_footstep (game::self (), G->TRUE_);
}

// ad/ad_mon_zombiek.qc:211
void ad_zombiek_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk13);
	// void() ad_zombiek_walk13 =[ $walk13, ad_zombiek_walk14] {ad_ai_walk(1);};
	game::self ().state (27.0f, G->ad_zombiek_walk14);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:212
void ad_zombiek_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_walk14);
	// void() ad_zombiek_walk14 =[ $walk14, ad_zombiek_walk1 ] {ad_zombiek_sound(2);ad_ai_walk(1);};
	game::self ().state (28.0f, G->ad_zombiek_walk1);
	qc::ad_zombiek_sound (game::self (), 2.0f);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:215
void ad_zombiek_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run1);
	// void() ad_zombiek_run1  =[ $run1,  ad_zombiek_run2 ] {
	game::self ().state (29.0f, G->ad_zombiek_run2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(12);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:217
void ad_zombiek_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run2);
	// void() ad_zombiek_run2  =[ $run2,  ad_zombiek_run3 ] {ad_ai_run(12);};
	game::self ().state (30.0f, G->ad_zombiek_run3);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:218
void ad_zombiek_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run3);
	// void() ad_zombiek_run3  =[ $run3,  ad_zombiek_run4 ] {ad_ai_run(13);};
	game::self ().state (31.0f, G->ad_zombiek_run4);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_zombiek.qc:219
void ad_zombiek_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run4);
	// void() ad_zombiek_run4  =[ $run4,  ad_zombiek_run5 ] {ad_ai_run(12);};
	game::self ().state (32.0f, G->ad_zombiek_run5);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:220
void ad_zombiek_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run5);
	// void() ad_zombiek_run5  =[ $run5,  ad_zombiek_run6 ] {ad_ai_run(12);ad_monster_footstep(ad_FALSE);};
	game::self ().state (33.0f, G->ad_zombiek_run6);
	qc::ad_ai_run (12.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:221
void ad_zombiek_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run6);
	// void() ad_zombiek_run6  =[ $run6,  ad_zombiek_run7 ] {ad_ai_run(12);};
	game::self ().state (34.0f, G->ad_zombiek_run7);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:222
void ad_zombiek_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run7);
	// void() ad_zombiek_run7  =[ $run7,  ad_zombiek_run8 ] {ad_ai_run(12);};
	game::self ().state (35.0f, G->ad_zombiek_run8);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:223
void ad_zombiek_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run8);
	// void() ad_zombiek_run8  =[ $run8,  ad_zombiek_run9 ] {ad_ai_run(11);};
	game::self ().state (36.0f, G->ad_zombiek_run9);
	qc::ad_ai_run (11.0f);
}

// ad/ad_mon_zombiek.qc:224
void ad_zombiek_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run9);
	// void() ad_zombiek_run9  =[ $run9,  ad_zombiek_run10 ] {ad_ai_run(14);};
	game::self ().state (37.0f, G->ad_zombiek_run10);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_zombiek.qc:225
void ad_zombiek_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run10);
	// void() ad_zombiek_run10 =[ $run10,  ad_zombiek_run11 ] {ad_ai_run(13);};
	game::self ().state (38.0f, G->ad_zombiek_run11);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_zombiek.qc:226
void ad_zombiek_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_run11);
	// void() ad_zombiek_run11 =[ $run11,  ad_zombiek_run1 ] {ad_ai_run(11);
	game::self ().state (39.0f, G->ad_zombiek_run1);
	qc::ad_ai_run (11.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// };
}

// ad/ad_mon_zombiek.qc:235
void ad_zombiek_attb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb1);
	// void() ad_zombiek_attb1 =[ $attb2,  ad_zombiek_attb6 ] {ad_ai_face();};
	self.state (172.0f, G->ad_zombiek_attb6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:236
void ad_zombiek_attb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb6);
	// void() ad_zombiek_attb6 =[ $attb6,  ad_zombiek_attb8 ] {ad_ai_face();};
	self.state (176.0f, G->ad_zombiek_attb8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:237
void ad_zombiek_attb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb8);
	// void() ad_zombiek_attb8 =[ $attb8,  ad_zombiek_attb9 ] {ad_ai_face();ad_zombiek_sound(7);};
	self.state (178.0f, G->ad_zombiek_attb9);
	qc::ad_ai_face (self);
	qc::ad_zombiek_sound (self, 7.0f);
}

// ad/ad_mon_zombiek.qc:238
void ad_zombiek_attb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb9);
	// void() ad_zombiek_attb9 =[ $attb9,  ad_zombiek_attb10] {ad_ai_face();};
	self.state (179.0f, G->ad_zombiek_attb10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:239
void ad_zombiek_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb10);
	// void() ad_zombiek_attb10=[ $attb10, ad_zombiek_attb11] {ad_ai_face();ad_ai_melee();};
	game::self ().state (180.0f, G->ad_zombiek_attb11);
	qc::ad_ai_face (game::self ());
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:240
void ad_zombiek_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb11);
	// void() ad_zombiek_attb11=[ $attb11, ad_zombiek_attb12] {ad_ai_melee();};
	game::self ().state (181.0f, G->ad_zombiek_attb12);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:241
void ad_zombiek_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb12);
	// void() ad_zombiek_attb12=[ $attb12, ad_zombiek_attb13] {ad_ai_melee();};
	game::self ().state (182.0f, G->ad_zombiek_attb13);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:242
void ad_zombiek_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb13);
	// void() ad_zombiek_attb13=[ $attb13, ad_zombiek_attb14] {};
	game::self ().state (183.0f, G->ad_zombiek_attb14);
}

// ad/ad_mon_zombiek.qc:243
void ad_zombiek_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb14);
	// void() ad_zombiek_attb14=[ $attb14, ad_zombiek_attb15] {};
	game::self ().state (184.0f, G->ad_zombiek_attb15);
}

// ad/ad_mon_zombiek.qc:244
void ad_zombiek_attb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb15);
	// void() ad_zombiek_attb15=[ $attb15, ad_zombiek_attb16] {};
	game::self ().state (185.0f, G->ad_zombiek_attb16);
}

// ad/ad_mon_zombiek.qc:245
void ad_zombiek_attb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb16);
	// void() ad_zombiek_attb16=[ $attb16, ad_zombiek_attb17] {};
	game::self ().state (186.0f, G->ad_zombiek_attb17);
}

// ad/ad_mon_zombiek.qc:246
void ad_zombiek_attb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attb17);
	// void() ad_zombiek_attb17=[ $attb17, ad_zombiek_run1 ] {};
	game::self ().state (187.0f, G->ad_zombiek_run1);
}

// ad/ad_mon_zombiek.qc:251
void ad_zombiek_attc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc1);
	// void() ad_zombiek_attc1 =[ $attc2,  ad_zombiek_attc4 ] {ad_ai_face();};
	self.state (189.0f, G->ad_zombiek_attc4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:252
void ad_zombiek_attc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc4);
	// void() ad_zombiek_attc4 =[ $attc4,  ad_zombiek_attc5 ] {ad_ai_face();};
	self.state (191.0f, G->ad_zombiek_attc5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:253
void ad_zombiek_attc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc5);
	// void() ad_zombiek_attc5 =[ $attc5,  ad_zombiek_attc6 ] {ad_zombiek_sound(7); ad_ai_face();};
	self.state (192.0f, G->ad_zombiek_attc6);
	qc::ad_zombiek_sound (self, 7.0f);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:254
void ad_zombiek_attc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc6);
	// void() ad_zombiek_attc6 =[ $attc6,  ad_zombiek_attc7 ] {ad_ai_face();};
	self.state (193.0f, G->ad_zombiek_attc7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:255
void ad_zombiek_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc7);
	// void() ad_zombiek_attc7 =[ $attc7,  ad_zombiek_attc8 ] {ad_ai_face();ad_ai_melee();};
	game::self ().state (194.0f, G->ad_zombiek_attc8);
	qc::ad_ai_face (game::self ());
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:256
void ad_zombiek_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc8);
	// void() ad_zombiek_attc8 =[ $attc8,  ad_zombiek_attc9 ] {ad_ai_melee();};
	game::self ().state (195.0f, G->ad_zombiek_attc9);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:257
void ad_zombiek_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc9);
	// void() ad_zombiek_attc9 =[ $attc9,  ad_zombiek_attc10] {ad_ai_melee();};
	game::self ().state (196.0f, G->ad_zombiek_attc10);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:258
void ad_zombiek_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc10);
	// void() ad_zombiek_attc10=[ $attc10, ad_zombiek_attc11] {};
	game::self ().state (197.0f, G->ad_zombiek_attc11);
}

// ad/ad_mon_zombiek.qc:259
void ad_zombiek_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc11);
	// void() ad_zombiek_attc11=[ $attc11, ad_zombiek_attc12] {};
	game::self ().state (198.0f, G->ad_zombiek_attc12);
}

// ad/ad_mon_zombiek.qc:260
void ad_zombiek_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc12);
	// void() ad_zombiek_attc12=[ $attc12, ad_zombiek_attc13] {};
	game::self ().state (199.0f, G->ad_zombiek_attc13);
}

// ad/ad_mon_zombiek.qc:261
void ad_zombiek_attc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc13);
	// void() ad_zombiek_attc13=[ $attc13, ad_zombiek_attc14] {};
	game::self ().state (200.0f, G->ad_zombiek_attc14);
}

// ad/ad_mon_zombiek.qc:262
void ad_zombiek_attc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_attc14);
	// void() ad_zombiek_attc14=[ $attc14, ad_zombiek_run1 ] {};
	game::self ().state (201.0f, G->ad_zombiek_run1);
}

// ad/ad_mon_zombiek.qc:266
void ad_zombiek_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_melee);
	int t0;
	glm::vec3 ad_before;
	// ad_ai_face ();  // Turn towards enemy target
	qc::ad_ai_face (self);
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = self->origin;
	// ad_walkmove (self.ideal_yaw, 20);
	qc::ad_walkmove (self, self->ideal_yaw, 20.0f);
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step (self, ad_before);
	// if (random() < 0.5) ad_zombiek_attb1(); // Stationary over arm swing
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::ad_zombiek_attb1 (self);
		// };
		return;
	}
	// else ad_zombiek_attc1();     // Stationary sideways swing
	qc::ad_zombiek_attc1 (self);
	// };
}

// ad/ad_mon_zombiek.qc:283
void ad_zombiek_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage (G->other, G->self) != 0.0f;
	if (QI (t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_zombiek.qc:318
void ad_zombiek_jump1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump1);
	// void() ad_zombiek_jump1 =[ $atta1,  ad_zombiek_jump2 ] {ad_ai_charge(12);
	self.state (152.0f, G->ad_zombiek_jump2);
	qc::ad_ai_charge (self, 12.0f);
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_zombiek_sound(3); // Moan about jumping forward
	qc::ad_zombiek_sound (self, 3.0f);
	// };
}

// ad/ad_mon_zombiek.qc:322
void ad_zombiek_jump2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump2);
	// void() ad_zombiek_jump2 =[ $atta2,  ad_zombiek_jump3 ] {ad_ai_charge(16);};
	self.state (153.0f, G->ad_zombiek_jump3);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_zombiek.qc:323
void ad_zombiek_jump3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump3);
	float t0;
	int t1;
	glm::vec3 v0;
	// void() ad_zombiek_jump3 =[ $atta3,  ad_zombiek_jump4 ] {
	self.state (154.0f, G->ad_zombiek_jump4);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_zombiek_JumpTouch;
	self.set (&qfields::touch, G->ad_zombiek_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*(self.ad_jumpdist_x + random()*50)) + ('0 0 1'*self.ad_jumpdist_z);
	t0 = self->ad_jumpdist.x;
	t1 = QI (qbi::random () * 50.0f);
	v0 = G->v_forward * (t0 + QF (t1));
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 590210, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_zombiek.qc:335
void ad_zombiek_jump4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump4);
	// void() ad_zombiek_jump4 =[ $atta4,  ad_zombiek_jump5 ] {ad_ai_face();};
	self.state (155.0f, G->ad_zombiek_jump5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:336
void ad_zombiek_jump5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump5);
	// void() ad_zombiek_jump5 =[ $atta5,  ad_zombiek_jump6 ] {ad_ai_face();};
	self.state (156.0f, G->ad_zombiek_jump6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:337
void ad_zombiek_jump6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump6);
	// void() ad_zombiek_jump6 =[ $atta6,  ad_zombiek_jump6 ] {ad_ai_face();};
	self.state (157.0f, G->ad_zombiek_jump6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:338
void ad_zombiek_jump7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump7);
	// void() ad_zombiek_jump7 =[ $atta7,  ad_zombiek_jump7 ] {ad_ai_face();};
	self.state (158.0f, G->ad_zombiek_jump7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_zombiek.qc:339
void ad_zombiek_jump8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump8);
	float t0, t1;
	// void() ad_zombiek_jump8 =[ $atta8,  ad_zombiek_jump9 ] {ad_ai_face();
	self.state (159.0f, G->ad_zombiek_jump9);
	qc::ad_ai_face (self);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// if (!checkbottom(self)) {
		t0 = bi::checkbottom (self);
		if (!QI (t0))
		{
			// self.ideal_yaw = random() * 360;  //random jump angle
			t0 = qbi::random () * 360.0f;
			self.set (&qfields::ideal_yaw, t0);
			// self.think = ad_zombiek_jump3;
			self.set (&qfields::think, G->ad_zombiek_jump3);
		}
		// self.oldorigin = self.origin;
	}
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_zombiek.qc:352
void ad_zombiek_jump9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump9);
	// void() ad_zombiek_jump9 =[ $atta9,  ad_zombiek_jump10] {ad_ai_melee();};
	game::self ().state (160.0f, G->ad_zombiek_jump10);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:353
void ad_zombiek_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump10);
	// void() ad_zombiek_jump10=[ $atta10, ad_zombiek_jump11] {ad_ai_melee();};
	game::self ().state (161.0f, G->ad_zombiek_jump11);
	qc::ad_ai_melee ();
}

// ad/ad_mon_zombiek.qc:354
void ad_zombiek_jump11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump11);
	// void() ad_zombiek_jump11=[ $atta11, ad_zombiek_jump12] {};
	game::self ().state (162.0f, G->ad_zombiek_jump12);
}

// ad/ad_mon_zombiek.qc:355
void ad_zombiek_jump12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump12);
	float t0;
	// void() ad_zombiek_jump12=[ $atta12, ad_zombiek_jump13] {
	self.state (163.0f, G->ad_zombiek_jump13);
	// if (random() < 0.5) self.think = ad_zombiek_jump15;}; // quick recovery
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::think, G->ad_zombiek_jump15);
	}
}

// ad/ad_mon_zombiek.qc:357
void ad_zombiek_jump13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump13);
	// void() ad_zombiek_jump13=[ $atta13, ad_zombiek_jump14] {};
	game::self ().state (164.0f, G->ad_zombiek_jump14);
}

// ad/ad_mon_zombiek.qc:358
void ad_zombiek_jump14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump14);
	// void() ad_zombiek_jump14=[ $atta14, ad_zombiek_jump16] {};
	game::self ().state (165.0f, G->ad_zombiek_jump16);
}

// ad/ad_mon_zombiek.qc:359
void ad_zombiek_jump15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump15);
	// void() ad_zombiek_jump15=[ $atta15, ad_zombiek_jump16] {};
	game::self ().state (166.0f, G->ad_zombiek_jump16);
}

// ad/ad_mon_zombiek.qc:360
void ad_zombiek_jump16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump16);
	// void() ad_zombiek_jump16=[ $atta16, ad_zombiek_jump18] {};
	game::self ().state (167.0f, G->ad_zombiek_jump18);
}

// ad/ad_mon_zombiek.qc:361
void ad_zombiek_jump18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_jump18);
	// void() ad_zombiek_jump18=[ $atta18, ad_zombiek_run1 ] {ad_ai_resetangles();};
	self.state (169.0f, G->ad_zombiek_run1);
	qc::ad_ai_resetangles (self);
}

// ad/ad_mon_zombiek.qc:366
void ad_zombiek_paina1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina1);
	// void() ad_zombiek_paina1 =[ $paina1,  ad_zombiek_paina2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	self.state (40.0f, G->ad_zombiek_paina2);
	qc::ad_zombiek_sound (self, 4.0f);
	qc::ad_ai_painforward (self, 8.0f);
}

// ad/ad_mon_zombiek.qc:367
void ad_zombiek_paina2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina2);
	// void() ad_zombiek_paina2 =[ $paina2,  ad_zombiek_paina3 ] {ad_ai_painforward(3);};
	self.state (41.0f, G->ad_zombiek_paina3);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:368
void ad_zombiek_paina3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina3);
	// void() ad_zombiek_paina3 =[ $paina3,  ad_zombiek_paina4 ] {ad_ai_painforward(3);};
	self.state (42.0f, G->ad_zombiek_paina4);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:369
void ad_zombiek_paina4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina4);
	// void() ad_zombiek_paina4 =[ $paina4,  ad_zombiek_paina5 ] {ad_ai_painforward(3);ad_monster_footstep(ad_FALSE);};
	self.state (43.0f, G->ad_zombiek_paina5);
	qc::ad_ai_painforward (self, 3.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:370
void ad_zombiek_paina5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina5);
	// void() ad_zombiek_paina5 =[ $paina5,  ad_zombiek_paina6 ] {ad_ai_painforward(3);};
	self.state (44.0f, G->ad_zombiek_paina6);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:371
void ad_zombiek_paina6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina6);
	// void() ad_zombiek_paina6 =[ $paina6,  ad_zombiek_paina7 ] {ad_ai_painforward(3);};
	self.state (45.0f, G->ad_zombiek_paina7);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:372
void ad_zombiek_paina7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina7);
	// void() ad_zombiek_paina7 =[ $paina7,  ad_zombiek_paina8 ] {ad_ai_painforward(3);};
	self.state (46.0f, G->ad_zombiek_paina8);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:373
void ad_zombiek_paina8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina8);
	// void() ad_zombiek_paina8 =[ $paina8,  ad_zombiek_paina9 ] {ad_ai_painforward(3);};
	self.state (47.0f, G->ad_zombiek_paina9);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:374
void ad_zombiek_paina9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina9);
	// void() ad_zombiek_paina9 =[ $paina9,  ad_zombiek_paina10 ] {ad_ai_painforward(2);ad_monster_footstep(ad_FALSE);};
	self.state (48.0f, G->ad_zombiek_paina10);
	qc::ad_ai_painforward (self, 2.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:375
void ad_zombiek_paina10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina10);
	// void() ad_zombiek_paina10 =[ $paina10,  ad_zombiek_paina11 ] {ad_ai_painforward(1);};
	self.state (49.0f, G->ad_zombiek_paina11);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_zombiek.qc:376
void ad_zombiek_paina11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina11);
	// void() ad_zombiek_paina11 =[ $paina11,  ad_zombiek_paina12 ] {ad_ai_painforward(2);};
	self.state (50.0f, G->ad_zombiek_paina12);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_zombiek.qc:377
void ad_zombiek_paina12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paina12);
	// void() ad_zombiek_paina12 =[ $paina12,  ad_zombiek_run1 ] {ad_ai_painforward(1);self.ad_inpain = 0;};
	self.state (51.0f, G->ad_zombiek_run1);
	qc::ad_ai_painforward (self, 1.0f);
	self.set (&qfields::ad_inpain, 0.0f);
}

// ad/ad_mon_zombiek.qc:380
void ad_zombiek_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb1);
	// void() ad_zombiek_painb1 =[ $painb1,  ad_zombiek_painb2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	self.state (52.0f, G->ad_zombiek_painb2);
	qc::ad_zombiek_sound (self, 4.0f);
	qc::ad_ai_painforward (self, 8.0f);
}

// ad/ad_mon_zombiek.qc:381
void ad_zombiek_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb2);
	// void() ad_zombiek_painb2 =[ $painb2,  ad_zombiek_painb3 ] {ad_ai_pain(1);};
	game::self ().state (53.0f, G->ad_zombiek_painb3);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:382
void ad_zombiek_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb3);
	// void() ad_zombiek_painb3 =[ $painb3,  ad_zombiek_painb4 ] {ad_ai_pain(1);};
	game::self ().state (54.0f, G->ad_zombiek_painb4);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:383
void ad_zombiek_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb4);
	// void() ad_zombiek_painb4 =[ $painb4,  ad_zombiek_painb5 ] {ad_ai_pain(1);};
	game::self ().state (55.0f, G->ad_zombiek_painb5);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:384
void ad_zombiek_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb5);
	// void() ad_zombiek_painb5 =[ $painb5,  ad_zombiek_painb6 ] {ad_ai_pain(1);};
	game::self ().state (56.0f, G->ad_zombiek_painb6);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:385
void ad_zombiek_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb6);
	// void() ad_zombiek_painb6 =[ $painb6,  ad_zombiek_painb7 ] {ad_ai_pain(2);};
	game::self ().state (57.0f, G->ad_zombiek_painb7);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:386
void ad_zombiek_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb7);
	// void() ad_zombiek_painb7 =[ $painb7,  ad_zombiek_painb8 ] {ad_ai_pain(2);};
	game::self ().state (58.0f, G->ad_zombiek_painb8);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:387
void ad_zombiek_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb8);
	// void() ad_zombiek_painb8 =[ $painb8,  ad_zombiek_painb9 ] {ad_ai_pain(4);};
	game::self ().state (59.0f, G->ad_zombiek_painb9);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_zombiek.qc:388
void ad_zombiek_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb9);
	// void() ad_zombiek_painb9 =[ $painb9,  ad_zombiek_painb10 ] {ad_ai_pain(4);};
	game::self ().state (60.0f, G->ad_zombiek_painb10);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_zombiek.qc:389
void ad_zombiek_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb10);
	// void() ad_zombiek_painb10 =[ $painb10,  ad_zombiek_painb11 ] {ad_ai_pain(4);};
	game::self ().state (61.0f, G->ad_zombiek_painb11);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_zombiek.qc:390
void ad_zombiek_painb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb11);
	// void() ad_zombiek_painb11 =[ $painb11,  ad_zombiek_painb12 ] {ad_ai_pain(2);ad_monster_footstep(ad_FALSE);};
	self.state (62.0f, G->ad_zombiek_painb12);
	qc::ad_ai_pain (self, 2.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:391
void ad_zombiek_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb12);
	// void() ad_zombiek_painb12 =[ $painb12,  ad_zombiek_painb13 ] {ad_ai_pain(2);};
	game::self ().state (63.0f, G->ad_zombiek_painb13);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:392
void ad_zombiek_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb13);
	// void() ad_zombiek_painb13 =[ $painb13,  ad_zombiek_painb14 ] {ad_ai_pain(3);};
	game::self ().state (64.0f, G->ad_zombiek_painb14);
	qc::ad_ai_pain (game::self (), 3.0f);
}

// ad/ad_mon_zombiek.qc:393
void ad_zombiek_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb14);
	// void() ad_zombiek_painb14 =[ $painb14,  ad_zombiek_painb15 ] {};
	game::self ().state (65.0f, G->ad_zombiek_painb15);
}

// ad/ad_mon_zombiek.qc:394
void ad_zombiek_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb15);
	// void() ad_zombiek_painb15 =[ $painb15,  ad_zombiek_painb16 ] {};
	game::self ().state (66.0f, G->ad_zombiek_painb16);
}

// ad/ad_mon_zombiek.qc:395
void ad_zombiek_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb16);
	// void() ad_zombiek_painb16 =[ $painb16,  ad_zombiek_painb17 ] {};
	game::self ().state (67.0f, G->ad_zombiek_painb17);
}

// ad/ad_mon_zombiek.qc:396
void ad_zombiek_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb17);
	// void() ad_zombiek_painb17 =[ $painb17,  ad_zombiek_painb18 ] {};
	game::self ().state (68.0f, G->ad_zombiek_painb18);
}

// ad/ad_mon_zombiek.qc:397
void ad_zombiek_painb18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb18);
	// void() ad_zombiek_painb18 =[ $painb18,  ad_zombiek_painb19 ] {ad_ai_painforward(3);};
	self.state (69.0f, G->ad_zombiek_painb19);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:398
void ad_zombiek_painb19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb19);
	// void() ad_zombiek_painb19 =[ $painb19,  ad_zombiek_painb20 ] {ad_ai_painforward(3);};
	self.state (70.0f, G->ad_zombiek_painb20);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:399
void ad_zombiek_painb20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb20);
	// void() ad_zombiek_painb20 =[ $painb20,  ad_zombiek_painb21 ] {ad_ai_painforward(3);};
	self.state (71.0f, G->ad_zombiek_painb21);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:400
void ad_zombiek_painb21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb21);
	// void() ad_zombiek_painb21 =[ $painb21,  ad_zombiek_painb22 ] {ad_ai_painforward(3);};
	self.state (72.0f, G->ad_zombiek_painb22);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:401
void ad_zombiek_painb22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb22);
	// void() ad_zombiek_painb22 =[ $painb22,  ad_zombiek_painb23 ] {ad_ai_painforward(3);};
	self.state (73.0f, G->ad_zombiek_painb23);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:402
void ad_zombiek_painb23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb23);
	// void() ad_zombiek_painb23 =[ $painb23,  ad_zombiek_painb24 ] {ad_ai_painforward(3);};
	self.state (74.0f, G->ad_zombiek_painb24);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:403
void ad_zombiek_painb24 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb24);
	// void() ad_zombiek_painb24 =[ $painb24,  ad_zombiek_painb25 ] {ad_ai_painforward(3);};
	self.state (75.0f, G->ad_zombiek_painb25);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:404
void ad_zombiek_painb25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painb25);
	// void() ad_zombiek_painb25 =[ $painb25,  ad_zombiek_run1 ] {ad_ai_painforward(3);};
	self.state (76.0f, G->ad_zombiek_run1);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:407
void ad_zombiek_painc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc1);
	// void() ad_zombiek_painc1 =[ $painc1,  ad_zombiek_painc2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	self.state (77.0f, G->ad_zombiek_painc2);
	qc::ad_zombiek_sound (self, 4.0f);
	qc::ad_ai_painforward (self, 8.0f);
}

// ad/ad_mon_zombiek.qc:408
void ad_zombiek_painc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc2);
	// void() ad_zombiek_painc2 =[ $painc2,  ad_zombiek_painc3 ] {ad_ai_painforward(6);};
	self.state (78.0f, G->ad_zombiek_painc3);
	qc::ad_ai_painforward (self, 6.0f);
}

// ad/ad_mon_zombiek.qc:409
void ad_zombiek_painc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc3);
	// void() ad_zombiek_painc3 =[ $painc3,  ad_zombiek_painc4 ] {ad_ai_painforward(5);};
	self.state (79.0f, G->ad_zombiek_painc4);
	qc::ad_ai_painforward (self, 5.0f);
}

// ad/ad_mon_zombiek.qc:410
void ad_zombiek_painc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc4);
	// void() ad_zombiek_painc4 =[ $painc4,  ad_zombiek_painc5 ] {ad_ai_painforward(7);ad_zombiek_sound(5);};
	self.state (80.0f, G->ad_zombiek_painc5);
	qc::ad_ai_painforward (self, 7.0f);
	qc::ad_zombiek_sound (self, 5.0f);
}

// ad/ad_mon_zombiek.qc:411
void ad_zombiek_painc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc5);
	// void() ad_zombiek_painc5 =[ $painc5,  ad_zombiek_painc6 ] {ad_ai_painforward(6);};
	self.state (81.0f, G->ad_zombiek_painc6);
	qc::ad_ai_painforward (self, 6.0f);
}

// ad/ad_mon_zombiek.qc:412
void ad_zombiek_painc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc6);
	// void() ad_zombiek_painc6 =[ $painc6,  ad_zombiek_painc7 ] {ad_ai_painforward(3);};
	self.state (82.0f, G->ad_zombiek_painc7);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:413
void ad_zombiek_painc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc7);
	// void() ad_zombiek_painc7 =[ $painc7,  ad_zombiek_painc8 ] {ad_ai_painforward(3);};
	self.state (83.0f, G->ad_zombiek_painc8);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:414
void ad_zombiek_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc8);
	// void() ad_zombiek_painc8 =[ $painc8,  ad_zombiek_painc9 ] {};
	game::self ().state (84.0f, G->ad_zombiek_painc9);
}

// ad/ad_mon_zombiek.qc:415
void ad_zombiek_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc9);
	// void() ad_zombiek_painc9 =[ $painc9,  ad_zombiek_painc10 ] {};
	game::self ().state (85.0f, G->ad_zombiek_painc10);
}

// ad/ad_mon_zombiek.qc:418
void ad_zombiek_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc10);
	// void() ad_zombiek_painc10 =[ $painc10,  ad_zombiek_painc11 ] {};
	game::self ().state (86.0f, G->ad_zombiek_painc11);
}

// ad/ad_mon_zombiek.qc:419
void ad_zombiek_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc11);
	// void() ad_zombiek_painc11 =[ $painc11,  ad_zombiek_painc12 ] {};
	game::self ().state (87.0f, G->ad_zombiek_painc12);
}

// ad/ad_mon_zombiek.qc:420
void ad_zombiek_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc12);
	// void() ad_zombiek_painc12 =[ $painc12,  ad_zombiek_painc13 ] {};
	game::self ().state (88.0f, G->ad_zombiek_painc13);
}

// ad/ad_mon_zombiek.qc:421
void ad_zombiek_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc13);
	// void() ad_zombiek_painc13 =[ $painc13,  ad_zombiek_painc14 ] {};
	game::self ().state (89.0f, G->ad_zombiek_painc14);
}

// ad/ad_mon_zombiek.qc:422
void ad_zombiek_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc14);
	// void() ad_zombiek_painc14 =[ $painc14,  ad_zombiek_painc15 ] {};
	game::self ().state (90.0f, G->ad_zombiek_painc15);
}

// ad/ad_mon_zombiek.qc:423
void ad_zombiek_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc15);
	// void() ad_zombiek_painc15 =[ $painc15,  ad_zombiek_painc16 ] {};
	game::self ().state (91.0f, G->ad_zombiek_painc16);
}

// ad/ad_mon_zombiek.qc:424
void ad_zombiek_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc16);
	// void() ad_zombiek_painc16 =[ $painc16,  ad_zombiek_painc17 ] {};
	game::self ().state (92.0f, G->ad_zombiek_painc17);
}

// ad/ad_mon_zombiek.qc:425
void ad_zombiek_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc17);
	// void() ad_zombiek_painc17 =[ $painc17,  ad_zombiek_painc18 ] {};
	game::self ().state (93.0f, G->ad_zombiek_painc18);
}

// ad/ad_mon_zombiek.qc:426
void ad_zombiek_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc18);
	// void() ad_zombiek_painc18 =[ $painc18,  ad_zombiek_painc19 ] {};
	game::self ().state (94.0f, G->ad_zombiek_painc19);
}

// ad/ad_mon_zombiek.qc:427
void ad_zombiek_painc19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc19);
	// void() ad_zombiek_painc19 =[ $painc19,  ad_zombiek_painc20 ] {ad_monster_footstep(ad_FALSE);};
	self.state (95.0f, G->ad_zombiek_painc20);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:428
void ad_zombiek_painc20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc20);
	// void() ad_zombiek_painc20 =[ $painc20,  ad_zombiek_painc21 ] {};
	game::self ().state (96.0f, G->ad_zombiek_painc21);
}

// ad/ad_mon_zombiek.qc:429
void ad_zombiek_painc21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painc21);
	// void() ad_zombiek_painc21 =[ $painc21,  ad_zombiek_run1 ] {};
	game::self ().state (97.0f, G->ad_zombiek_run1);
}

// ad/ad_mon_zombiek.qc:432
void ad_zombiek_paind1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind1);
	// void() ad_zombiek_paind1 =[ $paind1,  ad_zombiek_paind2 ] {
	self.state (98.0f, G->ad_zombiek_paind2);
	// self.ad_inpain = 2;
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound (self, 4.0f);
	// ad_ai_painforward(8);
	qc::ad_ai_painforward (self, 8.0f);
	// };
}

// ad/ad_mon_zombiek.qc:437
void ad_zombiek_paind2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind2);
	// void() ad_zombiek_paind2 =[ $paind2,  ad_zombiek_paind3 ] {ad_ai_painforward(4);};
	self.state (99.0f, G->ad_zombiek_paind3);
	qc::ad_ai_painforward (self, 4.0f);
}

// ad/ad_mon_zombiek.qc:438
void ad_zombiek_paind3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind3);
	// void() ad_zombiek_paind3 =[ $paind3,  ad_zombiek_paind4 ] {ad_ai_painforward(4);};
	self.state (100.0f, G->ad_zombiek_paind4);
	qc::ad_ai_painforward (self, 4.0f);
}

// ad/ad_mon_zombiek.qc:439
void ad_zombiek_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind4);
	// void() ad_zombiek_paind4 =[ $paind4,  ad_zombiek_paind5 ] {ad_ai_painforward(4);};
	self.state (101.0f, G->ad_zombiek_paind5);
	qc::ad_ai_painforward (self, 4.0f);
}

// ad/ad_mon_zombiek.qc:440
void ad_zombiek_paind5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind5);
	// void() ad_zombiek_paind5 =[ $paind5,  ad_zombiek_paind6 ] {ad_ai_painforward(3);};
	self.state (102.0f, G->ad_zombiek_paind6);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:441
void ad_zombiek_paind6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind6);
	// void() ad_zombiek_paind6 =[ $paind6,  ad_zombiek_paind7 ] {ad_ai_painforward(2);};
	self.state (103.0f, G->ad_zombiek_paind7);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_zombiek.qc:442
void ad_zombiek_paind7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind7);
	// void() ad_zombiek_paind7 =[ $paind7,  ad_zombiek_paind8 ] {ad_ai_painforward(2);};
	self.state (104.0f, G->ad_zombiek_paind8);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_zombiek.qc:443
void ad_zombiek_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind8);
	// void() ad_zombiek_paind8 =[ $paind8,  ad_zombiek_paind9 ] {};
	game::self ().state (105.0f, G->ad_zombiek_paind9);
}

// ad/ad_mon_zombiek.qc:444
void ad_zombiek_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind9);
	// void() ad_zombiek_paind9 =[ $paind9,  ad_zombiek_paind10 ] {};
	game::self ().state (106.0f, G->ad_zombiek_paind10);
}

// ad/ad_mon_zombiek.qc:445
void ad_zombiek_paind10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind10);
	// void() ad_zombiek_paind10 =[ $paind10,  ad_zombiek_paind11 ] {ad_zombiek_sound(5);};
	self.state (107.0f, G->ad_zombiek_paind11);
	qc::ad_zombiek_sound (self, 5.0f);
}

// ad/ad_mon_zombiek.qc:446
void ad_zombiek_paind11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind11);
	// void() ad_zombiek_paind11 =[ $paind11,  ad_zombiek_paind12 ] {self.solid = ad_SOLID_NOT;};
	self.state (108.0f, G->ad_zombiek_paind12);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_zombiek.qc:447
void ad_zombiek_paind12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind12);
	// void() ad_zombiek_paind12 =[ $paind12,  ad_zombiek_paind12 ] {ad_zombiek_onground(ad_MONAI_ZOMBIEUPD);};
	self.state (109.0f, G->ad_zombiek_paind12);
	qc::ad_zombiek_onground (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// ad/ad_mon_zombiek.qc:450
void ad_zombiek_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind13);
	// void() ad_zombiek_paind13 =[ $paind13,  ad_zombiek_paind14 ] {};
	game::self ().state (110.0f, G->ad_zombiek_paind14);
}

// ad/ad_mon_zombiek.qc:451
void ad_zombiek_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind14);
	// void() ad_zombiek_paind14 =[ $paind14,  ad_zombiek_paind15 ] {};
	game::self ().state (111.0f, G->ad_zombiek_paind15);
}

// ad/ad_mon_zombiek.qc:452
void ad_zombiek_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind15);
	// void() ad_zombiek_paind15 =[ $paind15,  ad_zombiek_paind16 ] {};
	game::self ().state (112.0f, G->ad_zombiek_paind16);
}

// ad/ad_mon_zombiek.qc:453
void ad_zombiek_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind16);
	// void() ad_zombiek_paind16 =[ $paind16,  ad_zombiek_paind17 ] {};
	game::self ().state (113.0f, G->ad_zombiek_paind17);
}

// ad/ad_mon_zombiek.qc:454
void ad_zombiek_paind17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind17);
	// void() ad_zombiek_paind17 =[ $paind17,  ad_zombiek_paind18 ] {
	self.state (114.0f, G->ad_zombiek_paind18);
	// ad_monster_footstep(ad_TRUE);ad_ai_pain(1);};  // Scrapping feet sound while standing up
	qc::ad_monster_footstep (self, G->TRUE_);
	qc::ad_ai_pain (self, 1.0f);
}

// ad/ad_mon_zombiek.qc:456
void ad_zombiek_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind18);
	// void() ad_zombiek_paind18 =[ $paind18,  ad_zombiek_paind19 ] {ad_ai_pain(1);};
	game::self ().state (115.0f, G->ad_zombiek_paind19);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:457
void ad_zombiek_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind19);
	// void() ad_zombiek_paind19 =[ $paind19,  ad_zombiek_paind20 ] {ad_ai_pain(1);};
	game::self ().state (116.0f, G->ad_zombiek_paind20);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:458
void ad_zombiek_paind20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind20);
	// void() ad_zombiek_paind20 =[ $paind20,  ad_zombiek_paind21 ] {ad_ai_pain(1);};
	game::self ().state (117.0f, G->ad_zombiek_paind21);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:459
void ad_zombiek_paind21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind21);
	// void() ad_zombiek_paind21 =[ $paind21,  ad_zombiek_paind22 ] {ad_ai_pain(1);};
	game::self ().state (118.0f, G->ad_zombiek_paind22);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_zombiek.qc:460
void ad_zombiek_paind22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind22);
	// void() ad_zombiek_paind22 =[ $paind22,  ad_zombiek_paind23 ] {ad_ai_pain(2);};
	game::self ().state (119.0f, G->ad_zombiek_paind23);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:461
void ad_zombiek_paind23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paind23);
	// void() ad_zombiek_paind23 =[ $paind23,  ad_zombiek_painw10 ] {ad_ai_pain(2);};
	game::self ().state (120.0f, G->ad_zombiek_painw10);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:463
void ad_zombiek_painw10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw10);
	// void() ad_zombiek_painw10 =[ $painc10,  ad_zombiek_painw11 ] {};
	game::self ().state (86.0f, G->ad_zombiek_painw11);
}

// ad/ad_mon_zombiek.qc:464
void ad_zombiek_painw11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw11);
	// void() ad_zombiek_painw11 =[ $painc11,  ad_zombiek_painw12 ] {};
	game::self ().state (87.0f, G->ad_zombiek_painw12);
}

// ad/ad_mon_zombiek.qc:465
void ad_zombiek_painw12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw12);
	// void() ad_zombiek_painw12 =[ $painc12,  ad_zombiek_painw13 ] {};
	game::self ().state (88.0f, G->ad_zombiek_painw13);
}

// ad/ad_mon_zombiek.qc:466
void ad_zombiek_painw13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw13);
	// void() ad_zombiek_painw13 =[ $painc13,  ad_zombiek_painw14 ] {};
	game::self ().state (89.0f, G->ad_zombiek_painw14);
}

// ad/ad_mon_zombiek.qc:467
void ad_zombiek_painw14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw14);
	// void() ad_zombiek_painw14 =[ $painc14,  ad_zombiek_painw15 ] {};
	game::self ().state (90.0f, G->ad_zombiek_painw15);
}

// ad/ad_mon_zombiek.qc:468
void ad_zombiek_painw15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw15);
	// void() ad_zombiek_painw15 =[ $painc15,  ad_zombiek_painw16 ] {};
	game::self ().state (91.0f, G->ad_zombiek_painw16);
}

// ad/ad_mon_zombiek.qc:469
void ad_zombiek_painw16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw16);
	// void() ad_zombiek_painw16 =[ $painc16,  ad_zombiek_painw17 ] {};
	game::self ().state (92.0f, G->ad_zombiek_painw17);
}

// ad/ad_mon_zombiek.qc:470
void ad_zombiek_painw17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw17);
	// void() ad_zombiek_painw17 =[ $painc17,  ad_zombiek_painw18 ] {};
	game::self ().state (93.0f, G->ad_zombiek_painw18);
}

// ad/ad_mon_zombiek.qc:471
void ad_zombiek_painw18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw18);
	// void() ad_zombiek_painw18 =[ $painc18,  ad_zombiek_painw19 ] {};
	game::self ().state (94.0f, G->ad_zombiek_painw19);
}

// ad/ad_mon_zombiek.qc:472
void ad_zombiek_painw19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw19);
	// void() ad_zombiek_painw19 =[ $painc19,  ad_zombiek_painw20 ] {ad_monster_footstep(ad_FALSE);};
	self.state (95.0f, G->ad_zombiek_painw20);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_zombiek.qc:473
void ad_zombiek_painw20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw20);
	// void() ad_zombiek_painw20 =[ $painc20,  ad_zombiek_painw21 ] {};
	game::self ().state (96.0f, G->ad_zombiek_painw21);
}

// ad/ad_mon_zombiek.qc:474
void ad_zombiek_painw21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_painw21);
	// void() ad_zombiek_painw21 =[ $painc21,  ad_zombiek_run1 ] {
	self.state (97.0f, G->ad_zombiek_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombiek.qc:483
void ad_zombiek_paine1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine1);
	// void() ad_zombiek_paine1 =[ $paine1,  ad_zombiek_paine2 ] {
	self.state (121.0f, G->ad_zombiek_paine2);
	// self.ad_inpain = 2;
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound (self, 4.0f);
	// ad_ai_pain(8);
	qc::ad_ai_pain (self, 8.0f);
	// };
}

// ad/ad_mon_zombiek.qc:488
void ad_zombiek_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine2);
	// void() ad_zombiek_paine2 =[ $paine2,  ad_zombiek_paine3 ] {ad_ai_pain(4);};
	game::self ().state (122.0f, G->ad_zombiek_paine3);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_zombiek.qc:489
void ad_zombiek_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine3);
	// void() ad_zombiek_paine3 =[ $paine3,  ad_zombiek_paine4 ] {ad_ai_pain(3);};
	game::self ().state (123.0f, G->ad_zombiek_paine4);
	qc::ad_ai_pain (game::self (), 3.0f);
}

// ad/ad_mon_zombiek.qc:490
void ad_zombiek_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine4);
	// void() ad_zombiek_paine4 =[ $paine4,  ad_zombiek_paine5 ] {ad_ai_pain(3);};
	game::self ().state (124.0f, G->ad_zombiek_paine5);
	qc::ad_ai_pain (game::self (), 3.0f);
}

// ad/ad_mon_zombiek.qc:491
void ad_zombiek_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine5);
	// void() ad_zombiek_paine5 =[ $paine5,  ad_zombiek_paine6 ] {ad_ai_pain(3);};
	game::self ().state (125.0f, G->ad_zombiek_paine6);
	qc::ad_ai_pain (game::self (), 3.0f);
}

// ad/ad_mon_zombiek.qc:492
void ad_zombiek_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine6);
	// void() ad_zombiek_paine6 =[ $paine6,  ad_zombiek_paine7 ] {ad_ai_pain(2);};
	game::self ().state (126.0f, G->ad_zombiek_paine7);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:493
void ad_zombiek_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine7);
	// void() ad_zombiek_paine7 =[ $paine7,  ad_zombiek_paine8 ] {ad_ai_pain(2);};
	game::self ().state (127.0f, G->ad_zombiek_paine8);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_zombiek.qc:494
void ad_zombiek_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine8);
	// void() ad_zombiek_paine8 =[ $paine8,  ad_zombiek_paine9 ] {};
	game::self ().state (128.0f, G->ad_zombiek_paine9);
}

// ad/ad_mon_zombiek.qc:495
void ad_zombiek_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine9);
	// void() ad_zombiek_paine9 =[ $paine9,  ad_zombiek_paine10 ] {};
	game::self ().state (129.0f, G->ad_zombiek_paine10);
}

// ad/ad_mon_zombiek.qc:496
void ad_zombiek_paine10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine10);
	// void() ad_zombiek_paine10 =[ $paine10,  ad_zombiek_paine11 ] {self.solid = ad_SOLID_NOT;};
	self.state (130.0f, G->ad_zombiek_paine11);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_zombiek.qc:497
void ad_zombiek_paine11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine11);
	// void() ad_zombiek_paine11 =[ $paine11,  ad_zombiek_paine12 ] {ad_zombiek_sound(5);};
	self.state (131.0f, G->ad_zombiek_paine12);
	qc::ad_zombiek_sound (self, 5.0f);
}

// ad/ad_mon_zombiek.qc:498
void ad_zombiek_paine12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine12);
	// void() ad_zombiek_paine12 =[ $paine12,  ad_zombiek_paine12 ] {ad_zombiek_onground(ad_MONAI_ZOMBIEUPE);};
	self.state (132.0f, G->ad_zombiek_paine12);
	qc::ad_zombiek_onground (self, G->FL_CLIENT_);
}

// ad/ad_mon_zombiek.qc:501
void ad_zombiek_paine13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine13);
	// void() ad_zombiek_paine13 =[ $paine13,  ad_zombiek_paine14 ] {
	self.state (133.0f, G->ad_zombiek_paine14);
	// ad_monster_footstep(ad_TRUE);  // Scrapping feet sound while standing up
	qc::ad_monster_footstep (self, G->TRUE_);
	// };
}

// ad/ad_mon_zombiek.qc:504
void ad_zombiek_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine14);
	// void() ad_zombiek_paine14 =[ $paine14,  ad_zombiek_paine15 ] {};
	game::self ().state (134.0f, G->ad_zombiek_paine15);
}

// ad/ad_mon_zombiek.qc:505
void ad_zombiek_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine15);
	// void() ad_zombiek_paine15 =[ $paine15,  ad_zombiek_paine16 ] {};
	game::self ().state (135.0f, G->ad_zombiek_paine16);
}

// ad/ad_mon_zombiek.qc:506
void ad_zombiek_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine16);
	// void() ad_zombiek_paine16 =[ $paine16,  ad_zombiek_paine17 ] {};
	game::self ().state (136.0f, G->ad_zombiek_paine17);
}

// ad/ad_mon_zombiek.qc:507
void ad_zombiek_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine17);
	// void() ad_zombiek_paine17 =[ $paine18,  ad_zombiek_paine18 ] {};
	game::self ().state (138.0f, G->ad_zombiek_paine18);
}

// ad/ad_mon_zombiek.qc:508
void ad_zombiek_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine18);
	// void() ad_zombiek_paine18 =[ $paine17,  ad_zombiek_paine19 ] {};
	game::self ().state (137.0f, G->ad_zombiek_paine19);
}

// ad/ad_mon_zombiek.qc:509
void ad_zombiek_paine19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine19);
	// void() ad_zombiek_paine19 =[ $paine19,  ad_zombiek_paine20 ] {
	self.state (139.0f, G->ad_zombiek_paine20);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	self.set (&qfields::ad_steptype, G->TRUE_);
	// };
}

// ad/ad_mon_zombiek.qc:514
void ad_zombiek_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine20);
	// void() ad_zombiek_paine20 =[ $paine20,  ad_zombiek_paine21 ] {};
	game::self ().state (140.0f, G->ad_zombiek_paine21);
}

// ad/ad_mon_zombiek.qc:515
void ad_zombiek_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine21);
	// void() ad_zombiek_paine21 =[ $paine21,  ad_zombiek_paine22 ] {};
	game::self ().state (141.0f, G->ad_zombiek_paine22);
}

// ad/ad_mon_zombiek.qc:516
void ad_zombiek_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine22);
	// void() ad_zombiek_paine22 =[ $paine22,  ad_zombiek_paine23 ] {};
	game::self ().state (142.0f, G->ad_zombiek_paine23);
}

// ad/ad_mon_zombiek.qc:517
void ad_zombiek_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine23);
	// void() ad_zombiek_paine23 =[ $paine23,  ad_zombiek_paine24 ] {};
	game::self ().state (143.0f, G->ad_zombiek_paine24);
}

// ad/ad_mon_zombiek.qc:518
void ad_zombiek_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine24);
	// void() ad_zombiek_paine24 =[ $paine24,  ad_zombiek_paine25 ] {};
	game::self ().state (144.0f, G->ad_zombiek_paine25);
}

// ad/ad_mon_zombiek.qc:519
void ad_zombiek_paine25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine25);
	// void() ad_zombiek_paine25 =[ $paine25,  ad_zombiek_paine26 ] {};
	game::self ().state (145.0f, G->ad_zombiek_paine26);
}

// ad/ad_mon_zombiek.qc:520
void ad_zombiek_paine26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine26);
	// void() ad_zombiek_paine26 =[ $paine26,  ad_zombiek_paine27 ] {};
	game::self ().state (146.0f, G->ad_zombiek_paine27);
}

// ad/ad_mon_zombiek.qc:521
void ad_zombiek_paine27 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine27);
	// void() ad_zombiek_paine27 =[ $paine27,  ad_zombiek_paine28 ] {ad_ai_painforward(3);};
	self.state (147.0f, G->ad_zombiek_paine28);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:522
void ad_zombiek_paine28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine28);
	// void() ad_zombiek_paine28 =[ $paine28,  ad_zombiek_paine29 ] {ad_ai_painforward(3);};
	self.state (148.0f, G->ad_zombiek_paine29);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:523
void ad_zombiek_paine29 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine29);
	// void() ad_zombiek_paine29 =[ $paine29,  ad_zombiek_paine30 ] {ad_ai_painforward(3);};
	self.state (149.0f, G->ad_zombiek_paine30);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:524
void ad_zombiek_paine30 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine30);
	// void() ad_zombiek_paine30 =[ $paine30,  ad_zombiek_paine31 ] {ad_ai_painforward(3);};
	self.state (150.0f, G->ad_zombiek_paine31);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_zombiek.qc:525
void ad_zombiek_paine31 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_paine31);
	// void() ad_zombiek_paine31 =[ $paine31,  ad_zombiek_run1 ] {ad_ai_painforward(3);
	self.state (151.0f, G->ad_zombiek_run1);
	qc::ad_ai_painforward (self, 3.0f);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombiek.qc:540
void ad_zombiek_pain (Ent, Ent ad_attacker, float ad_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_pain);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS (G->self, fld::health, 590739);
	QCPP_STOREP (t1, QI (self->max_health));
	// self.ad_attack_elev = ad_targzone(self, ad_attacker);
	self.set (&qfields::ad_attack_elev, qc::ad_targzone (G->self, ad_attacker));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = self->ad_inpain > 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->ad_axhitme == 2.0f);
	}
	if (t0 && QF (t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		self.set (&qfields::ad_axhitme, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed (G->self, ad_attacker);
		// return;
		return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	self.set (&qfields::ad_axhitme, 0.0f);
	// if (ad_take < ad_MONAI_ZOMBIELOW_DAM || self.ad_inpain == 2) return;
	t0 = ad_take < G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = QI (self->ad_inpain == 2.0f);
	}
	if (t0 || QF (t1))
	{
		return;
	}
	// if (ad_take > ad_MONAI_ZOMBIEHGH_DAM) {
	if (ad_take > G->SVC_FOUNDSECRET_)
	{
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown (self);
		// return;
		return;
	}
	// if (self.lefty < time && self.ad_inpain == 1) {
	t0 = self->lefty < G->time;
	if (QI (t0))
	{
		t1 = QI (self->ad_inpain == 1.0f);
	}
	if (t0 && QF (t1))
	{
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown (self);
		// return;
		return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (self->ad_inpain != 0.0f)
	{
		return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	self.set (&qfields::ad_inpain, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	t1 = QCPP_ADDRESS (G->self, fld::lefty, 590791);
	QCPP_STOREP (t1, QI (G->time + 0.5f));
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) ad_zombiek_paina1 ();   // 12 frames (drag foot)
	if (self->lip < 0.25f)
	{
		qc::ad_zombiek_paina1 (self);
		// };
		return;
	}
	// else if (self.lip < 0.5) ad_zombiek_knockdown(); // ON THE GROUND
	if (self->lip < 0.5f)
	{
		qc::ad_zombiek_knockdown (self);
		// };
		return;
	}
	// else if (self.lip <  0.75 && self.ad_attack_elev == ad_TARGET_FRONT)
	t0 = self->lip < 0.75f;
	if (QI (t0))
	{
		t1 = QI (self->ad_attack_elev == G->VR_ATT_DAGGER_);
	}
	if (t0 && QF (t1))
	{
		// ad_zombiek_painb1 ();     // 25 frames (flail arms backwards)
		qc::ad_zombiek_painb1 (self);
		// };
		return;
	}
	// else ad_zombiek_painc1 ();     // 21 frames (fall to knees)
	qc::ad_zombiek_painc1 (self);
	// };
}

// ad/ad_mon_zombiek.qc:600
void ad_zombiek_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_wakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = self->ad_gibbed;
	if (t0 || self->deadflag)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!self->enemy)
	{
		qc::ad_FindTarget ();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove (self, 0.0f, 0.0f);
	if (!QI (t0))
	{
		// self.ad_inpain = 2;    // On ground
		self.set (&qfields::ad_inpain, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		self.set (&qfields::think, self->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(self->count > G->VR_GRENSHOT_KNOCK_MIN_))
		{
			return;
		}
		// self.health = self.ad_gibhealth; // Gib time
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed (G->self, G->self);
		// return;
		return;
	}
	// self.ad_bodyonflr = ad_string_null; // Body is chop proof!
	self.set (&qfields::ad_bodyonflr, G->ad_string_null);
	// self.ad_inpain = 2;    // Animation not finished
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(6);    // Wake up sound
	qc::ad_zombiek_sound (self, 6.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	self.set (&qfields::use, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPD) self.think = ad_zombiek_paind13;
	if (self->ad_zombieflr == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::think, G->ad_zombiek_paind13);
		// };
		return;
	}
	// else self.think = ad_zombiek_paine13;
	self.set (&qfields::think, G->ad_zombiek_paine13);
	// };
}

// ad/ad_mon_zombiek.qc:642
void ad_zombiek_onground (Ent self, float ad_frameno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_onground);
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	self.set (&qfields::health, self->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	self.set (&qfields::ad_inpain, 2.0f);
	// self.count = 0;     // Reset get up tries
	self.set (&qfields::count, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS (self, fld::nextthink, 590898);
		QCPP_STOREP (t1, QI (self->ad_pausetime));
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// if (self.aflag < 1 || self.aflag > 2) {
		t0 = self->aflag < 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->aflag > 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (random() < 0.5) self.aflag = 1;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				self.set (&qfields::aflag, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				self.set (&qfields::aflag, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (self->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPD;
			self.set (&qfields::ad_zombieflr, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.frame = $paind12;
			self.set (&qfields::frame, 109.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			self.set (&qfields::ad_zombieflr, G->FL_CLIENT_);
			// self.frame = $paine12;
			self.set (&qfields::frame, 132.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (self->angles.y < 1.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
			QSETF (self, fld::angles_y, 590935, F (OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		self.set (&qfields::use, self->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		self.set (&qfields::fixangle, G->TRUE_);
		// self.aflag = 0;
		self.set (&qfields::aflag, 0.0f);
		// };
		return;
	}
	// self.ad_zombieflr = ad_frameno;
	self.set (&qfields::ad_zombieflr, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	self.set (&qfields::nextthink, self->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	self.set (&qfields::think, self->ad_th_wakeup);
	// };
}

// ad/ad_mon_zombiek.qc:694
void ad_zombiek_knockdown (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_knockdown);
	float ad_enemy_ang, ad_comp_ang;
	// ad_enemy_ang = ad_targangle(self, self.enemy, 0, ad_FALSE);
	ad_enemy_ang = qc::ad_targangle (self, self->enemy, 0.0f, G->cVR_OffHand);
	// ad_comp_ang = ad_anglemod(ad_enemy_ang + 45); // Shift clockwise (front cone)
	ad_comp_ang = qc::ad_anglemod (ad_enemy_ang + 45.0f);
	// if (ad_comp_ang > 315) {
	if (ad_comp_ang > 315.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 180.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paine1();
		qc::ad_zombiek_paine1 (self);
		// };
		return;
	}
	// else if (ad_comp_ang > 270) {
	if (ad_comp_ang > 270.0f)
	{
		// self.ideal_yaw = ad_comp_ang;
		self.set (&qfields::ideal_yaw, ad_comp_ang);
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1 (self);
		// };
		return;
	}
	// else if (ad_comp_ang > 180) {
	if (ad_comp_ang > 180.0f)
	{
		// self.ideal_yaw = self.angles_y; // Fix for ai_painforward
		self.set (&qfields::ideal_yaw, self->angles.y);
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1 (self);
		// };
		return;
	}
	// else if (ad_comp_ang > 135) {
	if (ad_comp_ang > 135.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang+315);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 315.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1 (self);
		// };
		return;
	}
	// else if (ad_comp_ang > 90) {
	if (ad_comp_ang > 90.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 180.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paine1();
		qc::ad_zombiek_paine1 (self);
		// };
		return;
	}
	// ad_zombiek_paine1();
	qc::ad_zombiek_paine1 (self);
	// };
}

// ad/ad_mon_zombiek.qc:760
void ad_zombiek_sound (Ent self, float ad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_sound);
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE && ad_type < 3) return;
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = ad_type < 3.0f;
	if (t0 && t1)
	{
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (ad_type == 2 && self.ad_idletimer < time) {
	t0 = ad_type == 2.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2)
		if (!(self->lip < 0.200000003f))
		{
			return;
		}
		// sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 3 && self.ad_idletimer < time) {
	t0 = ad_type == 3.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.200000003f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(self->lip > 0.800000012f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 4) {
	if (ad_type == 4.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.25f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			return;
		}
		if (!(self->lip < 0.5f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 5) {
	if (ad_type == 5.0f)
	{
		// sound (self, ad_CHAN_BODY, "zombie/z_fall.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 6) {
	if (ad_type == 6.0f)
	{
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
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
	}
	// };
}

// ad/ad_mon_zombiek.qc:798
void ad_zombiek_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_die);
	// self.health = self.ad_gibhealth; // Force gib
	game::self ().set (&qfields::health, E (G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// };
}

// ad/ad_mon_zombiek.qc:807
void ad_monster_zombiek ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_zombiek);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_zombiek.mdl";  // Zombie Knight
	self.set (&qfields::mdl, qstr::progs_mon_zombiek_mdl);
	// self.ad_headmdl = "progs/h_zombiek.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_zombiek_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// self.ad_gib1mdl = "progs/w_zombiesword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_zombiesword_mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// self.ad_pain_sound = "zombie/z_pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::zombie_z_pain_wav);
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	self.set (&qfields::ad_pain_sound2, qstr::zombie_z_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.ad_sight_sound = "zombie/zk_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::zombie_zk_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.skin = self.ad_exactskin = self.ad_gib1skin = 1;
		self.set (&qfields::ad_gib1skin, 1.0f);
		self.set (&qfields::ad_exactskin, 1.0f);
		self.set (&qfields::skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.health = 60;     // Basic health (cannot override)
	self.set (&qfields::health, 60.0f);
	// self.ad_gibhealth = -60;    // Gib value, not used
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	self.set (&qfields::ad_pain_flinch, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small leg
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;  // Clubfoot
	self.set (&qfields::ad_altsteptype, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;    // Always go into pain (health reset)
	self.set (&qfields::ad_pain_timeout, -5.0f);
	// self.ad_inpain = 0;     // Zombie starts with no pain lock
	self.set (&qfields::ad_inpain, 0.0f);
	// self.count = 0;      // Reset get up timer
	self.set (&qfields::count, 0.0f);
	// self.ad_deathstring = " was cornered by a Zombie Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_cornered_by_a_zombie_knight);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '150 0 200';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (150.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPZKNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 591265, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPZKFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 591271, G->ad_SPEED_ROCSTEERDIS);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_ZombiekCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_ZombiekCheckAttack);
	// self.ad_th_stand = ad_zombiek_stand1;
	self.set (&qfields::ad_th_stand, G->ad_zombiek_stand1);
	// self.ad_th_walk = ad_zombiek_walk1;
	self.set (&qfields::ad_th_walk, G->ad_zombiek_walk1);
	// self.ad_th_run = ad_zombiek_run1;
	self.set (&qfields::ad_th_run, G->ad_zombiek_run1);
	// self.ad_th_melee = ad_zombiek_melee;  // two melee attacks (stationary)
	self.set (&qfields::ad_th_melee, G->ad_zombiek_melee);
	// self.ad_th_jump = ad_zombiek_jump1;  // Leap attack
	self.set (&qfields::ad_th_jump, G->ad_zombiek_jump1);
	// self.ad_th_jumpexit = ad_zombiek_jump9; // Exit animation for jump
	self.set (&qfields::ad_th_jumpexit, G->ad_zombiek_jump9);
	// self.ad_th_pain = ad_zombiek_pain;
	self.set (&qfields::ad_th_pain, G->ad_zombiek_pain);
	// self.ad_th_die = ad_zombiek_die;
	self.set (&qfields::ad_th_die, G->ad_zombiek_die);
	// self.ad_th_wakeup = ad_zombiek_wakeup; // Get off floor
	self.set (&qfields::ad_th_wakeup, G->ad_zombiek_wakeup);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (self->angles.y < 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 591307, F (OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (self->angles.y > 360.0f)
	{
		QSETF (G->self, fld::angles_y, 591312, 360.0f);
	}
	// self.ad_classtype = ad_CT_MONZOMBIEK;
	self.set (&qfields::ad_classtype, G->ad_CT_MONZOMBIEK);
	// self.ad_classgroup = ad_CG_ZOMBIE;  // One big happy zombie family!
	self.set (&qfields::ad_classgroup, G->ad_CG_ZOMBIE);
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
void ad_zombiek_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB1 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB2 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB3 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB4 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB5 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB6 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB7 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB8 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB9 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB10 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB11 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB12 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB13 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB14 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB15 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB16 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB17 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB18 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB19 ();
	QCPP_DONEG ();
}
void ad_zombiek_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standB20 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC1 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC2 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC3 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC4 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC5 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC6 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC7 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC8 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC9 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC10 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC11 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC12 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC13 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC14 ();
	QCPP_DONEG ();
}
void ad_zombiek_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standC15 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD1 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD2 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD3 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD4 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD5 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD6 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD7 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD8 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD9 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD10 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD11 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD12 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD13 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD14 ();
	QCPP_DONEG ();
}
void ad_zombiek_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standD15 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE1 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE2 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE3 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE4 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE5 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE6 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE7 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE8 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE9 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE10 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE11 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE12 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE13 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE14 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE15 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE16 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE17 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE18 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE19 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE20 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE21 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE22 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE23 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE24 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE25 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE26 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE27 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE28 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE29 ();
	QCPP_DONEG ();
}
void ad_zombiek_standE30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_standE30 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand1 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand2 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand3 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand4 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand5 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand6 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand7 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand8 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand9 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand10 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand11 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand12 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand13 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand14 ();
	QCPP_DONEG ();
}
void ad_zombiek_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_stand15 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk1 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk2 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk3 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk4 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk5 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk6 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk7 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk8 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk9 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk10 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk11 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk12 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk13 ();
	QCPP_DONEG ();
}
void ad_zombiek_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_walk14 ();
	QCPP_DONEG ();
}
void ad_zombiek_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run1 ();
	QCPP_DONEG ();
}
void ad_zombiek_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run2 ();
	QCPP_DONEG ();
}
void ad_zombiek_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run3 ();
	QCPP_DONEG ();
}
void ad_zombiek_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run4 ();
	QCPP_DONEG ();
}
void ad_zombiek_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run5 ();
	QCPP_DONEG ();
}
void ad_zombiek_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run6 ();
	QCPP_DONEG ();
}
void ad_zombiek_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run7 ();
	QCPP_DONEG ();
}
void ad_zombiek_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run8 ();
	QCPP_DONEG ();
}
void ad_zombiek_run9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run9 ();
	QCPP_DONEG ();
}
void ad_zombiek_run10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run10 ();
	QCPP_DONEG ();
}
void ad_zombiek_run11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_run11 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb8 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb9 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb10 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb11 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb12 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb13 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb14 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb15 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb16 ();
	QCPP_DONEG ();
}
void ad_zombiek_attb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attb17 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc4 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc5 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_attc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc7 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc8 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc9 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc10 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc11 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc12 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc13 ();
	QCPP_DONEG ();
}
void ad_zombiek_attc14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_attc14 ();
	QCPP_DONEG ();
}
void ad_zombiek_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_melee (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_JumpTouch ();
	QCPP_DONEG ();
}
void ad_zombiek_jump1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump2 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump3 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump4 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump5 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump7 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump8 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump9 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump10 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump11 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump12 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_jump13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump13 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump14 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump15 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump16 ();
	QCPP_DONEG ();
}
void ad_zombiek_jump18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_jump18 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina2 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina3 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina4 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina5 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina7 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina8 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina9 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina10 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina11 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paina12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paina12 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb2 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb3 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb4 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb5 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb6 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb7 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb8 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb9 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb10 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb11 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb12 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb13 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb14 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb15 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb16 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb17 ();
	QCPP_DONEG ();
}
void ad_zombiek_painb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb18 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb19 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb20 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb21 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb22 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb23 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb24 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painb25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painb25 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc2 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc3 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc4 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc5 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc7 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc8 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc9 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc10 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc11 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc12 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc13 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc14 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc15 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc16 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc17 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc18 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc19 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painc20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc20 ();
	QCPP_DONEG ();
}
void ad_zombiek_painc21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painc21 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind2 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind3 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind4 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind5 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind6 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind7 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind8 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind9 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind10 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind11 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind12 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind13 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind14 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind15 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind16 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind17 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paind18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind18 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind19 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind20 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind21 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind22 ();
	QCPP_DONEG ();
}
void ad_zombiek_paind23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paind23 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw10 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw11 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw12 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw13 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw14 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw15 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw16 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw17 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw18 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw19 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_painw20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw20 ();
	QCPP_DONEG ();
}
void ad_zombiek_painw21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_painw21 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine1 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine2 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine3 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine4 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine5 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine6 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine7 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine8 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine9 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine10 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine11 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine12 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine13 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine14 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine15 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine16 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine17 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine18 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine19 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine20 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine21 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine22 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine23 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine24 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine25 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine26 ();
	QCPP_DONEG ();
}
void ad_zombiek_paine27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine27 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine28 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine29 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine30 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_paine31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_paine31 (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_zombiek_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_wakeup ();
	QCPP_DONEG ();
}
void ad_zombiek_onground ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_onground (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombiek_knockdown ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_knockdown (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombiek_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_die ();
	QCPP_DONEG ();
}
void ad_monster_zombiek ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_zombiek ();
	QCPP_DONEG ();
}
} // namespace qct
