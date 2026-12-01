// ad_mon_dcrossbow.cpp -- the game code of QuakeC's ad/ad_mon_dcrossbow.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dcrossbow.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_track = 3412;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADKnightBoltSpeed = 13204;
constexpr int ad_dcrossbow_standA1 = 13205;
constexpr int ad_dcrossbow_standA2 = 13206;
constexpr int ad_dcrossbow_standA3 = 13207;
constexpr int ad_dcrossbow_standA4 = 13208;
constexpr int ad_dcrossbow_standA5 = 13209;
constexpr int ad_dcrossbow_standA6 = 13210;
constexpr int ad_dcrossbow_standA7 = 13211;
constexpr int ad_dcrossbow_standA8 = 13212;
constexpr int ad_dcrossbow_standA9 = 13213;
constexpr int ad_dcrossbow_standA10 = 13214;
constexpr int ad_dcrossbow_standA11 = 13215;
constexpr int ad_dcrossbow_standA12 = 13216;
constexpr int ad_dcrossbow_standA13 = 13217;
constexpr int ad_dcrossbow_standA14 = 13218;
constexpr int ad_dcrossbow_standA15 = 13219;
constexpr int ad_dcrossbow_standA16 = 13220;
constexpr int ad_dcrossbow_standA17 = 13221;
constexpr int ad_dcrossbow_standA18 = 13222;
constexpr int ad_dcrossbow_standA19 = 13223;
constexpr int ad_dcrossbow_standA20 = 13224;
constexpr int ad_dcrossbow_standA21 = 13225;
constexpr int ad_dcrossbow_standA22 = 13226;
constexpr int ad_dcrossbow_standB1 = 13227;
constexpr int ad_dcrossbow_standB2 = 13228;
constexpr int ad_dcrossbow_standB3 = 13229;
constexpr int ad_dcrossbow_standB4 = 13230;
constexpr int ad_dcrossbow_standB5 = 13231;
constexpr int ad_dcrossbow_standB6 = 13232;
constexpr int ad_dcrossbow_standB7 = 13233;
constexpr int ad_dcrossbow_standB8 = 13234;
constexpr int ad_dcrossbow_standB9 = 13235;
constexpr int ad_dcrossbow_standB10 = 13236;
constexpr int ad_dcrossbow_standB11 = 13237;
constexpr int ad_dcrossbow_standB12 = 13238;
constexpr int ad_dcrossbow_standB13 = 13239;
constexpr int ad_dcrossbow_standB14 = 13240;
constexpr int ad_dcrossbow_standB15 = 13241;
constexpr int ad_dcrossbow_standB16 = 13242;
constexpr int ad_dcrossbow_standB17 = 13243;
constexpr int ad_dcrossbow_standB18 = 13244;
constexpr int ad_dcrossbow_standB19 = 13245;
constexpr int ad_dcrossbow_standB20 = 13246;
constexpr int ad_dcrossbow_standC1 = 13247;
constexpr int ad_dcrossbow_standC2 = 13248;
constexpr int ad_dcrossbow_standC3 = 13249;
constexpr int ad_dcrossbow_standC4 = 13250;
constexpr int ad_dcrossbow_standC5 = 13251;
constexpr int ad_dcrossbow_standC6 = 13252;
constexpr int ad_dcrossbow_standC7 = 13253;
constexpr int ad_dcrossbow_standC8 = 13254;
constexpr int ad_dcrossbow_standC9 = 13255;
constexpr int ad_dcrossbow_standC10 = 13256;
constexpr int ad_dcrossbow_standC11 = 13257;
constexpr int ad_dcrossbow_standC12 = 13258;
constexpr int ad_dcrossbow_standC13 = 13259;
constexpr int ad_dcrossbow_standC14 = 13260;
constexpr int ad_dcrossbow_standC15 = 13261;
constexpr int ad_dcrossbow_standC16 = 13262;
constexpr int ad_dcrossbow_standC17 = 13263;
constexpr int ad_dcrossbow_standC18 = 13264;
constexpr int ad_dcrossbow_standC19 = 13265;
constexpr int ad_dcrossbow_standD1 = 13266;
constexpr int ad_dcrossbow_standD2 = 13267;
constexpr int ad_dcrossbow_standD3 = 13268;
constexpr int ad_dcrossbow_standD4 = 13269;
constexpr int ad_dcrossbow_standD5 = 13270;
constexpr int ad_dcrossbow_standD6 = 13271;
constexpr int ad_dcrossbow_standD7 = 13272;
constexpr int ad_dcrossbow_standD8 = 13273;
constexpr int ad_dcrossbow_standD9 = 13274;
constexpr int ad_dcrossbow_standD10 = 13275;
constexpr int ad_dcrossbow_standD11 = 13276;
constexpr int ad_dcrossbow_standD12 = 13277;
constexpr int ad_dcrossbow_standD13 = 13278;
constexpr int ad_dcrossbow_standD14 = 13279;
constexpr int ad_dcrossbow_standD15 = 13280;
constexpr int ad_dcrossbow_standD16 = 13281;
constexpr int ad_dcrossbow_standD17 = 13282;
constexpr int ad_dcrossbow_standD18 = 13283;
constexpr int ad_dcrossbow_standD19 = 13284;
constexpr int ad_dcrossbow_standD20 = 13285;
constexpr int ad_dcrossbow_standD21 = 13286;
constexpr int ad_dcrossbow_standD22 = 13287;
constexpr int ad_dcrossbow_standD23 = 13288;
constexpr int ad_dcrossbow_standD24 = 13289;
constexpr int ad_dcrossbow_standD25 = 13290;
constexpr int ad_dcrossbow_standD26 = 13291;
constexpr int ad_dcrossbow_standD27 = 13292;
constexpr int ad_dcrossbow_standD28 = 13293;
constexpr int ad_dcrossbow_standD29 = 13294;
constexpr int ad_dcrossbow_standD30 = 13295;
constexpr int ad_dcrossbow_standE1 = 13296;
constexpr int ad_dcrossbow_standE2 = 13297;
constexpr int ad_dcrossbow_standE3 = 13298;
constexpr int ad_dcrossbow_standE4 = 13299;
constexpr int ad_dcrossbow_standE5 = 13300;
constexpr int ad_dcrossbow_standE6 = 13301;
constexpr int ad_dcrossbow_standE7 = 13302;
constexpr int ad_dcrossbow_standE8 = 13303;
constexpr int ad_dcrossbow_standE9 = 13304;
constexpr int ad_dcrossbow_standE10 = 13305;
constexpr int ad_dcrossbow_standE11 = 13306;
constexpr int ad_dcrossbow_standE12 = 13307;
constexpr int ad_dcrossbow_standE13 = 13308;
constexpr int ad_dcrossbow_standE14 = 13309;
constexpr int ad_dcrossbow_standE15 = 13310;
constexpr int ad_dcrossbow_standE16 = 13311;
constexpr int ad_dcrossbow_standE17 = 13312;
constexpr int ad_dcrossbow_standE18 = 13313;
constexpr int ad_dcrossbow_standE19 = 13314;
constexpr int ad_dcrossbow_standE20 = 13315;
constexpr int ad_dcrossbow_standE21 = 13316;
constexpr int ad_dcrossbow_standF1 = 13317;
constexpr int ad_dcrossbow_standF2 = 13318;
constexpr int ad_dcrossbow_standF3 = 13319;
constexpr int ad_dcrossbow_standF4 = 13320;
constexpr int ad_dcrossbow_standF5 = 13321;
constexpr int ad_dcrossbow_standF6 = 13322;
constexpr int ad_dcrossbow_standF7 = 13323;
constexpr int ad_dcrossbow_standF8 = 13324;
constexpr int ad_dcrossbow_standF9 = 13325;
constexpr int ad_dcrossbow_standF10 = 13326;
constexpr int ad_dcrossbow_standF11 = 13327;
constexpr int ad_dcrossbow_stand1 = 13328;
constexpr int ad_dcrossbow_stand2 = 13329;
constexpr int ad_dcrossbow_stand3 = 13330;
constexpr int ad_dcrossbow_stand4 = 13331;
constexpr int ad_dcrossbow_stand5 = 13332;
constexpr int ad_dcrossbow_stand6 = 13333;
constexpr int ad_dcrossbow_stand7 = 13334;
constexpr int ad_dcrossbow_stand8 = 13335;
constexpr int ad_dcrossbow_stand9 = 13336;
constexpr int ad_dcrossbow_stand10 = 13337;
constexpr int ad_dcrossbow_walk1 = 13338;
constexpr int ad_dcrossbow_walk2 = 13339;
constexpr int ad_dcrossbow_walk3 = 13340;
constexpr int ad_dcrossbow_walk4 = 13341;
constexpr int ad_dcrossbow_walk5 = 13342;
constexpr int ad_dcrossbow_walk6 = 13343;
constexpr int ad_dcrossbow_walk7 = 13344;
constexpr int ad_dcrossbow_walk8 = 13345;
constexpr int ad_dcrossbow_walk9 = 13346;
constexpr int ad_dcrossbow_walk10 = 13347;
constexpr int ad_dcrossbow_walk11 = 13348;
constexpr int ad_dcrossbow_walk12 = 13349;
constexpr int ad_dcrossbow_walk13 = 13350;
constexpr int ad_dcrossbow_walk14 = 13351;
constexpr int ad_dcrossbow_run1 = 13352;
constexpr int ad_dcrossbow_run2 = 13353;
constexpr int ad_dcrossbow_run3 = 13354;
constexpr int ad_dcrossbow_run4 = 13355;
constexpr int ad_dcrossbow_run5 = 13356;
constexpr int ad_dcrossbow_run6 = 13357;
constexpr int ad_dcrossbow_stop1 = 13358;
constexpr int ad_dcrossbow_stop2 = 13359;
constexpr int ad_dcrossbow_stop3 = 13360;
constexpr int ad_dcrossbow_stop4 = 13361;
constexpr int ad_dcrossbow_stop5 = 13362;
constexpr int ad_dcrossbow_stop6 = 13363;
constexpr int ad_dcrossbow_stop7 = 13364;
constexpr int ad_dcrossbow_shot = 13365;
constexpr int ad_dcrossbow_fire1 = 13366;
constexpr int ad_dcrossbow_fire2 = 13367;
constexpr int ad_dcrossbow_fire3 = 13368;
constexpr int ad_dcrossbow_fire5 = 13369;
constexpr int ad_dcrossbow_fire7 = 13370;
constexpr int ad_dcrossbow_fire9 = 13371;
constexpr int ad_dcrossbow_fire11 = 13372;
constexpr int ad_dcrossbow_fire12 = 13373;
constexpr int ad_dcrossbow_fire13 = 13374;
constexpr int ad_dcrossbow_fire14 = 13375;
constexpr int ad_dcrossbow_fire15 = 13376;
constexpr int ad_dcrossbow_fire16 = 13377;
constexpr int ad_dcrossbow_fire18 = 13378;
constexpr int ad_dcrossbow_fire20 = 13379;
constexpr int ad_dcrossbow_fire22 = 13380;
constexpr int ad_dcrossbow_fire24 = 13381;
constexpr int ad_dcrossbow_fire26 = 13382;
constexpr int ad_dcrossbow_fire28 = 13383;
constexpr int ad_dcrossbow_fire30 = 13384;
constexpr int ad_dcrossbow_checkattack = 13385;
constexpr int ad_dcrossbow_slide1 = 13386;
constexpr int ad_dcrossbow_slide2 = 13387;
constexpr int ad_dcrossbow_slide3 = 13388;
constexpr int ad_dcrossbow_slide4 = 13389;
constexpr int ad_dcrossbow_slide5 = 13390;
constexpr int ad_dcrossbow_slide6 = 13391;
constexpr int ad_dcrossbow_slide7 = 13392;
constexpr int ad_dcrossbow_slide8 = 13393;
constexpr int ad_dcrossbow_slideup1 = 13394;
constexpr int ad_dcrossbow_slideup2 = 13395;
constexpr int ad_dcrossbow_slideup3 = 13396;
constexpr int ad_dcrossbow_slideup4 = 13397;
constexpr int ad_dcrossbow_slideup5 = 13398;
constexpr int ad_dcrossbow_slideup6 = 13399;
constexpr int ad_dcrossbow_slideup7 = 13400;
constexpr int ad_dcrossbow_checkslide = 13401;
constexpr int ad_dcrossbow_hold1 = 13402;
constexpr int ad_dcrossbow_hold2 = 13403;
constexpr int ad_dcrossbow_hold3 = 13404;
constexpr int ad_dcrossbow_hold4 = 13405;
constexpr int ad_dcrossbow_hold5 = 13406;
constexpr int ad_dcrossbow_hold6 = 13407;
constexpr int ad_dcrossbow_ready1 = 13408;
constexpr int ad_dcrossbow_ready2 = 13409;
constexpr int ad_dcrossbow_ready3 = 13410;
constexpr int ad_dcrossbow_ready4 = 13411;
constexpr int ad_dcrossbow_ready5 = 13412;
constexpr int ad_dcrossbow_ready6 = 13413;
constexpr int ad_dcrossbow_ready7 = 13414;
constexpr int ad_dcrossbow_slice1 = 13415;
constexpr int ad_dcrossbow_slice2 = 13416;
constexpr int ad_dcrossbow_slice3 = 13417;
constexpr int ad_dcrossbow_slice4 = 13418;
constexpr int ad_dcrossbow_slice5 = 13419;
constexpr int ad_dcrossbow_slice6 = 13420;
constexpr int ad_dcrossbow_slice7 = 13421;
constexpr int ad_dcrossbow_slice8 = 13422;
constexpr int ad_dcrossbow_slice9 = 13423;
constexpr int ad_dcrossbow_slice10 = 13424;
constexpr int ad_dcrossbow_slice11 = 13425;
constexpr int ad_dcrossbow_smash1 = 13426;
constexpr int ad_dcrossbow_smash2 = 13427;
constexpr int ad_dcrossbow_smash3 = 13428;
constexpr int ad_dcrossbow_smash4 = 13429;
constexpr int ad_dcrossbow_smash5 = 13430;
constexpr int ad_dcrossbow_smash6 = 13431;
constexpr int ad_dcrossbow_smash7 = 13432;
constexpr int ad_dcrossbow_smash8 = 13433;
constexpr int ad_dcrossbow_smash9 = 13434;
constexpr int ad_dcrossbow_smash10 = 13435;
constexpr int ad_dcrossbow_smash11 = 13436;
constexpr int ad_dcrossbow_melee = 13437;
constexpr int ad_dcrossbow_checkmelee = 13438;
constexpr int ad_dcrossbow_painA1 = 13439;
constexpr int ad_dcrossbow_painA2 = 13440;
constexpr int ad_dcrossbow_painA3 = 13441;
constexpr int ad_dcrossbow_painA4 = 13442;
constexpr int ad_dcrossbow_painA5 = 13443;
constexpr int ad_dcrossbow_painD1 = 13444;
constexpr int ad_dcrossbow_painD2 = 13445;
constexpr int ad_dcrossbow_painD3 = 13446;
constexpr int ad_dcrossbow_painD4 = 13447;
constexpr int ad_dcrossbow_painD5 = 13448;
constexpr int ad_dcrossbow_painD6 = 13449;
constexpr int ad_dcrossbow_painD7 = 13450;
constexpr int ad_dcrossbow_painD8 = 13451;
constexpr int ad_dcrossbow_painD9 = 13452;
constexpr int ad_dcrossbow_painD10 = 13453;
constexpr int ad_dcrossbow_painD11 = 13454;
constexpr int ad_dcrossbow_pain = 13455;
constexpr int ad_dcrossbow_die1 = 13456;
constexpr int ad_dcrossbow_die2 = 13457;
constexpr int ad_dcrossbow_die3 = 13458;
constexpr int ad_dcrossbow_die4 = 13459;
constexpr int ad_dcrossbow_die5 = 13460;
constexpr int ad_dcrossbow_die6 = 13461;
constexpr int ad_dcrossbow_die7 = 13462;
constexpr int ad_dcrossbow_die8 = 13463;
constexpr int ad_dcrossbow_die9 = 13464;
constexpr int ad_dcrossbow_die10 = 13465;
constexpr int ad_dcrossbow_die11 = 13466;
constexpr int ad_dcrossbow_dieb1 = 13467;
constexpr int ad_dcrossbow_dieb2 = 13468;
constexpr int ad_dcrossbow_dieb3 = 13469;
constexpr int ad_dcrossbow_dieb4 = 13470;
constexpr int ad_dcrossbow_dieb5 = 13471;
constexpr int ad_dcrossbow_dieb6 = 13472;
constexpr int ad_dcrossbow_dieb7 = 13473;
constexpr int ad_dcrossbow_dieb8 = 13474;
constexpr int ad_dcrossbow_dieb9 = 13475;
constexpr int ad_dcrossbow_dieb10 = 13476;
constexpr int ad_dcrossbow_dieb11 = 13477;
constexpr int ad_dcrossbow_dieb12 = 13478;
constexpr int ad_dcrossbow_dieb13 = 13479;
constexpr int ad_dcrossbow_dieb14 = 13480;
constexpr int ad_dcrossbow_dieb15 = 13481;
constexpr int ad_dcrossbow_dieb16 = 13482;
constexpr int ad_dcrossbow_dieb17 = 13483;
constexpr int ad_dcrossbow_dieb18 = 13484;
constexpr int ad_dcrossbow_dieb19 = 13485;
constexpr int ad_dcrossbow_dieb20 = 13486;
constexpr int ad_dcrossbow_die = 13487;
constexpr int ad_dcrossbow_crossbow_sound = 13488;
constexpr int ad_monster_dcrossbow = 13489;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dcross_idle_wav {68894}; // "dknight/dcross_idle.wav"
constexpr game::StrImm dknight_dcross_idlecom_wav {68895}; // "dknight/dcross_idlecom.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dcrossbow_mdl {68892}; // "progs/h_dcrossbow.mdl"
constexpr game::StrImm progs_mon_dcrossbow_mdl {68891}; // "progs/mon_dcrossbow.mdl"
constexpr game::StrImm progs_w_dcrossbow_mdl {68893}; // "progs/w_dcrossbow.mdl"
constexpr game::StrImm was_skewered_by_a_crossbow_knight {68902}; // " was skewered by a Crossbow Knight\n"
constexpr game::StrImm weapons_bolt_hit1_wav {67636}; // "weapons/bolt_hit1.wav"
constexpr game::StrImm weapons_bolt_hit2_wav {67642}; // "weapons/bolt_hit2.wav"
constexpr game::StrImm weapons_bolt_hit3_wav {67643}; // "weapons/bolt_hit3.wav"
constexpr game::StrImm weapons_bolt_hit4_wav {67637}; // "weapons/bolt_hit4.wav"
constexpr game::StrImm weapons_crossbow_fire_wav {68889}; // "weapons/crossbow_fire.wav"
constexpr game::StrImm weapons_crossbow_hit1_wav {68896}; // "weapons/crossbow_hit1.wav"
constexpr game::StrImm weapons_crossbow_rdy_wav {68897}; // "weapons/crossbow_rdy.wav"
constexpr game::StrImm weapons_crossbow_swipe_wav {68890}; // "weapons/crossbow_swipe.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dcrossbow.qc:96
float VR_ADKnightBoltSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADKnightBoltSpeed);
	float t0;
	// return (ad_SPEED_DCROSS + (ad_skill*ad_SPEED_BOLTSKILL)) * cvar_hget(cvarh_vr_adknight_bolt_scale);
	t0 = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_adknight_bolt_scale);
	return t0;
}

// ad/ad_mon_dcrossbow.qc:104
void ad_dcrossbow_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA1);
	// void() ad_dcrossbow_standA1 =[ $standA1, ad_dcrossbow_standA2 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_dcrossbow_standA2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:105
void ad_dcrossbow_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA2);
	// void() ad_dcrossbow_standA2 =[ $standA2, ad_dcrossbow_standA3 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_dcrossbow_standA3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:106
void ad_dcrossbow_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA3);
	// void() ad_dcrossbow_standA3 =[ $standA3, ad_dcrossbow_standA4 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_dcrossbow_standA4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:107
void ad_dcrossbow_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA4);
	// void() ad_dcrossbow_standA4 =[ $standA4, ad_dcrossbow_standA5 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_dcrossbow_standA5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:108
void ad_dcrossbow_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA5);
	// void() ad_dcrossbow_standA5 =[ $standA5, ad_dcrossbow_standA6 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_dcrossbow_standA6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:109
void ad_dcrossbow_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA6);
	// void() ad_dcrossbow_standA6 =[ $standA6, ad_dcrossbow_standA7 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_dcrossbow_standA7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:110
void ad_dcrossbow_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA7);
	// void() ad_dcrossbow_standA7 =[ $standA7, ad_dcrossbow_standA8 ] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_dcrossbow_standA8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:111
void ad_dcrossbow_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA8);
	// void() ad_dcrossbow_standA8 =[ $standA8, ad_dcrossbow_standA9 ] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_dcrossbow_standA9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:112
void ad_dcrossbow_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA9);
	// void() ad_dcrossbow_standA9 =[ $standA9, ad_dcrossbow_standA10 ] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_dcrossbow_standA10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:113
void ad_dcrossbow_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA10);
	// void() ad_dcrossbow_standA10 =[ $standA10, ad_dcrossbow_standA11 ] {ad_ai_stand();};
	game::self ().state (19.0f, G->ad_dcrossbow_standA11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:114
void ad_dcrossbow_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA11);
	// void() ad_dcrossbow_standA11 =[ $standA11, ad_dcrossbow_standA12 ] {ad_ai_stand();};
	game::self ().state (20.0f, G->ad_dcrossbow_standA12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:115
void ad_dcrossbow_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA12);
	// void() ad_dcrossbow_standA12 =[ $standA12, ad_dcrossbow_standA13 ] {ad_ai_stand();};
	game::self ().state (21.0f, G->ad_dcrossbow_standA13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:116
void ad_dcrossbow_standA13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA13);
	// void() ad_dcrossbow_standA13 =[ $standA13, ad_dcrossbow_standA14 ] {ad_ai_stand();};
	game::self ().state (22.0f, G->ad_dcrossbow_standA14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:117
void ad_dcrossbow_standA14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA14);
	// void() ad_dcrossbow_standA14 =[ $standA14, ad_dcrossbow_standA15 ] {ad_ai_stand();};
	game::self ().state (23.0f, G->ad_dcrossbow_standA15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:118
void ad_dcrossbow_standA15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA15);
	// void() ad_dcrossbow_standA15 =[ $standA15, ad_dcrossbow_standA16 ] {ad_ai_stand();};
	game::self ().state (24.0f, G->ad_dcrossbow_standA16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:119
void ad_dcrossbow_standA16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA16);
	// void() ad_dcrossbow_standA16 =[ $standA16, ad_dcrossbow_standA17 ] {ad_ai_stand();};
	game::self ().state (25.0f, G->ad_dcrossbow_standA17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:120
void ad_dcrossbow_standA17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA17);
	// void() ad_dcrossbow_standA17 =[ $standA17, ad_dcrossbow_standA18 ] {ad_ai_stand();};
	game::self ().state (26.0f, G->ad_dcrossbow_standA18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:121
void ad_dcrossbow_standA18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA18);
	// void() ad_dcrossbow_standA18 =[ $standA18, ad_dcrossbow_standA19 ] {ad_ai_stand();};
	game::self ().state (27.0f, G->ad_dcrossbow_standA19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:122
void ad_dcrossbow_standA19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA19);
	// void() ad_dcrossbow_standA19 =[ $standA19, ad_dcrossbow_standA20 ] {ad_ai_stand();};
	game::self ().state (28.0f, G->ad_dcrossbow_standA20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:123
void ad_dcrossbow_standA20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA20);
	// void() ad_dcrossbow_standA20 =[ $standA20, ad_dcrossbow_standA21 ] {ad_ai_stand();};
	game::self ().state (29.0f, G->ad_dcrossbow_standA21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:124
void ad_dcrossbow_standA21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA21);
	// void() ad_dcrossbow_standA21 =[ $standA21, ad_dcrossbow_standA22 ] {ad_ai_stand();};
	game::self ().state (30.0f, G->ad_dcrossbow_standA22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:125
void ad_dcrossbow_standA22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standA22);
	// void() ad_dcrossbow_standA22 =[ $standA22, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (31.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:128
void ad_dcrossbow_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB1);
	// void() ad_dcrossbow_standB1 =[ $standB1, ad_dcrossbow_standB2 ] {ad_ai_stand();};
	game::self ().state (32.0f, G->ad_dcrossbow_standB2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:129
void ad_dcrossbow_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB2);
	// void() ad_dcrossbow_standB2 =[ $standB2, ad_dcrossbow_standB3 ] {ad_ai_stand();};
	game::self ().state (33.0f, G->ad_dcrossbow_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:130
void ad_dcrossbow_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB3);
	// void() ad_dcrossbow_standB3 =[ $standB3, ad_dcrossbow_standB4 ] {ad_ai_stand();};
	game::self ().state (34.0f, G->ad_dcrossbow_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:131
void ad_dcrossbow_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB4);
	// void() ad_dcrossbow_standB4 =[ $standB4, ad_dcrossbow_standB5 ] {ad_ai_stand();};
	game::self ().state (35.0f, G->ad_dcrossbow_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:132
void ad_dcrossbow_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB5);
	// void() ad_dcrossbow_standB5 =[ $standB5, ad_dcrossbow_standB6 ] {ad_ai_stand();};
	game::self ().state (36.0f, G->ad_dcrossbow_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:133
void ad_dcrossbow_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB6);
	// void() ad_dcrossbow_standB6 =[ $standB6, ad_dcrossbow_standB7 ] {ad_ai_stand();};
	game::self ().state (37.0f, G->ad_dcrossbow_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:134
void ad_dcrossbow_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB7);
	// void() ad_dcrossbow_standB7 =[ $standB7, ad_dcrossbow_standB8 ] {ad_ai_stand();};
	game::self ().state (38.0f, G->ad_dcrossbow_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:135
void ad_dcrossbow_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB8);
	// void() ad_dcrossbow_standB8 =[ $standB8, ad_dcrossbow_standB9 ] {ad_ai_stand();};
	game::self ().state (39.0f, G->ad_dcrossbow_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:136
void ad_dcrossbow_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB9);
	// void() ad_dcrossbow_standB9 =[ $standB9, ad_dcrossbow_standB10 ] {ad_ai_stand();};
	game::self ().state (40.0f, G->ad_dcrossbow_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:137
void ad_dcrossbow_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB10);
	// void() ad_dcrossbow_standB10 =[ $standB10, ad_dcrossbow_standB11 ] {ad_ai_stand();};
	game::self ().state (41.0f, G->ad_dcrossbow_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:138
void ad_dcrossbow_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB11);
	// void() ad_dcrossbow_standB11 =[ $standB11, ad_dcrossbow_standB12 ] {ad_ai_stand();};
	game::self ().state (42.0f, G->ad_dcrossbow_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:139
void ad_dcrossbow_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB12);
	// void() ad_dcrossbow_standB12 =[ $standB12, ad_dcrossbow_standB13 ] {ad_ai_stand();};
	game::self ().state (43.0f, G->ad_dcrossbow_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:140
void ad_dcrossbow_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB13);
	// void() ad_dcrossbow_standB13 =[ $standB13, ad_dcrossbow_standB14 ] {ad_ai_stand();};
	game::self ().state (44.0f, G->ad_dcrossbow_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:141
void ad_dcrossbow_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB14);
	// void() ad_dcrossbow_standB14 =[ $standB14, ad_dcrossbow_standB15 ] {ad_ai_stand();};
	game::self ().state (45.0f, G->ad_dcrossbow_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:142
void ad_dcrossbow_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB15);
	// void() ad_dcrossbow_standB15 =[ $standB15, ad_dcrossbow_standB16 ] {ad_ai_stand();};
	game::self ().state (46.0f, G->ad_dcrossbow_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:143
void ad_dcrossbow_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB16);
	// void() ad_dcrossbow_standB16 =[ $standB16, ad_dcrossbow_standB17 ] {ad_ai_stand();};
	game::self ().state (47.0f, G->ad_dcrossbow_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:144
void ad_dcrossbow_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB17);
	// void() ad_dcrossbow_standB17 =[ $standB17, ad_dcrossbow_standB18 ] {ad_ai_stand();};
	game::self ().state (48.0f, G->ad_dcrossbow_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:145
void ad_dcrossbow_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB18);
	// void() ad_dcrossbow_standB18 =[ $standB18, ad_dcrossbow_standB19 ] {ad_ai_stand();};
	game::self ().state (49.0f, G->ad_dcrossbow_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:146
void ad_dcrossbow_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB19);
	// void() ad_dcrossbow_standB19 =[ $standB19, ad_dcrossbow_standB20 ] {ad_ai_stand();};
	game::self ().state (50.0f, G->ad_dcrossbow_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:147
void ad_dcrossbow_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standB20);
	// void() ad_dcrossbow_standB20 =[ $standB20, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (51.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:150
void ad_dcrossbow_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC1);
	// void() ad_dcrossbow_standC1 =[ $tready1, ad_dcrossbow_standC2 ] {ad_ai_stand();};
	game::self ().state (161.0f, G->ad_dcrossbow_standC2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:151
void ad_dcrossbow_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC2);
	// void() ad_dcrossbow_standC2 =[ $tready2, ad_dcrossbow_standC3 ] {ad_ai_stand();};
	game::self ().state (162.0f, G->ad_dcrossbow_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:152
void ad_dcrossbow_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC3);
	// void() ad_dcrossbow_standC3 =[ $tready3, ad_dcrossbow_standC4 ] {ad_ai_stand();};
	game::self ().state (163.0f, G->ad_dcrossbow_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:153
void ad_dcrossbow_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC4);
	// void() ad_dcrossbow_standC4 =[ $tready4, ad_dcrossbow_standC5 ] {ad_ai_stand();};
	game::self ().state (164.0f, G->ad_dcrossbow_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:154
void ad_dcrossbow_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC5);
	// void() ad_dcrossbow_standC5 =[ $tready5, ad_dcrossbow_standC6 ] {ad_ai_stand();};
	game::self ().state (165.0f, G->ad_dcrossbow_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:155
void ad_dcrossbow_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC6);
	// void() ad_dcrossbow_standC6 =[ $tready6, ad_dcrossbow_standC7 ] {ad_ai_stand();};
	game::self ().state (166.0f, G->ad_dcrossbow_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:156
void ad_dcrossbow_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC7);
	// void() ad_dcrossbow_standC7 =[ $tready7, ad_dcrossbow_standC8 ] {ad_ai_stand();};
	game::self ().state (167.0f, G->ad_dcrossbow_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:157
void ad_dcrossbow_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC8);
	// void() ad_dcrossbow_standC8 =[ $thold1, ad_dcrossbow_standC9 ] {ad_ai_stand();};
	game::self ().state (168.0f, G->ad_dcrossbow_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:158
void ad_dcrossbow_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC9);
	// void() ad_dcrossbow_standC9 =[ $thold2, ad_dcrossbow_standC10 ] {ad_ai_stand();};
	game::self ().state (169.0f, G->ad_dcrossbow_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:159
void ad_dcrossbow_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC10);
	// void() ad_dcrossbow_standC10 =[ $thold3, ad_dcrossbow_standC11 ] {ad_ai_stand();};
	game::self ().state (170.0f, G->ad_dcrossbow_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:160
void ad_dcrossbow_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC11);
	// void() ad_dcrossbow_standC11 =[ $thold4, ad_dcrossbow_standC12 ] {ad_ai_stand();};
	game::self ().state (171.0f, G->ad_dcrossbow_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:161
void ad_dcrossbow_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC12);
	// void() ad_dcrossbow_standC12 =[ $thold5, ad_dcrossbow_standC13 ] {ad_ai_stand();};
	game::self ().state (172.0f, G->ad_dcrossbow_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:162
void ad_dcrossbow_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC13);
	// void() ad_dcrossbow_standC13 =[ $thold6, ad_dcrossbow_standC14 ] {ad_ai_stand();};
	game::self ().state (173.0f, G->ad_dcrossbow_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:163
void ad_dcrossbow_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC14);
	// void() ad_dcrossbow_standC14 =[ $tstop1, ad_dcrossbow_standC15 ] {ad_ai_stand();};
	game::self ().state (193.0f, G->ad_dcrossbow_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:164
void ad_dcrossbow_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC15);
	// void() ad_dcrossbow_standC15 =[ $tstop2, ad_dcrossbow_standC16 ] {ad_ai_stand();};
	game::self ().state (194.0f, G->ad_dcrossbow_standC16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:165
void ad_dcrossbow_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC16);
	// void() ad_dcrossbow_standC16 =[ $tstop3, ad_dcrossbow_standC17 ] {ad_ai_stand();};
	game::self ().state (195.0f, G->ad_dcrossbow_standC17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:166
void ad_dcrossbow_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC17);
	// void() ad_dcrossbow_standC17 =[ $tstop4, ad_dcrossbow_standC18 ] {ad_ai_stand();};
	game::self ().state (196.0f, G->ad_dcrossbow_standC18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:167
void ad_dcrossbow_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC18);
	// void() ad_dcrossbow_standC18 =[ $tstop5, ad_dcrossbow_standC19 ] {ad_ai_stand();};
	game::self ().state (197.0f, G->ad_dcrossbow_standC19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:168
void ad_dcrossbow_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standC19);
	// void() ad_dcrossbow_standC19 =[ $tstop6, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (198.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:171
void ad_dcrossbow_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD1);
	// void() ad_dcrossbow_standD1 =[ $standD1, ad_dcrossbow_standD2 ] {ad_ai_stand();};
	game::self ().state (52.0f, G->ad_dcrossbow_standD2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:172
void ad_dcrossbow_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD2);
	// void() ad_dcrossbow_standD2 =[ $standD2, ad_dcrossbow_standD3 ] {ad_ai_stand();};
	game::self ().state (53.0f, G->ad_dcrossbow_standD3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:173
void ad_dcrossbow_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD3);
	// void() ad_dcrossbow_standD3 =[ $standD3, ad_dcrossbow_standD4 ] {ad_ai_stand();};
	game::self ().state (54.0f, G->ad_dcrossbow_standD4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:174
void ad_dcrossbow_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD4);
	// void() ad_dcrossbow_standD4 =[ $standD4, ad_dcrossbow_standD5 ] {ad_ai_stand();};
	game::self ().state (55.0f, G->ad_dcrossbow_standD5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:175
void ad_dcrossbow_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD5);
	// void() ad_dcrossbow_standD5 =[ $standD5, ad_dcrossbow_standD6 ] {ad_ai_stand();};
	game::self ().state (56.0f, G->ad_dcrossbow_standD6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:176
void ad_dcrossbow_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD6);
	// void() ad_dcrossbow_standD6 =[ $standD6, ad_dcrossbow_standD7 ] {ad_ai_stand();};
	game::self ().state (57.0f, G->ad_dcrossbow_standD7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:177
void ad_dcrossbow_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD7);
	// void() ad_dcrossbow_standD7 =[ $standD7, ad_dcrossbow_standD8 ] {ad_ai_stand();};
	game::self ().state (58.0f, G->ad_dcrossbow_standD8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:178
void ad_dcrossbow_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD8);
	// void() ad_dcrossbow_standD8 =[ $standD8, ad_dcrossbow_standD9 ] {ad_ai_stand();};
	game::self ().state (59.0f, G->ad_dcrossbow_standD9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:179
void ad_dcrossbow_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD9);
	// void() ad_dcrossbow_standD9 =[ $standD9, ad_dcrossbow_standD10 ] {ad_ai_stand();};
	game::self ().state (60.0f, G->ad_dcrossbow_standD10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:180
void ad_dcrossbow_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD10);
	// void() ad_dcrossbow_standD10 =[ $standD10, ad_dcrossbow_standD11 ] {ad_ai_stand();};
	game::self ().state (61.0f, G->ad_dcrossbow_standD11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:181
void ad_dcrossbow_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD11);
	// void() ad_dcrossbow_standD11 =[ $standD11, ad_dcrossbow_standD12 ] {ad_ai_stand();};
	game::self ().state (62.0f, G->ad_dcrossbow_standD12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:182
void ad_dcrossbow_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD12);
	// void() ad_dcrossbow_standD12 =[ $standD12, ad_dcrossbow_standD13 ] {ad_ai_stand();};
	game::self ().state (63.0f, G->ad_dcrossbow_standD13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:183
void ad_dcrossbow_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD13);
	// void() ad_dcrossbow_standD13 =[ $standD13, ad_dcrossbow_standD14 ] {ad_ai_stand();};
	game::self ().state (64.0f, G->ad_dcrossbow_standD14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:184
void ad_dcrossbow_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD14);
	// void() ad_dcrossbow_standD14 =[ $standD14, ad_dcrossbow_standD15 ] {ad_ai_stand();};
	game::self ().state (65.0f, G->ad_dcrossbow_standD15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:185
void ad_dcrossbow_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD15);
	// void() ad_dcrossbow_standD15 =[ $standD15, ad_dcrossbow_standD16 ] {ad_ai_stand();};
	game::self ().state (66.0f, G->ad_dcrossbow_standD16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:186
void ad_dcrossbow_standD16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD16);
	// void() ad_dcrossbow_standD16 =[ $standD16, ad_dcrossbow_standD17 ] {ad_ai_stand();};
	game::self ().state (67.0f, G->ad_dcrossbow_standD17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:187
void ad_dcrossbow_standD17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD17);
	// void() ad_dcrossbow_standD17 =[ $standD17, ad_dcrossbow_standD18 ] {ad_ai_stand();};
	game::self ().state (68.0f, G->ad_dcrossbow_standD18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:188
void ad_dcrossbow_standD18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD18);
	// void() ad_dcrossbow_standD18 =[ $standD18, ad_dcrossbow_standD19 ] {ad_ai_stand();};
	game::self ().state (69.0f, G->ad_dcrossbow_standD19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:189
void ad_dcrossbow_standD19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD19);
	// void() ad_dcrossbow_standD19 =[ $standD19, ad_dcrossbow_standD20 ] {ad_ai_stand();};
	game::self ().state (70.0f, G->ad_dcrossbow_standD20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:190
void ad_dcrossbow_standD20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD20);
	// void() ad_dcrossbow_standD20 =[ $standD20, ad_dcrossbow_standD21 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_dcrossbow_standD21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:191
void ad_dcrossbow_standD21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD21);
	// void() ad_dcrossbow_standD21 =[ $standD21, ad_dcrossbow_standD22 ] {ad_ai_stand();};
	game::self ().state (72.0f, G->ad_dcrossbow_standD22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:192
void ad_dcrossbow_standD22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD22);
	// void() ad_dcrossbow_standD22 =[ $standD22, ad_dcrossbow_standD23 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_dcrossbow_standD23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:193
void ad_dcrossbow_standD23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD23);
	// void() ad_dcrossbow_standD23 =[ $standD23, ad_dcrossbow_standD24 ] {ad_ai_stand();};
	game::self ().state (74.0f, G->ad_dcrossbow_standD24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:194
void ad_dcrossbow_standD24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD24);
	// void() ad_dcrossbow_standD24 =[ $standD24, ad_dcrossbow_standD25 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_dcrossbow_standD25);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:195
void ad_dcrossbow_standD25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD25);
	// void() ad_dcrossbow_standD25 =[ $standD25, ad_dcrossbow_standD26 ] {ad_ai_stand();};
	game::self ().state (76.0f, G->ad_dcrossbow_standD26);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:196
void ad_dcrossbow_standD26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD26);
	// void() ad_dcrossbow_standD26 =[ $standD26, ad_dcrossbow_standD27 ] {ad_ai_stand();};
	game::self ().state (77.0f, G->ad_dcrossbow_standD27);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:197
void ad_dcrossbow_standD27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD27);
	// void() ad_dcrossbow_standD27 =[ $standD27, ad_dcrossbow_standD28 ] {ad_ai_stand();};
	game::self ().state (78.0f, G->ad_dcrossbow_standD28);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:198
void ad_dcrossbow_standD28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD28);
	// void() ad_dcrossbow_standD28 =[ $standD28, ad_dcrossbow_standD29 ] {ad_ai_stand();};
	game::self ().state (79.0f, G->ad_dcrossbow_standD29);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:199
void ad_dcrossbow_standD29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD29);
	// void() ad_dcrossbow_standD29 =[ $standD29, ad_dcrossbow_standD30 ] {ad_ai_stand();};
	game::self ().state (80.0f, G->ad_dcrossbow_standD30);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:200
void ad_dcrossbow_standD30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standD30);
	// void() ad_dcrossbow_standD30 =[ $standD30, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (81.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:203
void ad_dcrossbow_standE1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE1);
	// void() ad_dcrossbow_standE1 =[ $standE1, ad_dcrossbow_standE2 ] {ad_ai_stand();};
	game::self ().state (82.0f, G->ad_dcrossbow_standE2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:204
void ad_dcrossbow_standE2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE2);
	// void() ad_dcrossbow_standE2 =[ $standE2, ad_dcrossbow_standE3 ] {ad_ai_stand();};
	game::self ().state (83.0f, G->ad_dcrossbow_standE3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:205
void ad_dcrossbow_standE3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE3);
	// void() ad_dcrossbow_standE3 =[ $standE3, ad_dcrossbow_standE4 ] {ad_ai_stand();};
	game::self ().state (84.0f, G->ad_dcrossbow_standE4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:206
void ad_dcrossbow_standE4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE4);
	// void() ad_dcrossbow_standE4 =[ $standE4, ad_dcrossbow_standE5 ] {ad_ai_stand();};
	game::self ().state (85.0f, G->ad_dcrossbow_standE5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:207
void ad_dcrossbow_standE5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE5);
	// void() ad_dcrossbow_standE5 =[ $standE5, ad_dcrossbow_standE6 ] {ad_ai_stand();};
	game::self ().state (86.0f, G->ad_dcrossbow_standE6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:208
void ad_dcrossbow_standE6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE6);
	// void() ad_dcrossbow_standE6 =[ $standE6, ad_dcrossbow_standE7 ] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_dcrossbow_standE7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:209
void ad_dcrossbow_standE7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE7);
	// void() ad_dcrossbow_standE7 =[ $standE7, ad_dcrossbow_standE8 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_dcrossbow_standE8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:210
void ad_dcrossbow_standE8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE8);
	// void() ad_dcrossbow_standE8 =[ $standE8, ad_dcrossbow_standE9 ] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_dcrossbow_standE9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:211
void ad_dcrossbow_standE9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE9);
	// void() ad_dcrossbow_standE9 =[ $standE9, ad_dcrossbow_standE10 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_dcrossbow_standE10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:212
void ad_dcrossbow_standE10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE10);
	// void() ad_dcrossbow_standE10 =[ $standE10, ad_dcrossbow_standE11 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_dcrossbow_standE11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:213
void ad_dcrossbow_standE11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE11);
	// void() ad_dcrossbow_standE11 =[ $standE11, ad_dcrossbow_standE12 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_dcrossbow_standE12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:214
void ad_dcrossbow_standE12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE12);
	// void() ad_dcrossbow_standE12 =[ $standE12, ad_dcrossbow_standE13 ] {ad_ai_stand();};
	game::self ().state (93.0f, G->ad_dcrossbow_standE13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:215
void ad_dcrossbow_standE13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE13);
	// void() ad_dcrossbow_standE13 =[ $standE13, ad_dcrossbow_standE14 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_dcrossbow_standE14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:216
void ad_dcrossbow_standE14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE14);
	// void() ad_dcrossbow_standE14 =[ $standE14, ad_dcrossbow_standE15 ] {ad_ai_stand();};
	game::self ().state (95.0f, G->ad_dcrossbow_standE15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:217
void ad_dcrossbow_standE15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE15);
	// void() ad_dcrossbow_standE15 =[ $standE15, ad_dcrossbow_standE16 ] {ad_ai_stand();};
	game::self ().state (96.0f, G->ad_dcrossbow_standE16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:218
void ad_dcrossbow_standE16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE16);
	// void() ad_dcrossbow_standE16 =[ $standE16, ad_dcrossbow_standE17 ] {ad_ai_stand();};
	game::self ().state (97.0f, G->ad_dcrossbow_standE17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:219
void ad_dcrossbow_standE17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE17);
	// void() ad_dcrossbow_standE17 =[ $standE17, ad_dcrossbow_standE18 ] {ad_ai_stand();};
	game::self ().state (98.0f, G->ad_dcrossbow_standE18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:220
void ad_dcrossbow_standE18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE18);
	// void() ad_dcrossbow_standE18 =[ $standE18, ad_dcrossbow_standE19 ] {ad_ai_stand();};
	game::self ().state (99.0f, G->ad_dcrossbow_standE19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:221
void ad_dcrossbow_standE19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE19);
	// void() ad_dcrossbow_standE19 =[ $standE19, ad_dcrossbow_standE20 ] {ad_ai_stand();};
	game::self ().state (100.0f, G->ad_dcrossbow_standE20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:222
void ad_dcrossbow_standE20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE20);
	// void() ad_dcrossbow_standE20 =[ $standE20, ad_dcrossbow_standE21 ] {ad_ai_stand();};
	game::self ().state (101.0f, G->ad_dcrossbow_standE21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:223
void ad_dcrossbow_standE21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standE21);
	// void() ad_dcrossbow_standE21 =[ $standE21, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (102.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:226
void ad_dcrossbow_standF1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF1);
	// void() ad_dcrossbow_standF1 =[ $standF1, ad_dcrossbow_standF2 ] {ad_ai_stand();};
	game::self ().state (103.0f, G->ad_dcrossbow_standF2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:227
void ad_dcrossbow_standF2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF2);
	// void() ad_dcrossbow_standF2 =[ $standF2, ad_dcrossbow_standF3 ] {ad_ai_stand();};
	game::self ().state (104.0f, G->ad_dcrossbow_standF3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:228
void ad_dcrossbow_standF3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF3);
	// void() ad_dcrossbow_standF3 =[ $standF3, ad_dcrossbow_standF4 ] {ad_ai_stand();};
	game::self ().state (105.0f, G->ad_dcrossbow_standF4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:229
void ad_dcrossbow_standF4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF4);
	// void() ad_dcrossbow_standF4 =[ $standF4, ad_dcrossbow_standF5 ] {ad_ai_stand();};
	game::self ().state (106.0f, G->ad_dcrossbow_standF5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:230
void ad_dcrossbow_standF5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF5);
	// void() ad_dcrossbow_standF5 =[ $standF5, ad_dcrossbow_standF6 ] {ad_ai_stand();};
	game::self ().state (107.0f, G->ad_dcrossbow_standF6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:231
void ad_dcrossbow_standF6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF6);
	// void() ad_dcrossbow_standF6 =[ $standF6, ad_dcrossbow_standF7 ] {ad_ai_stand();};
	game::self ().state (108.0f, G->ad_dcrossbow_standF7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:232
void ad_dcrossbow_standF7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF7);
	// void() ad_dcrossbow_standF7 =[ $standF7, ad_dcrossbow_standF8 ] {ad_ai_stand();};
	game::self ().state (109.0f, G->ad_dcrossbow_standF8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:233
void ad_dcrossbow_standF8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF8);
	// void() ad_dcrossbow_standF8 =[ $standF8, ad_dcrossbow_standF9 ] {ad_ai_stand();};
	game::self ().state (110.0f, G->ad_dcrossbow_standF9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:234
void ad_dcrossbow_standF9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF9);
	// void() ad_dcrossbow_standF9 =[ $standF9, ad_dcrossbow_standF10 ] {ad_ai_stand();};
	game::self ().state (111.0f, G->ad_dcrossbow_standF10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:235
void ad_dcrossbow_standF10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF10);
	// void() ad_dcrossbow_standF10 =[ $standF10, ad_dcrossbow_standF11 ] {ad_ai_stand();};
	game::self ().state (112.0f, G->ad_dcrossbow_standF11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:236
void ad_dcrossbow_standF11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_standF11);
	// void() ad_dcrossbow_standF11 =[ $standF11, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	game::self ().state (113.0f, G->ad_dcrossbow_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:239
void ad_dcrossbow_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand1);
	// void() ad_dcrossbow_stand1 =[ $stand1, ad_dcrossbow_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (0.0f, G->ad_dcrossbow_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:240
void ad_dcrossbow_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand2);
	// void() ad_dcrossbow_stand2 =[ $stand2, ad_dcrossbow_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dcrossbow_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:241
void ad_dcrossbow_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand3);
	// void() ad_dcrossbow_stand3 =[ $stand3, ad_dcrossbow_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dcrossbow_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:242
void ad_dcrossbow_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand4);
	// void() ad_dcrossbow_stand4 =[ $stand4, ad_dcrossbow_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dcrossbow_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:243
void ad_dcrossbow_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand5);
	// void() ad_dcrossbow_stand5 =[ $stand5, ad_dcrossbow_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dcrossbow_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:244
void ad_dcrossbow_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand6);
	// void() ad_dcrossbow_stand6 =[ $stand6, ad_dcrossbow_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dcrossbow_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:245
void ad_dcrossbow_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand7);
	// void() ad_dcrossbow_stand7 =[ $stand7, ad_dcrossbow_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dcrossbow_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:246
void ad_dcrossbow_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand8);
	// void() ad_dcrossbow_stand8 =[ $stand8, ad_dcrossbow_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dcrossbow_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:247
void ad_dcrossbow_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand9);
	// void() ad_dcrossbow_stand9 =[ $stand9, ad_dcrossbow_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dcrossbow_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:248
void ad_dcrossbow_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stand10);
	// void() ad_dcrossbow_stand10 =[ $stand10, ad_dcrossbow_stand1 ] {
	game::self ().state (9.0f, G->ad_dcrossbow_stand1);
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
		// while (self.lefty == self.lip) { self.lefty = rint(random()*6);}
		for (;;)
		{
			frame.loop ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			F (OFS_RETURN) = qbi::rint (qbi::random () * 6.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dcrossbow_standE1;  // Scratch back
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standE1);
			// else if (self.lip < 2) self.think = ad_dcrossbow_standD1; // Look at weapon
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standD1);
			// else if (self.lip < 3) self.think = ad_dcrossbow_standC1; // Ready, steady, hold!
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standC1);
			// else if (self.lip < 4) self.think = ad_dcrossbow_standF1; // Dust off crossbow
		}
		else if (E (G->self)->lip < 4.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standF1);
			// else if (self.lip < 5) self.think = ad_dcrossbow_standA1; // Look around
		}
		else if (E (G->self)->lip < 5.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standA1);
			// else self.think = ad_dcrossbow_standB1;          // Hold crossbow up
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dcrossbow.qc:267
void ad_dcrossbow_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk1);
	// void() ad_dcrossbow_walk1 =[ $walk1,  ad_dcrossbow_walk2 ] {ad_monster_idle_sound();
	game::self ().state (114.0f, G->ad_dcrossbow_walk2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:269
void ad_dcrossbow_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk2);
	// void() ad_dcrossbow_walk2 =[ $walk2,  ad_dcrossbow_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (115.0f, G->ad_dcrossbow_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dcrossbow.qc:270
void ad_dcrossbow_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk3);
	// void() ad_dcrossbow_walk3 =[ $walk3,  ad_dcrossbow_walk4 ] {ad_ai_walk(5);};
	game::self ().state (116.0f, G->ad_dcrossbow_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dcrossbow.qc:271
void ad_dcrossbow_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk4);
	// void() ad_dcrossbow_walk4 =[ $walk4,  ad_dcrossbow_walk5 ] {ad_ai_walk(4);};
	game::self ().state (117.0f, G->ad_dcrossbow_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dcrossbow.qc:272
void ad_dcrossbow_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk5);
	// void() ad_dcrossbow_walk5 =[ $walk5,  ad_dcrossbow_walk6 ] {ad_ai_walk(4);};
	game::self ().state (118.0f, G->ad_dcrossbow_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dcrossbow.qc:273
void ad_dcrossbow_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk6);
	// void() ad_dcrossbow_walk6 =[ $walk6,  ad_dcrossbow_walk7 ] {ad_ai_walk(2);};
	game::self ().state (119.0f, G->ad_dcrossbow_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:274
void ad_dcrossbow_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk7);
	// void() ad_dcrossbow_walk7 =[ $walk7,  ad_dcrossbow_walk8 ] {ad_ai_walk(2);};
	game::self ().state (120.0f, G->ad_dcrossbow_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:275
void ad_dcrossbow_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk8);
	// void() ad_dcrossbow_walk8 =[ $walk8,  ad_dcrossbow_walk9 ] {ad_ai_walk(3); ad_monster_footstep(ad_FALSE);};
	game::self ().state (121.0f, G->ad_dcrossbow_walk9);
	qc::ad_ai_walk (3.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:276
void ad_dcrossbow_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk9);
	// void() ad_dcrossbow_walk9 =[ $walk9,  ad_dcrossbow_walk10] {ad_ai_walk(3);};
	game::self ().state (122.0f, G->ad_dcrossbow_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dcrossbow.qc:277
void ad_dcrossbow_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk10);
	// void() ad_dcrossbow_walk10 =[ $walk10, ad_dcrossbow_walk11] {ad_ai_walk(4);};
	game::self ().state (123.0f, G->ad_dcrossbow_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dcrossbow.qc:278
void ad_dcrossbow_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk11);
	// void() ad_dcrossbow_walk11 =[ $walk11, ad_dcrossbow_walk12 ] {ad_ai_walk(3);};
	game::self ().state (124.0f, G->ad_dcrossbow_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dcrossbow.qc:279
void ad_dcrossbow_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk12);
	// void() ad_dcrossbow_walk12 =[ $walk12, ad_dcrossbow_walk13 ] {ad_ai_walk(4);};
	game::self ().state (125.0f, G->ad_dcrossbow_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dcrossbow.qc:280
void ad_dcrossbow_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk13);
	// void() ad_dcrossbow_walk13 =[ $walk13, ad_dcrossbow_walk14 ] {ad_ai_walk(6);};
	game::self ().state (126.0f, G->ad_dcrossbow_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dcrossbow.qc:281
void ad_dcrossbow_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_walk14);
	// void() ad_dcrossbow_walk14 =[ $walk14, ad_dcrossbow_walk1 ] {ad_ai_walk(2);};
	game::self ().state (127.0f, G->ad_dcrossbow_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:286
void ad_dcrossbow_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run1);
	// void() ad_dcrossbow_run1 =[ $run1, ad_dcrossbow_run2 ] { ad_monster_idle_sound();
	game::self ().state (128.0f, G->ad_dcrossbow_run2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (16);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dcrossbow.qc:288
void ad_dcrossbow_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run2);
	// void() ad_dcrossbow_run2 =[ $run2, ad_dcrossbow_run3 ] {ad_ai_run(20);};
	game::self ().state (129.0f, G->ad_dcrossbow_run3);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dcrossbow.qc:289
void ad_dcrossbow_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run3);
	// void() ad_dcrossbow_run3 =[ $run3, ad_dcrossbow_run4 ] {ad_ai_run(7);};
	game::self ().state (130.0f, G->ad_dcrossbow_run4);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_dcrossbow.qc:290
void ad_dcrossbow_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run4);
	// void() ad_dcrossbow_run4 =[ $run4, ad_dcrossbow_run5 ] {ad_ai_run(16);};
	game::self ().state (131.0f, G->ad_dcrossbow_run5);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dcrossbow.qc:291
void ad_dcrossbow_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run5);
	// void() ad_dcrossbow_run5 =[ $run5, ad_dcrossbow_run6 ] {ad_ai_run(20);};
	game::self ().state (132.0f, G->ad_dcrossbow_run6);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dcrossbow.qc:292
void ad_dcrossbow_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_run6);
	// void() ad_dcrossbow_run6 =[ $run6, ad_dcrossbow_run1 ] {ad_ai_run(6);};
	game::self ().state (133.0f, G->ad_dcrossbow_run1);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_dcrossbow.qc:297
void ad_dcrossbow_stop1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop1);
	// void() ad_dcrossbow_stop1 =[ $tstop1, ad_dcrossbow_stop2 ] {self.ad_weaponstate = ad_CROSS_UP;};
	self.state (193.0f, G->ad_dcrossbow_stop2);
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_dcrossbow.qc:298
void ad_dcrossbow_stop2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop2);
	// void() ad_dcrossbow_stop2 =[ $tstop2, ad_dcrossbow_stop3 ] {};
	game::self ().state (194.0f, G->ad_dcrossbow_stop3);
}

// ad/ad_mon_dcrossbow.qc:299
void ad_dcrossbow_stop3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop3);
	// void() ad_dcrossbow_stop3 =[ $tstop3, ad_dcrossbow_stop4 ] {};
	game::self ().state (195.0f, G->ad_dcrossbow_stop4);
}

// ad/ad_mon_dcrossbow.qc:300
void ad_dcrossbow_stop4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop4);
	// void() ad_dcrossbow_stop4 =[ $tstop4, ad_dcrossbow_stop5 ] {};
	game::self ().state (196.0f, G->ad_dcrossbow_stop5);
}

// ad/ad_mon_dcrossbow.qc:301
void ad_dcrossbow_stop5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop5);
	// void() ad_dcrossbow_stop5 =[ $tstop5, ad_dcrossbow_stop6 ] {};
	game::self ().state (197.0f, G->ad_dcrossbow_stop6);
}

// ad/ad_mon_dcrossbow.qc:302
void ad_dcrossbow_stop6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop6);
	// void() ad_dcrossbow_stop6 =[ $tstop6, ad_dcrossbow_stop7 ] {};
	game::self ().state (198.0f, G->ad_dcrossbow_stop7);
}

// ad/ad_mon_dcrossbow.qc:303
void ad_dcrossbow_stop7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_stop7);
	// void() ad_dcrossbow_stop7 =[ $tstop7, ad_dcrossbow_run1 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	self.state (199.0f, G->ad_dcrossbow_run1);
	self.set (&qfields::ad_weaponstate, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:307
void ad_dcrossbow_shot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_shot);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_dcrossbow_shot, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dcrossbow_shot, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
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
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_crossbow_fire_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = VR_ADKnightBoltSpeed();
	self.set (&qfields::ad_attack_speed, qc::VR_ADKnightBoltSpeed ());
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// if (self.spawnflags & ad_MON_DCROSSTRACK) ad_dir = normalize(self.ad_attack_track - ad_org);
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
		// else ad_dir = normalize(self.enemy.origin - ad_org);
	}
	else
	{
		ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_BOLT1, self.ad_attack_speed);
	}
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_BOLT1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dcrossbow.qc:341
void ad_dcrossbow_fire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire1);
	// void() ad_dcrossbow_fire1 =[ $tfire1, ad_dcrossbow_fire2 ] {ad_dcrossbow_shot();};
	self.state (174.0f, G->ad_dcrossbow_fire2);
	qc::ad_dcrossbow_shot (self);
}

// ad/ad_mon_dcrossbow.qc:342
void ad_dcrossbow_fire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire2);
	// void() ad_dcrossbow_fire2 =[ $tfire2, ad_dcrossbow_fire3 ] {ad_ai_face();};
	self.state (175.0f, G->ad_dcrossbow_fire3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:343
void ad_dcrossbow_fire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire3);
	// void() ad_dcrossbow_fire3 =[ $tfire3, ad_dcrossbow_fire5 ] {ad_ai_face();};
	self.state (176.0f, G->ad_dcrossbow_fire5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:344
void ad_dcrossbow_fire5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire5);
	// void() ad_dcrossbow_fire5 =[ $tfire5, ad_dcrossbow_fire7 ] {};
	game::self ().state (177.0f, G->ad_dcrossbow_fire7);
}

// ad/ad_mon_dcrossbow.qc:345
void ad_dcrossbow_fire7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire7);
	// void() ad_dcrossbow_fire7 =[ $tfire7, ad_dcrossbow_fire9 ] {};
	game::self ().state (178.0f, G->ad_dcrossbow_fire9);
}

// ad/ad_mon_dcrossbow.qc:346
void ad_dcrossbow_fire9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire9);
	// void() ad_dcrossbow_fire9 =[ $tfire9, ad_dcrossbow_fire11] {};
	game::self ().state (179.0f, G->ad_dcrossbow_fire11);
}

// ad/ad_mon_dcrossbow.qc:347
void ad_dcrossbow_fire11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire11);
	// void() ad_dcrossbow_fire11 =[ $tfire11, ad_dcrossbow_fire12] {};
	game::self ().state (180.0f, G->ad_dcrossbow_fire12);
}

// ad/ad_mon_dcrossbow.qc:348
void ad_dcrossbow_fire12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire12);
	// void() ad_dcrossbow_fire12 =[ $tfire12, ad_dcrossbow_fire13] {};
	game::self ().state (181.0f, G->ad_dcrossbow_fire13);
}

// ad/ad_mon_dcrossbow.qc:349
void ad_dcrossbow_fire13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire13);
	// void() ad_dcrossbow_fire13 =[ $tfire13, ad_dcrossbow_fire14] {};
	game::self ().state (182.0f, G->ad_dcrossbow_fire14);
}

// ad/ad_mon_dcrossbow.qc:350
void ad_dcrossbow_fire14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire14);
	// void() ad_dcrossbow_fire14 =[ $tfire14, ad_dcrossbow_fire15] {};
	game::self ().state (183.0f, G->ad_dcrossbow_fire15);
}

// ad/ad_mon_dcrossbow.qc:351
void ad_dcrossbow_fire15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire15);
	// void() ad_dcrossbow_fire15 =[ $tfire15, ad_dcrossbow_fire16] {
	self.state (184.0f, G->ad_dcrossbow_fire16);
	// sound (self, ad_CHAN_WEAPON, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->TRUE_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (552387, 5, qct::sound);
}

// ad/ad_mon_dcrossbow.qc:353
void ad_dcrossbow_fire16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire16);
	// void() ad_dcrossbow_fire16 =[ $tfire16, ad_dcrossbow_fire18] {};
	game::self ().state (185.0f, G->ad_dcrossbow_fire18);
}

// ad/ad_mon_dcrossbow.qc:354
void ad_dcrossbow_fire18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire18);
	// void() ad_dcrossbow_fire18 =[ $tfire18, ad_dcrossbow_fire20] {};
	game::self ().state (186.0f, G->ad_dcrossbow_fire20);
}

// ad/ad_mon_dcrossbow.qc:355
void ad_dcrossbow_fire20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire20);
	// void() ad_dcrossbow_fire20 =[ $tfire20, ad_dcrossbow_fire22] {};
	game::self ().state (187.0f, G->ad_dcrossbow_fire22);
}

// ad/ad_mon_dcrossbow.qc:356
void ad_dcrossbow_fire22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire22);
	// void() ad_dcrossbow_fire22 =[ $tfire22, ad_dcrossbow_fire24] {};
	game::self ().state (188.0f, G->ad_dcrossbow_fire24);
}

// ad/ad_mon_dcrossbow.qc:357
void ad_dcrossbow_fire24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire24);
	// void() ad_dcrossbow_fire24 =[ $tfire24, ad_dcrossbow_fire26] {};
	game::self ().state (189.0f, G->ad_dcrossbow_fire26);
}

// ad/ad_mon_dcrossbow.qc:358
void ad_dcrossbow_fire26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire26);
	// void() ad_dcrossbow_fire26 =[ $tfire26, ad_dcrossbow_fire28] {ad_ai_face();};
	self.state (190.0f, G->ad_dcrossbow_fire28);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:359
void ad_dcrossbow_fire28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire28);
	// void() ad_dcrossbow_fire28 =[ $tfire28, ad_dcrossbow_fire30] {ad_ai_face();};
	self.state (191.0f, G->ad_dcrossbow_fire30);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:360
void ad_dcrossbow_fire30 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_fire30);
	// void() ad_dcrossbow_fire30 =[ $tfire30, ad_dcrossbow_hold1] {ad_ai_face();
	self.state (192.0f, G->ad_dcrossbow_hold1);
	qc::ad_ai_face (self);
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;   // Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
	// };
}

// ad/ad_mon_dcrossbow.qc:366
void ad_dcrossbow_checkattack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkattack);
	float ad_boltspeed, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) ad_dcrossbow_stop1();
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		qc::ad_dcrossbow_stop1 (game::self ());
		// };
		return;
	}
	// if (ad_visible(self.enemy)) {
	t0 = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;
		game::self ().set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide (game::self (),
		                             Ent (QI (E (G->self)->enemy.bits ())),
		                             E (G->self)->ad_attack_offset,
		                             glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) self.ad_th_melee();
		t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
			// else {
			return;
		}
		// ad_boltspeed = VR_ADKnightBoltSpeed();
		ad_boltspeed = qc::VR_ADKnightBoltSpeed ();
		// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, self.ad_attack_offset, self.enemy, ad_boltspeed);
		QSETV (OFS_RETURN,
		       qc::ad_SUB_Tracking (game::self (),
		                            E (G->self)->ad_attack_track,
		                            E (G->self)->ad_attack_offset,
		                            Ent (QI (E (G->self)->enemy.bits ())),
		                            ad_boltspeed));
		QSETV3 (G->self, fld::ad_attack_track, 552449, QV (OFS_RETURN));
		// self.ad_attack_chance = self.ad_attack_chance + 0.2;
		game::self ().set (&qfields::ad_attack_chance, E (G->self)->ad_attack_chance + 0.200000003f);
		// if (random() < self.ad_attack_chance) ad_dcrossbow_fire1();
		F (OFS_RETURN) = qbi::random ();
		if (!(F (OFS_RETURN) < E (G->self)->ad_attack_chance))
		{
			return;
		}
		qc::ad_dcrossbow_fire1 (game::self ());
		// };
		return;
	}
	// if (self.ad_weaponswitch < time+0.1) ad_dcrossbow_stop1();
	if (E (G->self)->ad_weaponswitch < (G->time + 0.100000001f))
	{
		qc::ad_dcrossbow_stop1 (game::self ());
		// };
		return;
	}
	// if (self.ad_attack_state == ad_AS_MISSILE) self.think = ad_dcrossbow_slide1;
	if (E (G->self)->ad_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_slide1);
	}
	// };
}

// ad/ad_mon_dcrossbow.qc:406
void ad_dcrossbow_slide1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide1);
	glm::vec3 v0;
	// void() ad_dcrossbow_slide1 =[ $tslide1, ad_dcrossbow_slide2 ] {ad_ai_run_slide(4);
	game::self ().state (201.0f, G->ad_dcrossbow_slide2);
	qc::ad_ai_run_slide (game::self (), 4.0f);
	// self.ad_attack_state = ad_AS_SLIDING;   // Update type of attack
	game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// self.ad_attack_chance = 0.5;    // higher chance to attack because moving
	game::self ().set (&qfields::ad_attack_chance, 0.5f);
	// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	// ad_dcrossbow_checkattack();    // Start tracking the player
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:412
void ad_dcrossbow_slide2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide2);
	// void() ad_dcrossbow_slide2 =[ $tslide2, ad_dcrossbow_slide3 ] {ad_ai_run_slide(6);ad_dcrossbow_checkattack();};
	game::self ().state (202.0f, G->ad_dcrossbow_slide3);
	qc::ad_ai_run_slide (game::self (), 6.0f);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:413
void ad_dcrossbow_slide3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide3);
	// void() ad_dcrossbow_slide3 =[ $tslide3, ad_dcrossbow_slide4 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	game::self ().state (203.0f, G->ad_dcrossbow_slide4);
	qc::ad_ai_run_slide (game::self (), 4.0f);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:414
void ad_dcrossbow_slide4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide4);
	// void() ad_dcrossbow_slide4 =[ $tslide4, ad_dcrossbow_slide5 ] {ad_ai_run_slide(2);ad_dcrossbow_checkattack();ad_monster_footstep(ad_FALSE);};
	game::self ().state (204.0f, G->ad_dcrossbow_slide5);
	qc::ad_ai_run_slide (game::self (), 2.0f);
	qc::ad_dcrossbow_checkattack ();
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:415
void ad_dcrossbow_slide5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide5);
	// void() ad_dcrossbow_slide5 =[ $tslide5, ad_dcrossbow_slide6 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	game::self ().state (205.0f, G->ad_dcrossbow_slide6);
	qc::ad_ai_run_slide (game::self (), 4.0f);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:416
void ad_dcrossbow_slide6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide6);
	// void() ad_dcrossbow_slide6 =[ $tslide6, ad_dcrossbow_slide7 ] {ad_ai_run_slide(6);ad_dcrossbow_checkattack();};
	game::self ().state (206.0f, G->ad_dcrossbow_slide7);
	qc::ad_ai_run_slide (game::self (), 6.0f);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:417
void ad_dcrossbow_slide7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide7);
	// void() ad_dcrossbow_slide7 =[ $tslide7, ad_dcrossbow_slide8 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	game::self ().state (207.0f, G->ad_dcrossbow_slide8);
	qc::ad_ai_run_slide (game::self (), 4.0f);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:418
void ad_dcrossbow_slide8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slide8);
	float t0;
	// void() ad_dcrossbow_slide8 =[ $tslide8, ad_dcrossbow_slide1 ] {ad_ai_run_slide(2);
	game::self ().state (208.0f, G->ad_dcrossbow_slide1);
	qc::ad_ai_run_slide (game::self (), 2.0f);
	// if (!ad_visblocked_wide(self.enemy, '0 0 28', '0 0 0')) self.think = ad_dcrossbow_hold1;
	t0 = qc::ad_visblocked_wide (game::self (),
	                             Ent (QI (E (G->self)->enemy.bits ())),
	                             glm::vec3 (0.0f, 0.0f, 28.0f),
	                             glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_hold1);
		// };
		return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:425
void ad_dcrossbow_slideup1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup1);
	// void() ad_dcrossbow_slideup1 =[ $tready1, ad_dcrossbow_slideup2 ] {ad_ai_face();
	self.state (161.0f, G->ad_dcrossbow_slideup2);
	qc::ad_ai_face (self);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
	// };
}

// ad/ad_mon_dcrossbow.qc:429
void ad_dcrossbow_slideup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup2);
	// void() ad_dcrossbow_slideup2 =[ $tready2, ad_dcrossbow_slideup3 ] {};
	game::self ().state (162.0f, G->ad_dcrossbow_slideup3);
}

// ad/ad_mon_dcrossbow.qc:430
void ad_dcrossbow_slideup3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup3);
	// void() ad_dcrossbow_slideup3 =[ $tready3, ad_dcrossbow_slideup4 ] {ad_ai_face();};
	self.state (163.0f, G->ad_dcrossbow_slideup4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:431
void ad_dcrossbow_slideup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup4);
	// void() ad_dcrossbow_slideup4 =[ $tready4, ad_dcrossbow_slideup5 ] {};
	game::self ().state (164.0f, G->ad_dcrossbow_slideup5);
}

// ad/ad_mon_dcrossbow.qc:432
void ad_dcrossbow_slideup5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup5);
	// void() ad_dcrossbow_slideup5 =[ $tready5, ad_dcrossbow_slideup6 ] {ad_ai_face();};
	self.state (165.0f, G->ad_dcrossbow_slideup6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:433
void ad_dcrossbow_slideup6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup6);
	// void() ad_dcrossbow_slideup6 =[ $tready6, ad_dcrossbow_slideup7 ] {ad_monster_footstep(ad_FALSE);};
	self.state (166.0f, G->ad_dcrossbow_slideup7);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:434
void ad_dcrossbow_slideup7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slideup7);
	// void() ad_dcrossbow_slideup7 =[ $tready7, ad_dcrossbow_slide1 ] {ad_ai_face();
	self.state (167.0f, G->ad_dcrossbow_slide1);
	qc::ad_ai_face (self);
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;   // Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;  // Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_dcrossbow.qc:441
void ad_dcrossbow_checkslide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkslide);
	// if (self.ad_weaponstate == ad_CROSS_DOWN) ad_dcrossbow_slideup1();
	if (E (G->self)->ad_weaponstate == G->TRUE_)
	{
		qc::ad_dcrossbow_slideup1 (game::self ());
		// };
		return;
	}
	// else ad_dcrossbow_slide1();
	qc::ad_dcrossbow_slide1 ();
	// };
}

// ad/ad_mon_dcrossbow.qc:449
void ad_dcrossbow_hold1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold1);
	glm::vec3 v0;
	// void() ad_dcrossbow_hold1 =[ $thold1, ad_dcrossbow_hold2 ] {ad_ai_face();
	game::self ().state (168.0f, G->ad_dcrossbow_hold2);
	qc::ad_ai_face (game::self ());
	// self.ad_attack_state = ad_AS_MISSILE;   // Update type of attack
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.ad_attack_chance < 0) self.ad_attack_chance = 0.5;
	if (E (G->self)->ad_attack_chance < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.5f);
		// else self.ad_attack_chance = 0;   // Initial chance of attack is low
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	}
	v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	// ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:457
void ad_dcrossbow_hold2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold2);
	// void() ad_dcrossbow_hold2 =[ $thold2, ad_dcrossbow_hold3 ] {ad_dcrossbow_checkattack();};
	game::self ().state (169.0f, G->ad_dcrossbow_hold3);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:458
void ad_dcrossbow_hold3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold3);
	// void() ad_dcrossbow_hold3 =[ $thold3, ad_dcrossbow_hold4 ] {ad_ai_face();ad_dcrossbow_checkattack();};
	game::self ().state (170.0f, G->ad_dcrossbow_hold4);
	qc::ad_ai_face (game::self ());
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:459
void ad_dcrossbow_hold4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold4);
	// void() ad_dcrossbow_hold4 =[ $thold4, ad_dcrossbow_hold5 ] {ad_dcrossbow_checkattack();};
	game::self ().state (171.0f, G->ad_dcrossbow_hold5);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:460
void ad_dcrossbow_hold5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold5);
	// void() ad_dcrossbow_hold5 =[ $thold5, ad_dcrossbow_hold6 ] {ad_ai_face();ad_dcrossbow_checkattack();};
	game::self ().state (172.0f, G->ad_dcrossbow_hold6);
	qc::ad_ai_face (game::self ());
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:461
void ad_dcrossbow_hold6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_hold6);
	float t0;
	// void() ad_dcrossbow_hold6 =[ $thold6, ad_dcrossbow_hold1 ] {
	game::self ().state (173.0f, G->ad_dcrossbow_hold1);
	// if (random() < 0.5) self.think = ad_dcrossbow_slide1;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_slide1);
		// };
		return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:468
void ad_dcrossbow_ready1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready1);
	// void() ad_dcrossbow_ready1 =[ $tready1, ad_dcrossbow_ready2 ] {ad_ai_face();
	self.state (161.0f, G->ad_dcrossbow_ready2);
	qc::ad_ai_face (self);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
	// };
}

// ad/ad_mon_dcrossbow.qc:472
void ad_dcrossbow_ready2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready2);
	// void() ad_dcrossbow_ready2 =[ $tready2, ad_dcrossbow_ready3 ] {};
	game::self ().state (162.0f, G->ad_dcrossbow_ready3);
}

// ad/ad_mon_dcrossbow.qc:473
void ad_dcrossbow_ready3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready3);
	// void() ad_dcrossbow_ready3 =[ $tready3, ad_dcrossbow_ready4 ] {ad_ai_face();};
	self.state (163.0f, G->ad_dcrossbow_ready4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:474
void ad_dcrossbow_ready4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready4);
	// void() ad_dcrossbow_ready4 =[ $tready4, ad_dcrossbow_ready5 ] {};
	game::self ().state (164.0f, G->ad_dcrossbow_ready5);
}

// ad/ad_mon_dcrossbow.qc:475
void ad_dcrossbow_ready5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready5);
	// void() ad_dcrossbow_ready5 =[ $tready5, ad_dcrossbow_ready6 ] {ad_ai_face();};
	self.state (165.0f, G->ad_dcrossbow_ready6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:476
void ad_dcrossbow_ready6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready6);
	// void() ad_dcrossbow_ready6 =[ $tready6, ad_dcrossbow_ready7 ] {ad_monster_footstep(ad_FALSE);};
	self.state (166.0f, G->ad_dcrossbow_ready7);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:477
void ad_dcrossbow_ready7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_ready7);
	// void() ad_dcrossbow_ready7 =[ $tready7, ad_dcrossbow_hold1 ] {ad_ai_face();
	self.state (167.0f, G->ad_dcrossbow_hold1);
	qc::ad_ai_face (self);
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT; // Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;    // Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_dcrossbow.qc:487
void ad_dcrossbow_slice1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice1);
	// void() ad_dcrossbow_slice1 =[ $slice2, ad_dcrossbow_slice2 ] {self.ad_weaponstate = ad_CROSS_DOWN;ad_ai_face();};
	self.state (135.0f, G->ad_dcrossbow_slice2);
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:488
void ad_dcrossbow_slice2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice2);
	// void() ad_dcrossbow_slice2 =[ $slice3, ad_dcrossbow_slice3 ] {ad_ai_face(); ad_dcrossbow_crossbow_sound();};
	self.state (136.0f, G->ad_dcrossbow_slice3);
	qc::ad_ai_face (self);
	qc::ad_dcrossbow_crossbow_sound (self);
}

// ad/ad_mon_dcrossbow.qc:489
void ad_dcrossbow_slice3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice3);
	// void() ad_dcrossbow_slice3 =[ $slice4, ad_dcrossbow_slice4 ] {ad_ai_face();};
	self.state (137.0f, G->ad_dcrossbow_slice4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:490
void ad_dcrossbow_slice4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice4);
	// void() ad_dcrossbow_slice4 =[ $slice5, ad_dcrossbow_slice5 ] {ad_ai_melee();};
	game::self ().state (138.0f, G->ad_dcrossbow_slice5);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dcrossbow.qc:491
void ad_dcrossbow_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice5);
	// void() ad_dcrossbow_slice5 =[ $slice6, ad_dcrossbow_slice6 ] {self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	game::self ().state (139.0f, G->ad_dcrossbow_slice6);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (15.0f);
}

// ad/ad_mon_dcrossbow.qc:492
void ad_dcrossbow_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice6);
	// void() ad_dcrossbow_slice6 =[ $slice7, ad_dcrossbow_slice7 ] {ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	game::self ().state (140.0f, G->ad_dcrossbow_slice7);
	qc::ad_ai_melee ();
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:493
void ad_dcrossbow_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice7);
	// void() ad_dcrossbow_slice7 =[ $slice8, ad_dcrossbow_slice8 ] {};
	game::self ().state (141.0f, G->ad_dcrossbow_slice8);
}

// ad/ad_mon_dcrossbow.qc:494
void ad_dcrossbow_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice8);
	// void() ad_dcrossbow_slice8 =[ $slice9, ad_dcrossbow_slice9 ] {};
	game::self ().state (142.0f, G->ad_dcrossbow_slice9);
}

// ad/ad_mon_dcrossbow.qc:495
void ad_dcrossbow_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice9);
	// void() ad_dcrossbow_slice9 =[ $slice10, ad_dcrossbow_slice10 ] {};
	game::self ().state (143.0f, G->ad_dcrossbow_slice10);
}

// ad/ad_mon_dcrossbow.qc:496
void ad_dcrossbow_slice10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice10);
	// void() ad_dcrossbow_slice10 =[ $slice11, ad_dcrossbow_slice11 ] {ad_ai_face();};
	self.state (144.0f, G->ad_dcrossbow_slice11);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:497
void ad_dcrossbow_slice11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_slice11);
	// void() ad_dcrossbow_slice11 =[ $slice12, ad_dcrossbow_slice1 ] {ad_dcrossbow_checkmelee();};
	game::self ().state (145.0f, G->ad_dcrossbow_slice1);
	qc::ad_dcrossbow_checkmelee ();
}

// ad/ad_mon_dcrossbow.qc:501
void ad_dcrossbow_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash1);
	// void() ad_dcrossbow_smash1 =[ $smash2, ad_dcrossbow_smash2 ] {self.ad_weaponstate = ad_CROSS_DOWN;ad_ai_charge(1);};
	self.state (147.0f, G->ad_dcrossbow_smash2);
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dcrossbow.qc:502
void ad_dcrossbow_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash2);
	// void() ad_dcrossbow_smash2 =[ $smash3, ad_dcrossbow_smash3 ] {ad_ai_charge(7);};
	self.state (148.0f, G->ad_dcrossbow_smash3);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dcrossbow.qc:503
void ad_dcrossbow_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash3);
	// void() ad_dcrossbow_smash3 =[ $smash4, ad_dcrossbow_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4);};
	self.state (149.0f, G->ad_dcrossbow_smash4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dcrossbow.qc:504
void ad_dcrossbow_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash4);
	// void() ad_dcrossbow_smash4 =[ $smash5, ad_dcrossbow_smash5 ] {ad_ai_face();};
	self.state (150.0f, G->ad_dcrossbow_smash5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dcrossbow.qc:505
void ad_dcrossbow_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash5);
	// void() ad_dcrossbow_smash5 =[ $smash6, ad_dcrossbow_smash6 ] {ad_dcrossbow_crossbow_sound(); ad_ai_charge(3);};
	self.state (151.0f, G->ad_dcrossbow_smash6);
	qc::ad_dcrossbow_crossbow_sound (self);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dcrossbow.qc:506
void ad_dcrossbow_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash6);
	// void() ad_dcrossbow_smash6 =[ $smash7, ad_dcrossbow_smash7 ] {ad_ai_charge(4);ad_ai_melee();};
	game::self ().state (152.0f, G->ad_dcrossbow_smash7);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dcrossbow.qc:507
void ad_dcrossbow_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash7);
	// void() ad_dcrossbow_smash7 =[ $smash8, ad_dcrossbow_smash8 ] {ad_monster_footstep(ad_FALSE);self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	game::self ().state (153.0f, G->ad_dcrossbow_smash8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (15.0f);
}

// ad/ad_mon_dcrossbow.qc:508
void ad_dcrossbow_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash8);
	// void() ad_dcrossbow_smash8 =[ $smash9, ad_dcrossbow_smash9 ] {ad_ai_charge(3);ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	game::self ().state (154.0f, G->ad_dcrossbow_smash9);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:509
void ad_dcrossbow_smash9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash9);
	// void() ad_dcrossbow_smash9 =[ $smash10, ad_dcrossbow_smash10 ] {ad_ai_charge(1);};
	self.state (155.0f, G->ad_dcrossbow_smash10);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dcrossbow.qc:510
void ad_dcrossbow_smash10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash10);
	// void() ad_dcrossbow_smash10 =[ $smash12, ad_dcrossbow_smash11 ] {ad_ai_charge(1);};
	self.state (157.0f, G->ad_dcrossbow_smash11);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dcrossbow.qc:511
void ad_dcrossbow_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_smash11);
	// void() ad_dcrossbow_smash11 =[ $smash13, ad_dcrossbow_smash1 ] {ad_dcrossbow_checkmelee();};
	game::self ().state (158.0f, G->ad_dcrossbow_smash1);
	qc::ad_dcrossbow_checkmelee ();
}

// ad/ad_mon_dcrossbow.qc:515
void ad_dcrossbow_melee (Ent self)
{
	const FnFrame frame (fnum::ad_dcrossbow_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dcrossbow_slice1();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_dcrossbow_slice1 (self);
		// };
		return;
	}
	// else { ad_dcrossbow_smash1(); self.ad_meleeattack = 0; }
	qc::ad_dcrossbow_smash1 (self);
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dcrossbow.qc:524
void ad_dcrossbow_checkmelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkmelee);
	float t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) ad_ai_run(0);
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		qc::ad_ai_run (0.0f);
		// };
		return;
	}
	// if (!ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	if (!QI (t0))
	{
		// self.ad_attack_chance = -1; // Start with higher percentage
		game::self ().set (&qfields::ad_attack_chance, -1.0f);
		// ad_dcrossbow_ready1();   // Raise up crossbow ready
		qc::ad_dcrossbow_ready1 (game::self ());
		// };
		return;
	}
	// else ad_dcrossbow_melee();
	qc::ad_dcrossbow_melee (game::self ());
	// };
}

// ad/ad_mon_dcrossbow.qc:542
void ad_dcrossbow_painA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painA1);
	// void() ad_dcrossbow_painA1 =[ $painA1,  ad_dcrossbow_painA2 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	self.state (209.0f, G->ad_dcrossbow_painA2);
	self.set (&qfields::ad_weaponstate, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:543
void ad_dcrossbow_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painA2);
	// void() ad_dcrossbow_painA2 =[ $painA2,  ad_dcrossbow_painA3 ] {};
	game::self ().state (210.0f, G->ad_dcrossbow_painA3);
}

// ad/ad_mon_dcrossbow.qc:544
void ad_dcrossbow_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painA3);
	// void() ad_dcrossbow_painA3 =[ $painA3,  ad_dcrossbow_painA4 ] {};
	game::self ().state (211.0f, G->ad_dcrossbow_painA4);
}

// ad/ad_mon_dcrossbow.qc:545
void ad_dcrossbow_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painA4);
	// void() ad_dcrossbow_painA4 =[ $painA4,  ad_dcrossbow_painA5 ] {};
	game::self ().state (212.0f, G->ad_dcrossbow_painA5);
}

// ad/ad_mon_dcrossbow.qc:546
void ad_dcrossbow_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painA5);
	// void() ad_dcrossbow_painA5 =[ $painA5,  ad_dcrossbow_run1 ] {};
	game::self ().state (213.0f, G->ad_dcrossbow_run1);
}

// ad/ad_mon_dcrossbow.qc:548
void ad_dcrossbow_painD1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD1);
	// void() ad_dcrossbow_painD1 =[ $painD1,  ad_dcrossbow_painD2 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	self.state (214.0f, G->ad_dcrossbow_painD2);
	self.set (&qfields::ad_weaponstate, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:549
void ad_dcrossbow_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD2);
	// void() ad_dcrossbow_painD2 =[ $painD2,  ad_dcrossbow_painD3 ] {};
	game::self ().state (215.0f, G->ad_dcrossbow_painD3);
}

// ad/ad_mon_dcrossbow.qc:550
void ad_dcrossbow_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD3);
	// void() ad_dcrossbow_painD3 =[ $painD3,  ad_dcrossbow_painD4 ] {};
	game::self ().state (216.0f, G->ad_dcrossbow_painD4);
}

// ad/ad_mon_dcrossbow.qc:551
void ad_dcrossbow_painD4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD4);
	// void() ad_dcrossbow_painD4 =[ $painD4,  ad_dcrossbow_painD5 ] {ad_monster_footstep(ad_FALSE);};
	self.state (217.0f, G->ad_dcrossbow_painD5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:552
void ad_dcrossbow_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD5);
	// void() ad_dcrossbow_painD5 =[ $painD5,  ad_dcrossbow_painD6 ] {};
	game::self ().state (218.0f, G->ad_dcrossbow_painD6);
}

// ad/ad_mon_dcrossbow.qc:553
void ad_dcrossbow_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD6);
	// void() ad_dcrossbow_painD6 =[ $painD6,  ad_dcrossbow_painD7 ] {};
	game::self ().state (219.0f, G->ad_dcrossbow_painD7);
}

// ad/ad_mon_dcrossbow.qc:554
void ad_dcrossbow_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD7);
	// void() ad_dcrossbow_painD7 =[ $painD7,  ad_dcrossbow_painD8 ] {};
	game::self ().state (220.0f, G->ad_dcrossbow_painD8);
}

// ad/ad_mon_dcrossbow.qc:555
void ad_dcrossbow_painD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD8);
	// void() ad_dcrossbow_painD8 =[ $painD8,  ad_dcrossbow_painD9 ] {ad_monster_footstep(ad_FALSE);};
	self.state (221.0f, G->ad_dcrossbow_painD9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:556
void ad_dcrossbow_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD9);
	// void() ad_dcrossbow_painD9 =[ $painD9,  ad_dcrossbow_painD10 ] {};
	game::self ().state (222.0f, G->ad_dcrossbow_painD10);
}

// ad/ad_mon_dcrossbow.qc:557
void ad_dcrossbow_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD10);
	// void() ad_dcrossbow_painD10=[ $painD10,  ad_dcrossbow_painD11 ] {};
	game::self ().state (223.0f, G->ad_dcrossbow_painD11);
}

// ad/ad_mon_dcrossbow.qc:558
void ad_dcrossbow_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_painD11);
	// void() ad_dcrossbow_painD11=[ $painD11,  ad_dcrossbow_run1 ] {};
	game::self ().state (224.0f, G->ad_dcrossbow_run1);
}

// ad/ad_mon_dcrossbow.qc:561
void ad_dcrossbow_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_pain);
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
			// if (random() < 0.85) ad_dcrossbow_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_dcrossbow_painA1 (self);
				// else {
				return;
			}
			// ad_dcrossbow_painD1 ();   // Cool stumble, hand over mouth
			qc::ad_dcrossbow_painD1 (self);
			// self.ad_pain_finished = time + 2; // long animation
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
			// ad_dcrossbow_painD1 ();
			qc::ad_dcrossbow_painD1 (self);
		}
		// };
	}
}

// ad/ad_mon_dcrossbow.qc:586
void ad_dcrossbow_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die1);
	// void() ad_dcrossbow_die1 =[ $death1, ad_dcrossbow_die2 ] {ad_ai_forward(10);};
	self.state (225.0f, G->ad_dcrossbow_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dcrossbow.qc:587
void ad_dcrossbow_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die2);
	// void() ad_dcrossbow_die2 =[ $death2, ad_dcrossbow_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (226.0f, G->ad_dcrossbow_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dcrossbow.qc:588
void ad_dcrossbow_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die3);
	// void() ad_dcrossbow_die3 =[ $death3, ad_dcrossbow_die4 ] {ad_monster_check_gib();
	game::self ().state (227.0f, G->ad_dcrossbow_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dcrossbow.qc:590
void ad_dcrossbow_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die4);
	// void() ad_dcrossbow_die4 =[ $death4, ad_dcrossbow_die5 ] {};
	game::self ().state (228.0f, G->ad_dcrossbow_die5);
}

// ad/ad_mon_dcrossbow.qc:591
void ad_dcrossbow_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die5);
	// void() ad_dcrossbow_die5 =[ $death5, ad_dcrossbow_die6 ] {};
	game::self ().state (229.0f, G->ad_dcrossbow_die6);
}

// ad/ad_mon_dcrossbow.qc:592
void ad_dcrossbow_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die6);
	// void() ad_dcrossbow_die6 =[ $death6, ad_dcrossbow_die7 ] {};
	game::self ().state (230.0f, G->ad_dcrossbow_die7);
}

// ad/ad_mon_dcrossbow.qc:593
void ad_dcrossbow_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die7);
	// void() ad_dcrossbow_die7 =[ $death7, ad_dcrossbow_die8 ] {};
	game::self ().state (231.0f, G->ad_dcrossbow_die8);
}

// ad/ad_mon_dcrossbow.qc:594
void ad_dcrossbow_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die8);
	// void() ad_dcrossbow_die8 =[ $death8, ad_dcrossbow_die9 ] {ad_ai_forward(10);
	self.state (232.0f, G->ad_dcrossbow_die9);
	qc::ad_ai_forward (self, 10.0f);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:596
void ad_dcrossbow_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die9);
	// void() ad_dcrossbow_die9 =[ $death9, ad_dcrossbow_die10 ] {ad_ai_forward(11);};
	self.state (233.0f, G->ad_dcrossbow_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dcrossbow.qc:597
void ad_dcrossbow_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die10);
	// void() ad_dcrossbow_die10 =[ $death10, ad_dcrossbow_die11 ] {ad_monster_death_postcheck();};
	self.state (234.0f, G->ad_dcrossbow_die11);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dcrossbow.qc:598
void ad_dcrossbow_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die11);
	// void() ad_dcrossbow_die11 =[ $death11, ad_dcrossbow_die11 ] {ad_monster_deadbody_check();};
	self.state (235.0f, G->ad_dcrossbow_die11);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dcrossbow.qc:600
void ad_dcrossbow_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb1);
	// void() ad_dcrossbow_dieb1 =[ $deathb1, ad_dcrossbow_dieb2 ] {};
	game::self ().state (236.0f, G->ad_dcrossbow_dieb2);
}

// ad/ad_mon_dcrossbow.qc:601
void ad_dcrossbow_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb2);
	// void() ad_dcrossbow_dieb2 =[ $deathb2, ad_dcrossbow_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (237.0f, G->ad_dcrossbow_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dcrossbow.qc:602
void ad_dcrossbow_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb3);
	// void() ad_dcrossbow_dieb3 =[ $deathb3, ad_dcrossbow_dieb4 ] {ad_monster_check_gib();
	game::self ().state (238.0f, G->ad_dcrossbow_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:604
void ad_dcrossbow_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb4);
	// void() ad_dcrossbow_dieb4 =[ $deathb4, ad_dcrossbow_dieb5 ] {};
	game::self ().state (239.0f, G->ad_dcrossbow_dieb5);
}

// ad/ad_mon_dcrossbow.qc:605
void ad_dcrossbow_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb5);
	// void() ad_dcrossbow_dieb5 =[ $deathb5, ad_dcrossbow_dieb6 ] {};
	game::self ().state (240.0f, G->ad_dcrossbow_dieb6);
}

// ad/ad_mon_dcrossbow.qc:606
void ad_dcrossbow_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb6);
	// void() ad_dcrossbow_dieb6 =[ $deathb6, ad_dcrossbow_dieb7 ] {};
	game::self ().state (241.0f, G->ad_dcrossbow_dieb7);
}

// ad/ad_mon_dcrossbow.qc:607
void ad_dcrossbow_dieb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb7);
	// void() ad_dcrossbow_dieb7 =[ $deathb7, ad_dcrossbow_dieb8 ] {
	self.state (242.0f, G->ad_dcrossbow_dieb8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:609
void ad_dcrossbow_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb8);
	// void() ad_dcrossbow_dieb8 =[ $deathb8, ad_dcrossbow_dieb9 ] {};
	game::self ().state (243.0f, G->ad_dcrossbow_dieb9);
}

// ad/ad_mon_dcrossbow.qc:610
void ad_dcrossbow_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb9);
	// void() ad_dcrossbow_dieb9 =[ $deathb9, ad_dcrossbow_dieb10 ] {};
	game::self ().state (244.0f, G->ad_dcrossbow_dieb10);
}

// ad/ad_mon_dcrossbow.qc:611
void ad_dcrossbow_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb10);
	// void() ad_dcrossbow_dieb10 =[ $deathb10, ad_dcrossbow_dieb11 ] {};
	game::self ().state (245.0f, G->ad_dcrossbow_dieb11);
}

// ad/ad_mon_dcrossbow.qc:612
void ad_dcrossbow_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb11);
	// void() ad_dcrossbow_dieb11 =[ $deathb11, ad_dcrossbow_dieb12 ] {};
	game::self ().state (246.0f, G->ad_dcrossbow_dieb12);
}

// ad/ad_mon_dcrossbow.qc:613
void ad_dcrossbow_dieb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb12);
	// void() ad_dcrossbow_dieb12 =[ $deathb12, ad_dcrossbow_dieb13 ] {};
	game::self ().state (247.0f, G->ad_dcrossbow_dieb13);
}

// ad/ad_mon_dcrossbow.qc:614
void ad_dcrossbow_dieb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb13);
	// void() ad_dcrossbow_dieb13 =[ $deathb13, ad_dcrossbow_dieb14 ] {};
	game::self ().state (248.0f, G->ad_dcrossbow_dieb14);
}

// ad/ad_mon_dcrossbow.qc:615
void ad_dcrossbow_dieb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb14);
	// void() ad_dcrossbow_dieb14 =[ $deathb14, ad_dcrossbow_dieb15 ] {};
	game::self ().state (249.0f, G->ad_dcrossbow_dieb15);
}

// ad/ad_mon_dcrossbow.qc:616
void ad_dcrossbow_dieb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb15);
	// void() ad_dcrossbow_dieb15 =[ $deathb15, ad_dcrossbow_dieb16 ] {};
	game::self ().state (250.0f, G->ad_dcrossbow_dieb16);
}

// ad/ad_mon_dcrossbow.qc:617
void ad_dcrossbow_dieb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb16);
	// void() ad_dcrossbow_dieb16 =[ $deathb16, ad_dcrossbow_dieb17 ] {};
	game::self ().state (251.0f, G->ad_dcrossbow_dieb17);
}

// ad/ad_mon_dcrossbow.qc:618
void ad_dcrossbow_dieb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb17);
	// void() ad_dcrossbow_dieb17 =[ $deathb17, ad_dcrossbow_dieb18 ] {};
	game::self ().state (252.0f, G->ad_dcrossbow_dieb18);
}

// ad/ad_mon_dcrossbow.qc:619
void ad_dcrossbow_dieb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb18);
	// void() ad_dcrossbow_dieb18 =[ $deathb18, ad_dcrossbow_dieb19 ] {};
	game::self ().state (253.0f, G->ad_dcrossbow_dieb19);
}

// ad/ad_mon_dcrossbow.qc:620
void ad_dcrossbow_dieb19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb19);
	// void() ad_dcrossbow_dieb19 =[ $deathb19, ad_dcrossbow_dieb20 ] {ad_monster_death_postcheck();};
	self.state (254.0f, G->ad_dcrossbow_dieb20);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dcrossbow.qc:621
void ad_dcrossbow_dieb20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_dieb20);
	// void() ad_dcrossbow_dieb20 =[ $deathb20, ad_dcrossbow_dieb20 ] {ad_monster_deadbody_check();};
	self.state (255.0f, G->ad_dcrossbow_dieb20);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dcrossbow.qc:624
void ad_dcrossbow_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::knight_kdeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dcrossbow_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dcrossbow_die1 (game::self ());
			// };
			return;
		}
		// else ad_dcrossbow_dieb1 ();
		qc::ad_dcrossbow_dieb1 ();
	}
	// };
}

// ad/ad_mon_dcrossbow.qc:641
void ad_dcrossbow_crossbow_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_crossbow_sound);
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_swipe.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_crossbow_swipe_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dcrossbow.qc:649
void ad_monster_dcrossbow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dcrossbow);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_CROSSBOW)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->FL_CLIENT_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_dcrossbow.mdl";   // crossbow guy
	game::self ().set (&qfields::mdl, qstr::progs_mon_dcrossbow_mdl);
	// self.ad_headmdl = "progs/h_dcrossbow.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dcrossbow_mdl);
	// self.ad_gib1mdl = "progs/w_dcrossbow.mdl";   // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_dcrossbow_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_BOLT1);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT1));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "dknight/dcross_idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::dknight_dcross_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_idle_soundcom = "dknight/dcross_idlecom.wav";
	game::self ().set (&qfields::ad_idle_soundcom, qstr::dknight_dcross_idlecom_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (E (G->self)->ad_idle_soundcom);
	// self.ad_pain_sound = "knight/khurt.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// precache_sound ("weapons/bolt_hit1.wav");
	bi::precache_sound (qstr::weapons_bolt_hit1_wav);
	// precache_sound ("weapons/bolt_hit2.wav");
	bi::precache_sound (qstr::weapons_bolt_hit2_wav);
	// precache_sound ("weapons/bolt_hit3.wav");
	bi::precache_sound (qstr::weapons_bolt_hit3_wav);
	// precache_sound ("weapons/bolt_hit4.wav");
	bi::precache_sound (qstr::weapons_bolt_hit4_wav);
	// precache_sound ("weapons/crossbow_fire.wav");
	bi::precache_sound (qstr::weapons_crossbow_fire_wav);
	// precache_sound ("weapons/crossbow_swipe.wav");
	bi::precache_sound (qstr::weapons_crossbow_swipe_wav);
	// self.ad_meleehitsound = "weapons/crossbow_hit1.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::weapons_crossbow_hit1_wav);
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (E (G->self)->ad_meleehitsound);
	// self.ad_sight_sound = "weapons/crossbow_rdy.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::weapons_crossbow_rdy_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_BOLT2); // Green poison bolt
		bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT2));
		// self.skin = self.ad_exactskin = 1;  // Greener Green+++ Skin!?!
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = -25;    // Can be gib from a rocket/grenade
	game::self ().set (&qfields::ad_gibhealth, -25.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_longanim = ad_TRUE;
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Maintain crossbow state
	game::self ().set (&qfields::ad_weaponstate, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	game::self ().set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '20 12 28'; // Where to fire bolt from
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 12.0f, 28.0f));
	// self.ad_deathstring = " was skewered by a Crossbow Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_skewered_by_a_crossbow_knight);
	// if (self.spawnflags & ad_MON_DCROSSSNIPER)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_enemymaxdist = ad_TRUE;
		game::self ().set (&qfields::ad_enemymaxdist, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DCrossCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DCrossCheckAttack);
	// self.ad_th_stand = ad_dcrossbow_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dcrossbow_stand1);
	// self.ad_th_walk = ad_dcrossbow_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dcrossbow_walk1);
	// self.ad_th_run = ad_dcrossbow_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dcrossbow_run1);
	// self.ad_th_melee = ad_dcrossbow_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_dcrossbow_melee);
	// self.ad_th_missile = ad_dcrossbow_ready1;
	game::self ().set (&qfields::ad_th_missile, G->ad_dcrossbow_ready1);
	// self.ad_th_slide = ad_dcrossbow_checkslide;
	game::self ().set (&qfields::ad_th_slide, G->ad_dcrossbow_checkslide);
	// self.ad_th_pain = ad_dcrossbow_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dcrossbow_pain);
	// self.ad_th_die = ad_dcrossbow_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dcrossbow_die);
	// self.ad_classtype = ad_CT_MONDCROSS;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDCROSS);
	// self.ad_classgroup = ad_CG_KNIGHT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_KNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ADKnightBoltSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADKnightBoltSpeed ();
}
void ad_dcrossbow_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA19 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA20 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA21 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standA22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standA22 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB19 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standB20 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standC19 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD19 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD20 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD21 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD22 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD23 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD24 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD25 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD26 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD27 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD28 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD29 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standD30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standD30 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE19 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE20 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standE21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standE21 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_standF11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_standF11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stand10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_walk14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_run6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_stop2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_stop7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_stop7 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_shot (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire2 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire3 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire15 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire20 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire22 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire24 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_fire26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire26 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire28 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_fire30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_fire30 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_checkattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkattack ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slide8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slide8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup3 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup5 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup6 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slideup7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup7 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_checkslide ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkslide ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_hold6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_hold6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_ready1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_ready2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_ready3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready3 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_ready4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_ready5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready5 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_ready6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready6 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_ready7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_ready7 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slice1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slice2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice2 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slice3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice3 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slice4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_slice10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice10 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_slice11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_slice11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash9 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash10 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_smash11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_checkmelee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkmelee ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painA1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painA2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painA3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painA4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painA5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD4 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_painD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_painD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_painD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_painD11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dcrossbow_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die7 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die10 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb1 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb2 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb3 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb4 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb5 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb6 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb7 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb8 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb9 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb10 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb11 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb12 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb13 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb14 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb15 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb16 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb17 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb18 ();
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb19 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_dieb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb20 (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die ();
	QCPP_DONEG ();
}
void ad_dcrossbow_crossbow_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_crossbow_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dcrossbow ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dcrossbow ();
	QCPP_DONEG ();
}
} // namespace qct
