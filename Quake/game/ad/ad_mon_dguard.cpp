// ad_mon_dguard.cpp -- the game code of QuakeC's ad/ad_mon_dguard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dguard.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dguard.h"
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
constexpr int ad_dguard_standA1 = 13870;
constexpr int ad_dguard_standA2 = 13871;
constexpr int ad_dguard_standA3 = 13872;
constexpr int ad_dguard_standA4 = 13873;
constexpr int ad_dguard_standA5 = 13874;
constexpr int ad_dguard_standA6 = 13875;
constexpr int ad_dguard_standA7 = 13876;
constexpr int ad_dguard_standA8 = 13877;
constexpr int ad_dguard_standA9 = 13878;
constexpr int ad_dguard_standA10 = 13879;
constexpr int ad_dguard_standA11 = 13880;
constexpr int ad_dguard_standA12 = 13881;
constexpr int ad_dguard_standB1 = 13882;
constexpr int ad_dguard_standB2 = 13883;
constexpr int ad_dguard_standB3 = 13884;
constexpr int ad_dguard_standB4 = 13885;
constexpr int ad_dguard_standB5 = 13886;
constexpr int ad_dguard_standB6 = 13887;
constexpr int ad_dguard_standB7 = 13888;
constexpr int ad_dguard_standB8 = 13889;
constexpr int ad_dguard_standB9 = 13890;
constexpr int ad_dguard_standB10 = 13891;
constexpr int ad_dguard_standB11 = 13892;
constexpr int ad_dguard_standB12 = 13893;
constexpr int ad_dguard_standB13 = 13894;
constexpr int ad_dguard_standB14 = 13895;
constexpr int ad_dguard_standB15 = 13896;
constexpr int ad_dguard_standB16 = 13897;
constexpr int ad_dguard_standB17 = 13898;
constexpr int ad_dguard_standB18 = 13899;
constexpr int ad_dguard_standB19 = 13900;
constexpr int ad_dguard_standB20 = 13901;
constexpr int ad_dguard_standB21 = 13902;
constexpr int ad_dguard_standB22 = 13903;
constexpr int ad_dguard_standB23 = 13904;
constexpr int ad_dguard_standB24 = 13905;
constexpr int ad_dguard_standC1 = 13906;
constexpr int ad_dguard_standC2 = 13907;
constexpr int ad_dguard_standC3 = 13908;
constexpr int ad_dguard_standC4 = 13909;
constexpr int ad_dguard_standC5 = 13910;
constexpr int ad_dguard_standC6 = 13911;
constexpr int ad_dguard_standC7 = 13912;
constexpr int ad_dguard_standC8 = 13913;
constexpr int ad_dguard_standC9 = 13914;
constexpr int ad_dguard_standC10 = 13915;
constexpr int ad_dguard_standC11 = 13916;
constexpr int ad_dguard_standC12 = 13917;
constexpr int ad_dguard_standC13 = 13918;
constexpr int ad_dguard_standC14 = 13919;
constexpr int ad_dguard_standC15 = 13920;
constexpr int ad_dguard_standC16 = 13921;
constexpr int ad_dguard_standC17 = 13922;
constexpr int ad_dguard_standC18 = 13923;
constexpr int ad_dguard_standC19 = 13924;
constexpr int ad_dguard_standC20 = 13925;
constexpr int ad_dguard_standC21 = 13926;
constexpr int ad_dguard_standC22 = 13927;
constexpr int ad_dguard_standC23 = 13928;
constexpr int ad_dguard_standC24 = 13929;
constexpr int ad_dguard_standD1 = 13930;
constexpr int ad_dguard_standD2 = 13931;
constexpr int ad_dguard_standD3 = 13932;
constexpr int ad_dguard_standD4 = 13933;
constexpr int ad_dguard_standD5 = 13934;
constexpr int ad_dguard_standD6 = 13935;
constexpr int ad_dguard_standD7 = 13936;
constexpr int ad_dguard_standD8 = 13937;
constexpr int ad_dguard_standD9 = 13938;
constexpr int ad_dguard_standD10 = 13939;
constexpr int ad_dguard_standD11 = 13940;
constexpr int ad_dguard_standD12 = 13941;
constexpr int ad_dguard_standD13 = 13942;
constexpr int ad_dguard_standD14 = 13943;
constexpr int ad_dguard_standD15 = 13944;
constexpr int ad_dguard_standD16 = 13945;
constexpr int ad_dguard_standD17 = 13946;
constexpr int ad_dguard_standD18 = 13947;
constexpr int ad_dguard_standD19 = 13948;
constexpr int ad_dguard_standD20 = 13949;
constexpr int ad_dguard_standD21 = 13950;
constexpr int ad_dguard_standD22 = 13951;
constexpr int ad_dguard_standD23 = 13952;
constexpr int ad_dguard_stand1 = 13953;
constexpr int ad_dguard_stand2 = 13954;
constexpr int ad_dguard_stand3 = 13955;
constexpr int ad_dguard_stand4 = 13956;
constexpr int ad_dguard_stand5 = 13957;
constexpr int ad_dguard_stand6 = 13958;
constexpr int ad_dguard_stand7 = 13959;
constexpr int ad_dguard_stand8 = 13960;
constexpr int ad_dguard_stand9 = 13961;
constexpr int ad_dguard_stand10 = 13962;
constexpr int ad_dguard_stand11 = 13963;
constexpr int ad_dguard_stand12 = 13964;
constexpr int ad_dguard_walk1 = 13965;
constexpr int ad_dguard_walk2 = 13966;
constexpr int ad_dguard_walk3 = 13967;
constexpr int ad_dguard_walk4 = 13968;
constexpr int ad_dguard_walk5 = 13969;
constexpr int ad_dguard_walk6 = 13970;
constexpr int ad_dguard_walk7 = 13971;
constexpr int ad_dguard_walk8 = 13972;
constexpr int ad_dguard_walk9 = 13973;
constexpr int ad_dguard_walk10 = 13974;
constexpr int ad_dguard_walk11 = 13975;
constexpr int ad_dguard_walk12 = 13976;
constexpr int ad_dguard_walk13 = 13977;
constexpr int ad_dguard_walk14 = 13978;
constexpr int ad_dguard_run1 = 13979;
constexpr int ad_dguard_run2 = 13980;
constexpr int ad_dguard_run3 = 13981;
constexpr int ad_dguard_run4 = 13982;
constexpr int ad_dguard_run5 = 13983;
constexpr int ad_dguard_run6 = 13984;
constexpr int ad_dguard_runatk1 = 13985;
constexpr int ad_dguard_runatk2 = 13986;
constexpr int ad_dguard_runatk3 = 13987;
constexpr int ad_dguard_runatk4 = 13988;
constexpr int ad_dguard_runatk5 = 13989;
constexpr int ad_dguard_runatk6 = 13990;
constexpr int ad_dguard_runatk7 = 13991;
constexpr int ad_dguard_runatk8 = 13992;
constexpr int ad_dguard_runatk9 = 13993;
constexpr int ad_dguard_runatk10 = 13994;
constexpr int ad_dguard_runatk11 = 13995;
constexpr int ad_dguard_runatkB1 = 13996;
constexpr int ad_dguard_runatkB2 = 13997;
constexpr int ad_dguard_runatkB3 = 13998;
constexpr int ad_dguard_runatkB4 = 13999;
constexpr int ad_dguard_runatkB5 = 14000;
constexpr int ad_dguard_runatkB6 = 14001;
constexpr int ad_dguard_runatkB7 = 14002;
constexpr int ad_dguard_runatkB8 = 14003;
constexpr int ad_dguard_runatkB9 = 14004;
constexpr int ad_dguard_runatkB10 = 14005;
constexpr int ad_dguard_runatkB11 = 14006;
constexpr int ad_dguard_atk1 = 14007;
constexpr int ad_dguard_atk2 = 14008;
constexpr int ad_dguard_atk3 = 14009;
constexpr int ad_dguard_atk4 = 14010;
constexpr int ad_dguard_atk5 = 14011;
constexpr int ad_dguard_atk6 = 14012;
constexpr int ad_dguard_atk7 = 14013;
constexpr int ad_dguard_atk8 = 14014;
constexpr int ad_dguard_atk9 = 14015;
constexpr int ad_dguard_atk10 = 14016;
constexpr int ad_dguard_atk11 = 14017;
constexpr int ad_dguard_atkB1 = 14018;
constexpr int ad_dguard_atkB2 = 14019;
constexpr int ad_dguard_atkB3 = 14020;
constexpr int ad_dguard_atkB4 = 14021;
constexpr int ad_dguard_atkB5 = 14022;
constexpr int ad_dguard_atkB6 = 14023;
constexpr int ad_dguard_atkB7 = 14024;
constexpr int ad_dguard_atkB8 = 14025;
constexpr int ad_dguard_atkB9 = 14026;
constexpr int ad_dguard_atkB10 = 14027;
constexpr int ad_dguard_atkB11 = 14028;
constexpr int ad_dguard_atkB12 = 14029;
constexpr int ad_dguard_atkB13 = 14030;
constexpr int ad_dguard_atkB14 = 14031;
constexpr int ad_dguard_atkB15 = 14032;
constexpr int ad_dguard_atkB16 = 14033;
constexpr int ad_dguard_atkB17 = 14034;
constexpr int ad_dguard_atkB18 = 14035;
constexpr int ad_dguard_atkB19 = 14036;
constexpr int ad_dguard_atkB20 = 14037;
constexpr int ad_dguard_atkB21 = 14038;
constexpr int ad_dguard_melee = 14039;
constexpr int ad_dguard_painA1 = 14040;
constexpr int ad_dguard_painA2 = 14041;
constexpr int ad_dguard_painA3 = 14042;
constexpr int ad_dguard_painA4 = 14043;
constexpr int ad_dguard_painA5 = 14044;
constexpr int ad_dguard_painD1 = 14045;
constexpr int ad_dguard_painD2 = 14046;
constexpr int ad_dguard_painD3 = 14047;
constexpr int ad_dguard_painD4 = 14048;
constexpr int ad_dguard_painD5 = 14049;
constexpr int ad_dguard_painD6 = 14050;
constexpr int ad_dguard_painD7 = 14051;
constexpr int ad_dguard_painD8 = 14052;
constexpr int ad_dguard_painD9 = 14053;
constexpr int ad_dguard_painD10 = 14054;
constexpr int ad_dguard_painD11 = 14055;
constexpr int ad_dguard_pain = 14056;
constexpr int ad_dguard_dieA1 = 14057;
constexpr int ad_dguard_dieA2 = 14058;
constexpr int ad_dguard_dieA3 = 14059;
constexpr int ad_dguard_dieA4 = 14060;
constexpr int ad_dguard_dieA5 = 14061;
constexpr int ad_dguard_dieA6 = 14062;
constexpr int ad_dguard_dieA7 = 14063;
constexpr int ad_dguard_dieA8 = 14064;
constexpr int ad_dguard_dieA9 = 14065;
constexpr int ad_dguard_dieA10 = 14066;
constexpr int ad_dguard_dieA11 = 14067;
constexpr int ad_dguard_dieA12 = 14068;
constexpr int ad_dguard_dieB1 = 14069;
constexpr int ad_dguard_dieB2 = 14070;
constexpr int ad_dguard_dieB3 = 14071;
constexpr int ad_dguard_dieB4 = 14072;
constexpr int ad_dguard_dieB5 = 14073;
constexpr int ad_dguard_dieB6 = 14074;
constexpr int ad_dguard_dieB7 = 14075;
constexpr int ad_dguard_dieB8 = 14076;
constexpr int ad_dguard_dieB9 = 14077;
constexpr int ad_dguard_dieB10 = 14078;
constexpr int ad_dguard_dieB11 = 14079;
constexpr int ad_dguard_dieB12 = 14080;
constexpr int ad_dguard_dieB13 = 14081;
constexpr int ad_dguard_dieB14 = 14082;
constexpr int ad_dguard_dieB15 = 14083;
constexpr int ad_dguard_dieB16 = 14084;
constexpr int ad_dguard_dieB17 = 14085;
constexpr int ad_dguard_dieB18 = 14086;
constexpr int ad_dguard_dieB19 = 14087;
constexpr int ad_dguard_dieB20 = 14088;
constexpr int ad_dguard_dieC1 = 14089;
constexpr int ad_dguard_dieC2 = 14090;
constexpr int ad_dguard_dieC3 = 14091;
constexpr int ad_dguard_dieC4 = 14092;
constexpr int ad_dguard_dieC5 = 14093;
constexpr int ad_dguard_dieC6 = 14094;
constexpr int ad_dguard_dieC7 = 14095;
constexpr int ad_dguard_dieC8 = 14096;
constexpr int ad_dguard_dieC9 = 14097;
constexpr int ad_dguard_dieC10 = 14098;
constexpr int ad_dguard_dieC11 = 14099;
constexpr int ad_dguard_dieC12 = 14100;
constexpr int ad_dguard_dieC13 = 14101;
constexpr int ad_dguard_dieC14 = 14102;
constexpr int ad_dguard_dieD1 = 14103;
constexpr int ad_dguard_dieD2 = 14104;
constexpr int ad_dguard_dieD3 = 14105;
constexpr int ad_dguard_dieD4 = 14106;
constexpr int ad_dguard_dieD5 = 14107;
constexpr int ad_dguard_dieD6 = 14108;
constexpr int ad_dguard_dieD7 = 14109;
constexpr int ad_dguard_dieD8 = 14110;
constexpr int ad_dguard_dieD9 = 14111;
constexpr int ad_dguard_dieD10 = 14112;
constexpr int ad_dguard_dieD11 = 14113;
constexpr int ad_dguard_dieD12 = 14114;
constexpr int ad_dguard_dieD13 = 14115;
constexpr int ad_dguard_dieD14 = 14116;
constexpr int ad_dguard_dieD15 = 14117;
constexpr int ad_dguard_die = 14118;
constexpr int ad_dguard_sword_sound = 14119;
constexpr int ad_monster_dguard = 14120;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dguard_mdl {68952}; // "progs/h_dguard.mdl"
constexpr game::StrImm progs_mon_dguard_mdl {68951}; // "progs/mon_dguard.mdl"
constexpr game::StrImm progs_w_dguardsword_mdl {68953}; // "progs/w_dguardsword.mdl"
constexpr game::StrImm was_chopped_up_by_a_death {68954}; // " was chopped up by a Death Guard\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_dguard.qc:84
void ad_dguard_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA1);
	// void() ad_dguard_standA1 =[ $standA1, ad_dguard_standA2 ] {
	game::self ().state (12.0f, G->ad_dguard_standA2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:86
void ad_dguard_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA2);
	// void() ad_dguard_standA2 =[ $standA2, ad_dguard_standA3 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_dguard_standA3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:87
void ad_dguard_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA3);
	// void() ad_dguard_standA3 =[ $standA3, ad_dguard_standA4 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_dguard_standA4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:88
void ad_dguard_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA4);
	// void() ad_dguard_standA4 =[ $standA4, ad_dguard_standA5 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_dguard_standA5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:89
void ad_dguard_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA5);
	// void() ad_dguard_standA5 =[ $standA5, ad_dguard_standA6 ] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_dguard_standA6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:90
void ad_dguard_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA6);
	// void() ad_dguard_standA6 =[ $standA6, ad_dguard_standA7 ] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_dguard_standA7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:91
void ad_dguard_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA7);
	// void() ad_dguard_standA7 =[ $standA7, ad_dguard_standA8 ] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_dguard_standA8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:92
void ad_dguard_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA8);
	// void() ad_dguard_standA8 =[ $standA8, ad_dguard_standA9 ] {ad_ai_stand();};
	game::self ().state (19.0f, G->ad_dguard_standA9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:93
void ad_dguard_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA9);
	// void() ad_dguard_standA9 =[ $standA9, ad_dguard_standA10 ] {ad_ai_stand();};
	game::self ().state (20.0f, G->ad_dguard_standA10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:94
void ad_dguard_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA10);
	// void() ad_dguard_standA10 =[ $standA10, ad_dguard_standA11 ] {ad_ai_stand();};
	game::self ().state (21.0f, G->ad_dguard_standA11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:95
void ad_dguard_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA11);
	// void() ad_dguard_standA11 =[ $standA11, ad_dguard_standA12 ] {ad_ai_stand();};
	game::self ().state (22.0f, G->ad_dguard_standA12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:96
void ad_dguard_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standA12);
	// void() ad_dguard_standA12 =[ $standA12, ad_dguard_stand1 ] {ad_ai_stand();};
	game::self ().state (23.0f, G->ad_dguard_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:99
void ad_dguard_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB1);
	// void() ad_dguard_standB1 =[ $standB1, ad_dguard_standB2 ] {
	game::self ().state (24.0f, G->ad_dguard_standB2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:101
void ad_dguard_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB2);
	// void() ad_dguard_standB2 =[ $standB2, ad_dguard_standB3 ] {ad_ai_stand();};
	game::self ().state (25.0f, G->ad_dguard_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:102
void ad_dguard_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB3);
	// void() ad_dguard_standB3 =[ $standB3, ad_dguard_standB4 ] {ad_ai_stand();};
	game::self ().state (26.0f, G->ad_dguard_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:103
void ad_dguard_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB4);
	// void() ad_dguard_standB4 =[ $standB4, ad_dguard_standB5 ] {ad_ai_stand();};
	game::self ().state (27.0f, G->ad_dguard_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:104
void ad_dguard_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB5);
	// void() ad_dguard_standB5 =[ $standB5, ad_dguard_standB6 ] {ad_ai_stand();};
	game::self ().state (28.0f, G->ad_dguard_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:105
void ad_dguard_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB6);
	// void() ad_dguard_standB6 =[ $standB6, ad_dguard_standB7 ] {ad_ai_stand();};
	game::self ().state (29.0f, G->ad_dguard_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:106
void ad_dguard_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB7);
	// void() ad_dguard_standB7 =[ $standB7, ad_dguard_standB8 ] {ad_ai_stand();};
	game::self ().state (30.0f, G->ad_dguard_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:107
void ad_dguard_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB8);
	// void() ad_dguard_standB8 =[ $standB8, ad_dguard_standB9 ] {ad_ai_stand();};
	game::self ().state (31.0f, G->ad_dguard_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:108
void ad_dguard_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB9);
	// void() ad_dguard_standB9 =[ $standB9, ad_dguard_standB10 ] {ad_ai_stand();};
	game::self ().state (32.0f, G->ad_dguard_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:109
void ad_dguard_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB10);
	// void() ad_dguard_standB10 =[ $standB10, ad_dguard_standB11 ] {ad_ai_stand();};
	game::self ().state (33.0f, G->ad_dguard_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:110
void ad_dguard_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB11);
	// void() ad_dguard_standB11 =[ $standB11, ad_dguard_standB12 ] {ad_ai_stand();};
	game::self ().state (34.0f, G->ad_dguard_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:111
void ad_dguard_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB12);
	// void() ad_dguard_standB12 =[ $standB12, ad_dguard_standB13 ] {ad_ai_stand();};
	game::self ().state (35.0f, G->ad_dguard_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:112
void ad_dguard_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB13);
	// void() ad_dguard_standB13 =[ $standB13, ad_dguard_standB14 ] {ad_ai_stand();};
	game::self ().state (36.0f, G->ad_dguard_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:113
void ad_dguard_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB14);
	// void() ad_dguard_standB14 =[ $standB14, ad_dguard_standB15 ] {ad_ai_stand();};
	game::self ().state (37.0f, G->ad_dguard_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:114
void ad_dguard_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB15);
	// void() ad_dguard_standB15 =[ $standB15, ad_dguard_standB16 ] {ad_ai_stand();};
	game::self ().state (38.0f, G->ad_dguard_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:115
void ad_dguard_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB16);
	// void() ad_dguard_standB16 =[ $standB16, ad_dguard_standB17 ] {ad_ai_stand();};
	game::self ().state (39.0f, G->ad_dguard_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:116
void ad_dguard_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB17);
	// void() ad_dguard_standB17 =[ $standB17, ad_dguard_standB18 ] {ad_ai_stand();};
	game::self ().state (40.0f, G->ad_dguard_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:117
void ad_dguard_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB18);
	// void() ad_dguard_standB18 =[ $standB18, ad_dguard_standB19 ] {ad_ai_stand();};
	game::self ().state (41.0f, G->ad_dguard_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:118
void ad_dguard_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB19);
	// void() ad_dguard_standB19 =[ $standB19, ad_dguard_standB20 ] {ad_ai_stand();};
	game::self ().state (42.0f, G->ad_dguard_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:119
void ad_dguard_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB20);
	// void() ad_dguard_standB20 =[ $standB20, ad_dguard_standB21 ] {ad_ai_stand();};
	game::self ().state (43.0f, G->ad_dguard_standB21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:120
void ad_dguard_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB21);
	// void() ad_dguard_standB21 =[ $standB21, ad_dguard_standB22 ] {ad_ai_stand();};
	game::self ().state (44.0f, G->ad_dguard_standB22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:121
void ad_dguard_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB22);
	// void() ad_dguard_standB22 =[ $standB22, ad_dguard_standB23 ] {ad_ai_stand();};
	game::self ().state (45.0f, G->ad_dguard_standB23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:122
void ad_dguard_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB23);
	// void() ad_dguard_standB23 =[ $standB23, ad_dguard_standB24 ] {ad_ai_stand();};
	game::self ().state (46.0f, G->ad_dguard_standB24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:123
void ad_dguard_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standB24);
	// void() ad_dguard_standB24 =[ $standB24, ad_dguard_stand1 ] {ad_ai_stand();};
	game::self ().state (47.0f, G->ad_dguard_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:126
void ad_dguard_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC1);
	// void() ad_dguard_standC1 =[ $standC1, ad_dguard_standC2 ] {
	game::self ().state (48.0f, G->ad_dguard_standC2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:128
void ad_dguard_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC2);
	// void() ad_dguard_standC2 =[ $standC2, ad_dguard_standC3 ] {ad_ai_stand();};
	game::self ().state (49.0f, G->ad_dguard_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:129
void ad_dguard_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC3);
	// void() ad_dguard_standC3 =[ $standC3, ad_dguard_standC4 ] {ad_ai_stand();};
	game::self ().state (50.0f, G->ad_dguard_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:130
void ad_dguard_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC4);
	// void() ad_dguard_standC4 =[ $standC4, ad_dguard_standC5 ] {ad_ai_stand();};
	game::self ().state (51.0f, G->ad_dguard_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:131
void ad_dguard_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC5);
	// void() ad_dguard_standC5 =[ $standC5, ad_dguard_standC6 ] {ad_ai_stand();};
	game::self ().state (52.0f, G->ad_dguard_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:132
void ad_dguard_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC6);
	// void() ad_dguard_standC6 =[ $standC6, ad_dguard_standC7 ] {ad_ai_stand();};
	game::self ().state (53.0f, G->ad_dguard_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:133
void ad_dguard_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC7);
	// void() ad_dguard_standC7 =[ $standC7, ad_dguard_standC8 ] {ad_ai_stand();};
	game::self ().state (54.0f, G->ad_dguard_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:134
void ad_dguard_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC8);
	// void() ad_dguard_standC8 =[ $standC8, ad_dguard_standC9 ] {ad_ai_stand();};
	game::self ().state (55.0f, G->ad_dguard_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:135
void ad_dguard_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC9);
	// void() ad_dguard_standC9 =[ $standC9, ad_dguard_standC10 ] {ad_ai_stand();};
	game::self ().state (56.0f, G->ad_dguard_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:136
void ad_dguard_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC10);
	// void() ad_dguard_standC10 =[ $standC10, ad_dguard_standC11 ] {ad_ai_stand();};
	game::self ().state (57.0f, G->ad_dguard_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:137
void ad_dguard_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC11);
	// void() ad_dguard_standC11 =[ $standC11, ad_dguard_standC12 ] {ad_ai_stand();};
	game::self ().state (58.0f, G->ad_dguard_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:138
void ad_dguard_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC12);
	// void() ad_dguard_standC12 =[ $standC12, ad_dguard_standC13 ] {ad_ai_stand();};
	game::self ().state (59.0f, G->ad_dguard_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:139
void ad_dguard_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC13);
	// void() ad_dguard_standC13 =[ $standC13, ad_dguard_standC14 ] {ad_ai_stand();};
	game::self ().state (60.0f, G->ad_dguard_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:140
void ad_dguard_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC14);
	// void() ad_dguard_standC14 =[ $standC14, ad_dguard_standC15 ] {ad_ai_stand();};
	game::self ().state (61.0f, G->ad_dguard_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:141
void ad_dguard_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC15);
	// void() ad_dguard_standC15 =[ $standC15, ad_dguard_standC16 ] {ad_ai_stand();};
	game::self ().state (62.0f, G->ad_dguard_standC16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:142
void ad_dguard_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC16);
	// void() ad_dguard_standC16 =[ $standC16, ad_dguard_standC17 ] {ad_ai_stand();};
	game::self ().state (63.0f, G->ad_dguard_standC17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:143
void ad_dguard_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC17);
	// void() ad_dguard_standC17 =[ $standC17, ad_dguard_standC18 ] {ad_ai_stand();};
	game::self ().state (64.0f, G->ad_dguard_standC18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:144
void ad_dguard_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC18);
	// void() ad_dguard_standC18 =[ $standC18, ad_dguard_standC19 ] {ad_ai_stand();};
	game::self ().state (65.0f, G->ad_dguard_standC19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:145
void ad_dguard_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC19);
	// void() ad_dguard_standC19 =[ $standC19, ad_dguard_standC20 ] {ad_ai_stand();};
	game::self ().state (66.0f, G->ad_dguard_standC20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:146
void ad_dguard_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC20);
	// void() ad_dguard_standC20 =[ $standC20, ad_dguard_standC21 ] {ad_ai_stand();};
	game::self ().state (67.0f, G->ad_dguard_standC21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:147
void ad_dguard_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC21);
	// void() ad_dguard_standC21 =[ $standC21, ad_dguard_standC22 ] {ad_ai_stand();};
	game::self ().state (68.0f, G->ad_dguard_standC22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:148
void ad_dguard_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC22);
	// void() ad_dguard_standC22 =[ $standC22, ad_dguard_standC23 ] {ad_ai_stand();};
	game::self ().state (69.0f, G->ad_dguard_standC23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:149
void ad_dguard_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC23);
	// void() ad_dguard_standC23 =[ $standC23, ad_dguard_standC24 ] {ad_ai_stand();};
	game::self ().state (70.0f, G->ad_dguard_standC24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:150
void ad_dguard_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standC24);
	// void() ad_dguard_standC24 =[ $standC24, ad_dguard_stand1 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_dguard_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:153
void ad_dguard_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD1);
	// void() ad_dguard_standD1 =[ $standD1, ad_dguard_standD2 ] {
	game::self ().state (72.0f, G->ad_dguard_standD2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:155
void ad_dguard_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD2);
	// void() ad_dguard_standD2 =[ $standD2, ad_dguard_standD3 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_dguard_standD3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:156
void ad_dguard_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD3);
	// void() ad_dguard_standD3 =[ $standD3, ad_dguard_standD4 ] {ad_ai_stand();};
	game::self ().state (74.0f, G->ad_dguard_standD4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:157
void ad_dguard_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD4);
	// void() ad_dguard_standD4 =[ $standD4, ad_dguard_standD5 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_dguard_standD5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:158
void ad_dguard_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD5);
	// void() ad_dguard_standD5 =[ $standD5, ad_dguard_standD6 ] {ad_ai_stand();};
	game::self ().state (76.0f, G->ad_dguard_standD6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:159
void ad_dguard_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD6);
	// void() ad_dguard_standD6 =[ $standD6, ad_dguard_standD7 ] {ad_ai_stand();};
	game::self ().state (77.0f, G->ad_dguard_standD7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:160
void ad_dguard_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD7);
	// void() ad_dguard_standD7 =[ $standD7, ad_dguard_standD8 ] {ad_ai_stand();};
	game::self ().state (78.0f, G->ad_dguard_standD8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:161
void ad_dguard_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD8);
	// void() ad_dguard_standD8 =[ $standD8, ad_dguard_standD9 ] {ad_ai_stand();};
	game::self ().state (79.0f, G->ad_dguard_standD9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:162
void ad_dguard_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD9);
	// void() ad_dguard_standD9 =[ $standD9, ad_dguard_standD10 ] {ad_ai_stand();};
	game::self ().state (80.0f, G->ad_dguard_standD10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:163
void ad_dguard_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD10);
	// void() ad_dguard_standD10 =[ $standD10, ad_dguard_standD11 ] {ad_ai_stand();};
	game::self ().state (81.0f, G->ad_dguard_standD11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:164
void ad_dguard_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD11);
	// void() ad_dguard_standD11 =[ $standD11, ad_dguard_standD12 ] {ad_ai_stand();};
	game::self ().state (82.0f, G->ad_dguard_standD12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:165
void ad_dguard_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD12);
	// void() ad_dguard_standD12 =[ $standD12, ad_dguard_standD13 ] {ad_ai_stand();};
	game::self ().state (83.0f, G->ad_dguard_standD13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:166
void ad_dguard_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD13);
	// void() ad_dguard_standD13 =[ $standD13, ad_dguard_standD14 ] {ad_ai_stand();};
	game::self ().state (84.0f, G->ad_dguard_standD14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:167
void ad_dguard_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD14);
	// void() ad_dguard_standD14 =[ $standD14, ad_dguard_standD15 ] {ad_ai_stand();};
	game::self ().state (85.0f, G->ad_dguard_standD15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:168
void ad_dguard_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD15);
	// void() ad_dguard_standD15 =[ $standD15, ad_dguard_standD16 ] {ad_ai_stand();};
	game::self ().state (86.0f, G->ad_dguard_standD16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:169
void ad_dguard_standD16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD16);
	// void() ad_dguard_standD16 =[ $standD16, ad_dguard_standD17 ] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_dguard_standD17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:170
void ad_dguard_standD17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD17);
	// void() ad_dguard_standD17 =[ $standD17, ad_dguard_standD18 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_dguard_standD18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:171
void ad_dguard_standD18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD18);
	// void() ad_dguard_standD18 =[ $standD18, ad_dguard_standD19 ] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_dguard_standD19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:172
void ad_dguard_standD19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD19);
	// void() ad_dguard_standD19 =[ $standD19, ad_dguard_standD20 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_dguard_standD20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:173
void ad_dguard_standD20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD20);
	// void() ad_dguard_standD20 =[ $standD20, ad_dguard_standD21 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_dguard_standD21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:174
void ad_dguard_standD21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD21);
	// void() ad_dguard_standD21 =[ $standD21, ad_dguard_standD22 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_dguard_standD22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:175
void ad_dguard_standD22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD22);
	// void() ad_dguard_standD22 =[ $standD22, ad_dguard_standD23 ] {ad_ai_stand();};
	game::self ().state (93.0f, G->ad_dguard_standD23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:176
void ad_dguard_standD23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_standD23);
	// void() ad_dguard_standD23 =[ $standD23, ad_dguard_stand1 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_dguard_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:179
void ad_dguard_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand1);
	// void() ad_dguard_stand1 =[ $stand1, ad_dguard_stand2 ] {ad_monster_idle_sound();
	game::self ().state (0.0f, G->ad_dguard_stand2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:181
void ad_dguard_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand2);
	// void() ad_dguard_stand2 =[ $stand2, ad_dguard_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dguard_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:182
void ad_dguard_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand3);
	// void() ad_dguard_stand3 =[ $stand3, ad_dguard_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dguard_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:183
void ad_dguard_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand4);
	// void() ad_dguard_stand4 =[ $stand4, ad_dguard_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dguard_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:184
void ad_dguard_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand5);
	// void() ad_dguard_stand5 =[ $stand5, ad_dguard_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dguard_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:185
void ad_dguard_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand6);
	// void() ad_dguard_stand6 =[ $stand6, ad_dguard_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dguard_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:186
void ad_dguard_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand7);
	// void() ad_dguard_stand7 =[ $stand7, ad_dguard_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dguard_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:187
void ad_dguard_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand8);
	// void() ad_dguard_stand8 =[ $stand8, ad_dguard_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dguard_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:188
void ad_dguard_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand9);
	// void() ad_dguard_stand9 =[ $stand9, ad_dguard_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dguard_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:189
void ad_dguard_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand10);
	// void() ad_dguard_stand10 =[ $stand10, ad_dguard_stand11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_dguard_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:190
void ad_dguard_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand11);
	// void() ad_dguard_stand11 =[ $stand11, ad_dguard_stand12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_dguard_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguard.qc:191
void ad_dguard_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_stand12);
	// void() ad_dguard_stand12 =[ $stand12, ad_dguard_stand1 ] {
	game::self ().state (11.0f, G->ad_dguard_stand1);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dguard_standD1;   // Poke the ground
		if (E (G->self)->lip < 0.200000003f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standD1);
			// else if (self.lip < 0.4) self.think = ad_dguard_standC1; // Look at weapon
		}
		else if (E (G->self)->lip < 0.400000006f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standC1);
			// else if (self.lip < 0.7) self.think = ad_dguard_standA1; // Shoulder hunch
		}
		else if (E (G->self)->lip < 0.699999988f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standA1);
			// else self.think = ad_dguard_standB1;           // Look around
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dguard_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dguard.qc:203
void ad_dguard_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk1);
	// void() ad_dguard_walk1 =[ $walk1,  ad_dguard_walk2 ] { ad_monster_footstep(ad_FALSE);
	game::self ().state (95.0f, G->ad_dguard_walk2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguard.qc:205
void ad_dguard_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk2);
	// void() ad_dguard_walk2 =[ $walk2,  ad_dguard_walk3 ] {ad_ai_walk(5);};
	game::self ().state (96.0f, G->ad_dguard_walk3);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dguard.qc:206
void ad_dguard_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk3);
	// void() ad_dguard_walk3 =[ $walk3,  ad_dguard_walk4 ] {ad_ai_walk(5);};
	game::self ().state (97.0f, G->ad_dguard_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dguard.qc:207
void ad_dguard_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk4);
	// void() ad_dguard_walk4 =[ $walk4,  ad_dguard_walk5 ] {ad_ai_walk(4);};
	game::self ().state (98.0f, G->ad_dguard_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguard.qc:208
void ad_dguard_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk5);
	// void() ad_dguard_walk5 =[ $walk5,  ad_dguard_walk6 ] {ad_ai_walk(4);};
	game::self ().state (99.0f, G->ad_dguard_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguard.qc:209
void ad_dguard_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk6);
	// void() ad_dguard_walk6 =[ $walk6,  ad_dguard_walk7 ] {ad_ai_walk(2);};
	game::self ().state (100.0f, G->ad_dguard_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguard.qc:210
void ad_dguard_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk7);
	// void() ad_dguard_walk7 =[ $walk7,  ad_dguard_walk8 ] {ad_ai_walk(2);};
	game::self ().state (101.0f, G->ad_dguard_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguard.qc:211
void ad_dguard_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk8);
	// void() ad_dguard_walk8 =[ $walk8,  ad_dguard_walk9 ] {ad_ai_walk(3); ad_monster_footstep(ad_FALSE);};
	game::self ().state (102.0f, G->ad_dguard_walk9);
	qc::ad_ai_walk (3.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dguard.qc:212
void ad_dguard_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk9);
	// void() ad_dguard_walk9 =[ $walk9,  ad_dguard_walk10 ] {ad_ai_walk(3);};
	game::self ().state (103.0f, G->ad_dguard_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguard.qc:213
void ad_dguard_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk10);
	// void() ad_dguard_walk10 =[ $walk10, ad_dguard_walk11 ] {ad_ai_walk(4);};
	game::self ().state (104.0f, G->ad_dguard_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguard.qc:214
void ad_dguard_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk11);
	// void() ad_dguard_walk11 =[ $walk11, ad_dguard_walk12 ] {ad_ai_walk(3);};
	game::self ().state (105.0f, G->ad_dguard_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguard.qc:215
void ad_dguard_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk12);
	// void() ad_dguard_walk12 =[ $walk12, ad_dguard_walk13 ] {ad_ai_walk(4);};
	game::self ().state (106.0f, G->ad_dguard_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguard.qc:216
void ad_dguard_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk13);
	// void() ad_dguard_walk13 =[ $walk13, ad_dguard_walk14 ] {ad_ai_walk(6);};
	game::self ().state (107.0f, G->ad_dguard_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dguard.qc:217
void ad_dguard_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_walk14);
	// void() ad_dguard_walk14 =[ $walk14, ad_dguard_walk1 ] {ad_ai_walk(2);};
	game::self ().state (108.0f, G->ad_dguard_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguard.qc:223
void ad_dguard_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run1);
	// void() ad_dguard_run1 =[ $run1, ad_dguard_run2 ] {
	game::self ().state (109.0f, G->ad_dguard_run2);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_run (20); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dguard.qc:225
void ad_dguard_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run2);
	// void() ad_dguard_run2 =[ $run2, ad_dguard_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	game::self ().state (110.0f, G->ad_dguard_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (24.0f);
}

// ad/ad_mon_dguard.qc:226
void ad_dguard_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run3);
	// void() ad_dguard_run3 =[ $run3, ad_dguard_run4 ] {ad_ai_run(12);};
	game::self ().state (111.0f, G->ad_dguard_run4);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_dguard.qc:227
void ad_dguard_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run4);
	// void() ad_dguard_run4 =[ $run4, ad_dguard_run5 ] {ad_ai_run(20);};
	game::self ().state (112.0f, G->ad_dguard_run5);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dguard.qc:228
void ad_dguard_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run5);
	// void() ad_dguard_run5 =[ $run5, ad_dguard_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	game::self ().state (113.0f, G->ad_dguard_run6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (24.0f);
}

// ad/ad_mon_dguard.qc:229
void ad_dguard_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_run6);
	// void() ad_dguard_run6 =[ $run6, ad_dguard_run1 ] {ad_ai_run(12);};
	game::self ().state (114.0f, G->ad_dguard_run1);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_dguard.qc:235
void ad_dguard_runatk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk1);
	// void() ad_dguard_runatk1 =[ $slice2, ad_dguard_runatk2 ] {ad_ai_charge(20);};
	self.state (116.0f, G->ad_dguard_runatk2);
	qc::ad_ai_charge (self, 20.0f);
}

// ad/ad_mon_dguard.qc:236
void ad_dguard_runatk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk2);
	// void() ad_dguard_runatk2 =[ $slice3, ad_dguard_runatk3 ] {ad_ai_charge_side();};
	self.state (117.0f, G->ad_dguard_runatk3);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:237
void ad_dguard_runatk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk3);
	// void() ad_dguard_runatk3 =[ $slice4, ad_dguard_runatk4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	self.state (118.0f, G->ad_dguard_runatk4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:238
void ad_dguard_runatk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk4);
	// void() ad_dguard_runatk4 =[ $slice5, ad_dguard_runatk5 ] {ad_ai_charge_side(); ad_dguard_sword_sound();};
	self.state (119.0f, G->ad_dguard_runatk5);
	qc::ad_ai_charge_side (self);
	qc::ad_dguard_sword_sound (self);
}

// ad/ad_mon_dguard.qc:239
void ad_dguard_runatk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk5);
	// void() ad_dguard_runatk5 =[ $slice7, ad_dguard_runatk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	game::self ().state (121.0f, G->ad_dguard_runatk6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:240
void ad_dguard_runatk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk6);
	// void() ad_dguard_runatk6 =[ $slice8, ad_dguard_runatk7 ] {ad_ai_melee_side();};
	game::self ().state (122.0f, G->ad_dguard_runatk7);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:241
void ad_dguard_runatk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk7);
	// void() ad_dguard_runatk7 =[ $slice9, ad_dguard_runatk8 ] {ad_ai_melee_side();};
	game::self ().state (123.0f, G->ad_dguard_runatk8);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:242
void ad_dguard_runatk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk8);
	// void() ad_dguard_runatk8 =[ $slice10, ad_dguard_runatk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	game::self ().state (124.0f, G->ad_dguard_runatk9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:243
void ad_dguard_runatk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk9);
	// void() ad_dguard_runatk9 =[ $slice11, ad_dguard_runatk10 ] {ad_ai_melee_side();};
	game::self ().state (125.0f, G->ad_dguard_runatk10);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:244
void ad_dguard_runatk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk10);
	// void() ad_dguard_runatk10 =[ $slice13, ad_dguard_runatk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	self.state (127.0f, G->ad_dguard_runatk11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:245
void ad_dguard_runatk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatk11);
	// void() ad_dguard_runatk11 =[ $slice14, ad_dguard_run1 ] {ad_ai_charge(10);};
	self.state (128.0f, G->ad_dguard_run1);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dguard.qc:251
void ad_dguard_runatkB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB1);
	// void() ad_dguard_runatkB1 =[ $char_a2,  ad_dguard_runatkB2 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_dguard_sword_sound();};
	self.state (184.0f, G->ad_dguard_runatkB2);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 20.0f);
	qc::ad_dguard_sword_sound (self);
}

// ad/ad_mon_dguard.qc:252
void ad_dguard_runatkB2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB2);
	// void() ad_dguard_runatkB2 =[ $char_a3, ad_dguard_runatkB3 ] {ad_ai_charge_side();};
	self.state (185.0f, G->ad_dguard_runatkB3);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:253
void ad_dguard_runatkB3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB3);
	// void() ad_dguard_runatkB3 =[ $char_a4, ad_dguard_runatkB4 ] {ad_ai_charge_side();};
	self.state (186.0f, G->ad_dguard_runatkB4);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:254
void ad_dguard_runatkB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB4);
	// void() ad_dguard_runatkB4 =[ $char_a5, ad_dguard_runatkB5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	self.state (187.0f, G->ad_dguard_runatkB5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_dguard.qc:255
void ad_dguard_runatkB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB5);
	// void() ad_dguard_runatkB5 =[ $char_a6, ad_dguard_runatkB6 ] {ad_ai_melee_side();};
	game::self ().state (188.0f, G->ad_dguard_runatkB6);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:256
void ad_dguard_runatkB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB6);
	// void() ad_dguard_runatkB6 =[ $char_a7, ad_dguard_runatkB7 ] {ad_ai_melee_side(); ad_dguard_sword_sound();};
	game::self ().state (189.0f, G->ad_dguard_runatkB7);
	qc::ad_ai_melee_side ();
	qc::ad_dguard_sword_sound (game::self ());
}

// ad/ad_mon_dguard.qc:257
void ad_dguard_runatkB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB7);
	// void() ad_dguard_runatkB7 =[ $char_a8, ad_dguard_runatkB8 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	game::self ().state (190.0f, G->ad_dguard_runatkB8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:258
void ad_dguard_runatkB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB8);
	// void() ad_dguard_runatkB8 =[ $char_a9, ad_dguard_runatkB9 ] {ad_ai_melee_side();};
	game::self ().state (191.0f, G->ad_dguard_runatkB9);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:259
void ad_dguard_runatkB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB9);
	// void() ad_dguard_runatkB9 =[ $char_a10, ad_dguard_runatkB10 ] {ad_ai_melee_side();};
	game::self ().state (192.0f, G->ad_dguard_runatkB10);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:260
void ad_dguard_runatkB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB10);
	// void() ad_dguard_runatkB10=[ $char_a11, ad_dguard_runatkB11 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	game::self ().state (193.0f, G->ad_dguard_runatkB11);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_dguard.qc:261
void ad_dguard_runatkB11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_runatkB11);
	// void() ad_dguard_runatkB11=[ $char_a12, ad_dguard_run1 ] {ad_ai_charge(10);};
	self.state (194.0f, G->ad_dguard_run1);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dguard.qc:267
void ad_dguard_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk1);
	// void() ad_dguard_atk1 =[ $smash2,  ad_dguard_atk2 ] {ad_ai_charge(0);};
	self.state (131.0f, G->ad_dguard_atk2);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dguard.qc:268
void ad_dguard_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk2);
	// void() ad_dguard_atk2 =[ $smash3,  ad_dguard_atk3 ] {ad_ai_charge(7);};
	self.state (132.0f, G->ad_dguard_atk3);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dguard.qc:269
void ad_dguard_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk3);
	// void() ad_dguard_atk3 =[ $smash4,  ad_dguard_atk4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4);};
	self.state (133.0f, G->ad_dguard_atk4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dguard.qc:270
void ad_dguard_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk4);
	// void() ad_dguard_atk4 =[ $smash5,  ad_dguard_atk5 ] {ad_ai_charge(0);};
	self.state (134.0f, G->ad_dguard_atk5);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dguard.qc:271
void ad_dguard_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk5);
	// void() ad_dguard_atk5 =[ $smash6,  ad_dguard_atk6 ] {ad_ai_charge(3);};
	self.state (135.0f, G->ad_dguard_atk6);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dguard.qc:272
void ad_dguard_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk6);
	// void() ad_dguard_atk6 =[ $smash7,  ad_dguard_atk7 ] {ad_ai_charge(4); ad_ai_melee(); ad_dguard_sword_sound();};
	game::self ().state (136.0f, G->ad_dguard_atk7);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
	qc::ad_dguard_sword_sound (game::self ());
}

// ad/ad_mon_dguard.qc:273
void ad_dguard_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk7);
	// void() ad_dguard_atk7 =[ $smash8,  ad_dguard_atk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (137.0f, G->ad_dguard_atk8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:274
void ad_dguard_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk8);
	// void() ad_dguard_atk8 =[ $smash9,  ad_dguard_atk9 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (138.0f, G->ad_dguard_atk9);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:275
void ad_dguard_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk9);
	// void() ad_dguard_atk9 =[ $smash10,  ad_dguard_atk10] {ad_ai_charge(1);};
	self.state (139.0f, G->ad_dguard_atk10);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:276
void ad_dguard_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk10);
	// void() ad_dguard_atk10=[ $smash12,  ad_dguard_atk11] {ad_ai_charge(1);};
	self.state (141.0f, G->ad_dguard_atk11);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:277
void ad_dguard_atk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atk11);
	// void() ad_dguard_atk11=[ $smash13,  ad_dguard_run1 ] {ad_ai_charge(5);};
	self.state (142.0f, G->ad_dguard_run1);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dguard.qc:282
void ad_dguard_atkB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB1);
	// void() ad_dguard_atkB1 =[ $w_attack2,  ad_dguard_atkB2 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	self.state (146.0f, G->ad_dguard_atkB2);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dguard.qc:283
void ad_dguard_atkB2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB2);
	// void() ad_dguard_atkB2 =[ $w_attack3,  ad_dguard_atkB3 ] {ad_ai_charge(7);};
	self.state (147.0f, G->ad_dguard_atkB3);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dguard.qc:284
void ad_dguard_atkB3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB3);
	// void() ad_dguard_atkB3 =[ $w_attack4,  ad_dguard_atkB4 ] {ad_ai_charge(4);};
	self.state (148.0f, G->ad_dguard_atkB4);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dguard.qc:285
void ad_dguard_atkB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB4);
	// void() ad_dguard_atkB4 =[ $w_attack5,  ad_dguard_atkB5 ] {ad_ai_charge(0);};
	self.state (149.0f, G->ad_dguard_atkB5);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dguard.qc:286
void ad_dguard_atkB5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB5);
	// void() ad_dguard_atkB5 =[ $w_attack6,  ad_dguard_atkB6 ] {ad_ai_charge(3); ad_dguard_sword_sound();};
	self.state (150.0f, G->ad_dguard_atkB6);
	qc::ad_ai_charge (self, 3.0f);
	qc::ad_dguard_sword_sound (self);
}

// ad/ad_mon_dguard.qc:287
void ad_dguard_atkB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB6);
	// void() ad_dguard_atkB6 =[ $w_attack7,  ad_dguard_atkB7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (151.0f, G->ad_dguard_atkB7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:288
void ad_dguard_atkB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB7);
	// void() ad_dguard_atkB7 =[ $w_attack8,  ad_dguard_atkB8 ] {ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (152.0f, G->ad_dguard_atkB8);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:289
void ad_dguard_atkB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB8);
	// void() ad_dguard_atkB8 =[ $w_attack9,  ad_dguard_atkB9 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (153.0f, G->ad_dguard_atkB9);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:290
void ad_dguard_atkB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB9);
	// void() ad_dguard_atkB9 =[ $w_attack10, ad_dguard_atkB10] {ad_ai_charge(1);};
	self.state (154.0f, G->ad_dguard_atkB10);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:291
void ad_dguard_atkB10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB10);
	// void() ad_dguard_atkB10= [ $w_attack11, ad_dguard_atkB11] {ad_ai_charge(1);};
	self.state (155.0f, G->ad_dguard_atkB11);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:292
void ad_dguard_atkB11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB11);
	// void() ad_dguard_atkB11 =[ $w_attack12, ad_dguard_atkB12 ] {ad_ai_charge(0);};
	self.state (156.0f, G->ad_dguard_atkB12);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dguard.qc:293
void ad_dguard_atkB12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB12);
	// void() ad_dguard_atkB12 =[ $w_attack13, ad_dguard_atkB13 ] {ad_ai_charge(7);};
	self.state (157.0f, G->ad_dguard_atkB13);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dguard.qc:294
void ad_dguard_atkB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB13);
	// void() ad_dguard_atkB13 =[ $w_attack14, ad_dguard_atkB14 ] {ad_ai_charge(4);};
	self.state (158.0f, G->ad_dguard_atkB14);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dguard.qc:295
void ad_dguard_atkB14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB14);
	// void() ad_dguard_atkB14 =[ $w_attack15, ad_dguard_atkB15 ] {ad_ai_charge(0); ad_dguard_sword_sound();};
	self.state (159.0f, G->ad_dguard_atkB15);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dguard_sword_sound (self);
}

// ad/ad_mon_dguard.qc:296
void ad_dguard_atkB15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB15);
	// void() ad_dguard_atkB15 =[ $w_attack16, ad_dguard_atkB16 ] {ad_ai_charge(3);};
	self.state (160.0f, G->ad_dguard_atkB16);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dguard.qc:297
void ad_dguard_atkB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB16);
	// void() ad_dguard_atkB16 =[ $w_attack17, ad_dguard_atkB17 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (161.0f, G->ad_dguard_atkB17);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:298
void ad_dguard_atkB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB17);
	// void() ad_dguard_atkB17 =[ $w_attack18, ad_dguard_atkB18 ] {ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (162.0f, G->ad_dguard_atkB18);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:299
void ad_dguard_atkB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB18);
	// void() ad_dguard_atkB18 =[ $w_attack19, ad_dguard_atkB19 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (163.0f, G->ad_dguard_atkB19);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:300
void ad_dguard_atkB19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB19);
	// void() ad_dguard_atkB19 =[ $w_attack20, ad_dguard_atkB20] {ad_ai_charge(1);};
	self.state (164.0f, G->ad_dguard_atkB20);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:301
void ad_dguard_atkB20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB20);
	// void() ad_dguard_atkB20=[ $w_attack21,  ad_dguard_atkB21] {ad_ai_charge(1);};
	self.state (165.0f, G->ad_dguard_atkB21);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dguard.qc:302
void ad_dguard_atkB21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_atkB21);
	// void() ad_dguard_atkB21=[ $w_attack22,  ad_dguard_run1 ] {ad_ai_charge(5);};
	self.state (166.0f, G->ad_dguard_run1);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dguard.qc:312
void ad_dguard_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_melee);
	float ad_len;
	int t0;
	glm::vec3 v0;
	// ad_len = vlen(self.enemy.origin + self.enemy.view_ofs - (self.origin + self.view_ofs));
	v0 = E (self->enemy)->origin;
	v0 = v0 + E (self->enemy)->view_ofs;
	ad_len = qbi::vlen (v0 - (self->origin + self->view_ofs));
	// if ( ad_len < ad_MONAI_MELEEKNIGHT ) {
	if (ad_len < G->VR_TD_FROM_)
	{
		// if (random() > 0.5) ad_dguard_atk1();
		t0 = QI (qbi::random () > 0.5f);
		if (t0)
		{
			qc::ad_dguard_atk1 (self);
			// else ad_dguard_atkB1();
			return;
		}
		qc::ad_dguard_atkB1 (self);
		// };
		return;
	}
	// if (random() > 0.5) ad_dguard_runatk1();
	t0 = QI (qbi::random () > 0.5f);
	if (t0)
	{
		qc::ad_dguard_runatk1 (self);
		// };
		return;
	}
	// else ad_dguard_runatkB1();
	qc::ad_dguard_runatkB1 (self);
	// };
}

// ad/ad_mon_dguard.qc:332
void ad_dguard_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painA1);
	// void() ad_dguard_painA1 =[ $painA1,  ad_dguard_painA2 ] {};
	game::self ().state (167.0f, G->ad_dguard_painA2);
}

// ad/ad_mon_dguard.qc:333
void ad_dguard_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painA2);
	// void() ad_dguard_painA2 =[ $painA2,  ad_dguard_painA3 ] {};
	game::self ().state (168.0f, G->ad_dguard_painA3);
}

// ad/ad_mon_dguard.qc:334
void ad_dguard_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painA3);
	// void() ad_dguard_painA3 =[ $painA3,  ad_dguard_painA4 ] {};
	game::self ().state (169.0f, G->ad_dguard_painA4);
}

// ad/ad_mon_dguard.qc:335
void ad_dguard_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painA4);
	// void() ad_dguard_painA4 =[ $painA4,  ad_dguard_painA5 ] {};
	game::self ().state (170.0f, G->ad_dguard_painA5);
}

// ad/ad_mon_dguard.qc:336
void ad_dguard_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painA5);
	// void() ad_dguard_painA5 =[ $painA5,  ad_dguard_run1 ] {};
	game::self ().state (171.0f, G->ad_dguard_run1);
}

// ad/ad_mon_dguard.qc:338
void ad_dguard_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD1);
	// void() ad_dguard_painD1 =[ $painD1,  ad_dguard_painD2 ] {};
	game::self ().state (172.0f, G->ad_dguard_painD2);
}

// ad/ad_mon_dguard.qc:339
void ad_dguard_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD2);
	// void() ad_dguard_painD2 =[ $painD2,  ad_dguard_painD3 ] {};
	game::self ().state (173.0f, G->ad_dguard_painD3);
}

// ad/ad_mon_dguard.qc:340
void ad_dguard_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD3);
	// void() ad_dguard_painD3 =[ $painD3,  ad_dguard_painD4 ] {};
	game::self ().state (174.0f, G->ad_dguard_painD4);
}

// ad/ad_mon_dguard.qc:341
void ad_dguard_painD4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD4);
	// void() ad_dguard_painD4 =[ $painD4,  ad_dguard_painD5 ] {ad_monster_footstep(ad_FALSE);};
	self.state (175.0f, G->ad_dguard_painD5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dguard.qc:342
void ad_dguard_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD5);
	// void() ad_dguard_painD5 =[ $painD5,  ad_dguard_painD6 ] {};
	game::self ().state (176.0f, G->ad_dguard_painD6);
}

// ad/ad_mon_dguard.qc:343
void ad_dguard_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD6);
	// void() ad_dguard_painD6 =[ $painD6,  ad_dguard_painD7 ] {};
	game::self ().state (177.0f, G->ad_dguard_painD7);
}

// ad/ad_mon_dguard.qc:344
void ad_dguard_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD7);
	// void() ad_dguard_painD7 =[ $painD7,  ad_dguard_painD8 ] {};
	game::self ().state (178.0f, G->ad_dguard_painD8);
}

// ad/ad_mon_dguard.qc:345
void ad_dguard_painD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD8);
	// void() ad_dguard_painD8 =[ $painD8,  ad_dguard_painD9 ] {ad_monster_footstep(ad_FALSE);};
	self.state (179.0f, G->ad_dguard_painD9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dguard.qc:346
void ad_dguard_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD9);
	// void() ad_dguard_painD9 =[ $painD9,  ad_dguard_painD10 ] {};
	game::self ().state (180.0f, G->ad_dguard_painD10);
}

// ad/ad_mon_dguard.qc:347
void ad_dguard_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD10);
	// void() ad_dguard_painD10=[ $painD10,  ad_dguard_painD11 ] {};
	game::self ().state (181.0f, G->ad_dguard_painD11);
}

// ad/ad_mon_dguard.qc:348
void ad_dguard_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_painD11);
	// void() ad_dguard_painD11=[ $painD11,  ad_dguard_run1 ] {};
	game::self ().state (182.0f, G->ad_dguard_run1);
}

// ad/ad_mon_dguard.qc:351
void ad_dguard_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_pain);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_dguard_painA1 ();  // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_dguard_painA1 ();
				// };
				return;
			}
			// ad_dguard_painD1 ();           // Cool stumble, hand over mouth
			qc::ad_dguard_painD1 ();
			// self.ad_pain_finished = time + 2;    // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_dguard.qc:370
void ad_dguard_dieA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA1);
	// void() ad_dguard_dieA1 =[ $deathA1, ad_dguard_dieA2 ] {ad_ai_forward(5);};
	self.state (195.0f, G->ad_dguard_dieA2);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_dguard.qc:371
void ad_dguard_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA2);
	// void() ad_dguard_dieA2 =[ $deathA2, ad_dguard_dieA3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (196.0f, G->ad_dguard_dieA3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dguard.qc:372
void ad_dguard_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA3);
	// void() ad_dguard_dieA3 =[ $deathA3, ad_dguard_dieA4 ] {ad_monster_check_gib();
	game::self ().state (197.0f, G->ad_dguard_dieA4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguard.qc:374
void ad_dguard_dieA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA4);
	// void() ad_dguard_dieA4 =[ $deathA4, ad_dguard_dieA5 ] {};
	game::self ().state (198.0f, G->ad_dguard_dieA5);
}

// ad/ad_mon_dguard.qc:375
void ad_dguard_dieA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA5);
	// void() ad_dguard_dieA5 =[ $deathA5, ad_dguard_dieA6 ] {};
	game::self ().state (199.0f, G->ad_dguard_dieA6);
}

// ad/ad_mon_dguard.qc:376
void ad_dguard_dieA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA6);
	// void() ad_dguard_dieA6 =[ $deathA6, ad_dguard_dieA7 ] {
	self.state (200.0f, G->ad_dguard_dieA7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_dguard.qc:378
void ad_dguard_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA7);
	// void() ad_dguard_dieA7 =[ $deathA7, ad_dguard_dieA8 ] {};
	game::self ().state (201.0f, G->ad_dguard_dieA8);
}

// ad/ad_mon_dguard.qc:379
void ad_dguard_dieA8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA8);
	// void() ad_dguard_dieA8 =[ $deathA8, ad_dguard_dieA9 ] {ad_ai_forward(10);};
	self.state (202.0f, G->ad_dguard_dieA9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dguard.qc:380
void ad_dguard_dieA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA9);
	// void() ad_dguard_dieA9 =[ $deathA9, ad_dguard_dieA10 ] {ad_ai_forward(11);};
	self.state (203.0f, G->ad_dguard_dieA10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dguard.qc:381
void ad_dguard_dieA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA10);
	// void() ad_dguard_dieA10 =[ $deathA10, ad_dguard_dieA11 ] {};
	game::self ().state (204.0f, G->ad_dguard_dieA11);
}

// ad/ad_mon_dguard.qc:382
void ad_dguard_dieA11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA11);
	// void() ad_dguard_dieA11 =[ $deathA11, ad_dguard_dieA12 ] {ad_monster_death_postcheck();};
	self.state (205.0f, G->ad_dguard_dieA12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguard.qc:383
void ad_dguard_dieA12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieA12);
	// void() ad_dguard_dieA12 =[ $deathA12, ad_dguard_dieA12 ] {ad_monster_deadbody_check();};
	self.state (206.0f, G->ad_dguard_dieA12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguard.qc:385
void ad_dguard_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB1);
	// void() ad_dguard_dieB1 =[ $deathB1, ad_dguard_dieB2 ] {};
	game::self ().state (207.0f, G->ad_dguard_dieB2);
}

// ad/ad_mon_dguard.qc:386
void ad_dguard_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB2);
	// void() ad_dguard_dieB2 =[ $deathB2, ad_dguard_dieB3 ] {ad_monster_check_gib();};
	game::self ().state (208.0f, G->ad_dguard_dieB3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dguard.qc:387
void ad_dguard_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB3);
	// void() ad_dguard_dieB3 =[ $deathB3, ad_dguard_dieB4 ] {ad_monster_check_gib();
	game::self ().state (209.0f, G->ad_dguard_dieB4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dguard.qc:389
void ad_dguard_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB4);
	// void() ad_dguard_dieB4 =[ $deathB4, ad_dguard_dieB5 ] {};
	game::self ().state (210.0f, G->ad_dguard_dieB5);
}

// ad/ad_mon_dguard.qc:390
void ad_dguard_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB5);
	// void() ad_dguard_dieB5 =[ $deathB5, ad_dguard_dieB6 ] {};
	game::self ().state (211.0f, G->ad_dguard_dieB6);
}

// ad/ad_mon_dguard.qc:391
void ad_dguard_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB6);
	// void() ad_dguard_dieB6 =[ $deathB6, ad_dguard_dieB7 ] {};
	game::self ().state (212.0f, G->ad_dguard_dieB7);
}

// ad/ad_mon_dguard.qc:392
void ad_dguard_dieB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB7);
	// void() ad_dguard_dieB7 =[ $deathB7, ad_dguard_dieB8 ] {};
	game::self ().state (213.0f, G->ad_dguard_dieB8);
}

// ad/ad_mon_dguard.qc:393
void ad_dguard_dieB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB8);
	// void() ad_dguard_dieB8 =[ $deathB8, ad_dguard_dieB9 ] {};
	game::self ().state (214.0f, G->ad_dguard_dieB9);
}

// ad/ad_mon_dguard.qc:394
void ad_dguard_dieB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB9);
	// void() ad_dguard_dieB9 =[ $deathB9, ad_dguard_dieB10 ] {
	self.state (215.0f, G->ad_dguard_dieB10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_);
}

// ad/ad_mon_dguard.qc:396
void ad_dguard_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB10);
	// void() ad_dguard_dieB10 =[ $deathB10, ad_dguard_dieB11 ] {};
	game::self ().state (216.0f, G->ad_dguard_dieB11);
}

// ad/ad_mon_dguard.qc:397
void ad_dguard_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB11);
	// void() ad_dguard_dieB11 =[ $deathB11, ad_dguard_dieB12 ] {};
	game::self ().state (217.0f, G->ad_dguard_dieB12);
}

// ad/ad_mon_dguard.qc:398
void ad_dguard_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB12);
	// void() ad_dguard_dieB12 =[ $deathB12, ad_dguard_dieB13 ] {};
	game::self ().state (218.0f, G->ad_dguard_dieB13);
}

// ad/ad_mon_dguard.qc:399
void ad_dguard_dieB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB13);
	// void() ad_dguard_dieB13 =[ $deathB13, ad_dguard_dieB14 ] {};
	game::self ().state (219.0f, G->ad_dguard_dieB14);
}

// ad/ad_mon_dguard.qc:400
void ad_dguard_dieB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB14);
	// void() ad_dguard_dieB14 =[ $deathB14, ad_dguard_dieB15 ] {};
	game::self ().state (220.0f, G->ad_dguard_dieB15);
}

// ad/ad_mon_dguard.qc:401
void ad_dguard_dieB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB15);
	// void() ad_dguard_dieB15 =[ $deathB15, ad_dguard_dieB16 ] {};
	game::self ().state (221.0f, G->ad_dguard_dieB16);
}

// ad/ad_mon_dguard.qc:402
void ad_dguard_dieB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB16);
	// void() ad_dguard_dieB16 =[ $deathB16, ad_dguard_dieB17 ] {};
	game::self ().state (222.0f, G->ad_dguard_dieB17);
}

// ad/ad_mon_dguard.qc:403
void ad_dguard_dieB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB17);
	// void() ad_dguard_dieB17 =[ $deathB17, ad_dguard_dieB18 ] {};
	game::self ().state (223.0f, G->ad_dguard_dieB18);
}

// ad/ad_mon_dguard.qc:404
void ad_dguard_dieB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB18);
	// void() ad_dguard_dieB18 =[ $deathB18, ad_dguard_dieB19 ] {};
	game::self ().state (224.0f, G->ad_dguard_dieB19);
}

// ad/ad_mon_dguard.qc:405
void ad_dguard_dieB19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB19);
	// void() ad_dguard_dieB19 =[ $deathB19, ad_dguard_dieB20 ] {ad_monster_death_postcheck();};
	self.state (225.0f, G->ad_dguard_dieB20);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguard.qc:406
void ad_dguard_dieB20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieB20);
	// void() ad_dguard_dieB20 =[ $deathB20, ad_dguard_dieB20 ] {ad_monster_deadbody_check();};
	self.state (226.0f, G->ad_dguard_dieB20);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguard.qc:408
void ad_dguard_dieC1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC1);
	// void() ad_dguard_dieC1 =[ $deathC1, ad_dguard_dieC2 ] {ad_ai_forward(5);};
	self.state (227.0f, G->ad_dguard_dieC2);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_dguard.qc:409
void ad_dguard_dieC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC2);
	// void() ad_dguard_dieC2 =[ $deathC2, ad_dguard_dieC3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (228.0f, G->ad_dguard_dieC3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dguard.qc:410
void ad_dguard_dieC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC3);
	// void() ad_dguard_dieC3 =[ $deathC3, ad_dguard_dieC4 ] {ad_monster_check_gib();
	game::self ().state (229.0f, G->ad_dguard_dieC4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguard.qc:412
void ad_dguard_dieC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC4);
	// void() ad_dguard_dieC4 =[ $deathC4, ad_dguard_dieC5 ] {};
	game::self ().state (230.0f, G->ad_dguard_dieC5);
}

// ad/ad_mon_dguard.qc:413
void ad_dguard_dieC5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC5);
	// void() ad_dguard_dieC5 =[ $deathC5, ad_dguard_dieC6 ] {
	self.state (231.0f, G->ad_dguard_dieC6);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_dguard.qc:415
void ad_dguard_dieC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC6);
	// void() ad_dguard_dieC6 =[ $deathC6, ad_dguard_dieC7 ] {};
	game::self ().state (232.0f, G->ad_dguard_dieC7);
}

// ad/ad_mon_dguard.qc:416
void ad_dguard_dieC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC7);
	// void() ad_dguard_dieC7 =[ $deathC7, ad_dguard_dieC8 ] {};
	game::self ().state (233.0f, G->ad_dguard_dieC8);
}

// ad/ad_mon_dguard.qc:417
void ad_dguard_dieC8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC8);
	// void() ad_dguard_dieC8 =[ $deathC8, ad_dguard_dieC9 ] {ad_ai_forward(10);};
	self.state (234.0f, G->ad_dguard_dieC9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dguard.qc:418
void ad_dguard_dieC9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC9);
	// void() ad_dguard_dieC9 =[ $deathC9, ad_dguard_dieC10 ] {ad_ai_forward(11);};
	self.state (235.0f, G->ad_dguard_dieC10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dguard.qc:419
void ad_dguard_dieC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC10);
	// void() ad_dguard_dieC10 =[ $deathC10, ad_dguard_dieC11 ] {};
	game::self ().state (236.0f, G->ad_dguard_dieC11);
}

// ad/ad_mon_dguard.qc:420
void ad_dguard_dieC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC11);
	// void() ad_dguard_dieC11 =[ $deathC11, ad_dguard_dieC12 ] {};
	game::self ().state (237.0f, G->ad_dguard_dieC12);
}

// ad/ad_mon_dguard.qc:421
void ad_dguard_dieC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC12);
	// void() ad_dguard_dieC12 =[ $deathC12, ad_dguard_dieC13 ] {};
	game::self ().state (238.0f, G->ad_dguard_dieC13);
}

// ad/ad_mon_dguard.qc:422
void ad_dguard_dieC13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC13);
	// void() ad_dguard_dieC13 =[ $deathC13, ad_dguard_dieC14 ] {ad_monster_death_postcheck();};
	self.state (239.0f, G->ad_dguard_dieC14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguard.qc:423
void ad_dguard_dieC14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieC14);
	// void() ad_dguard_dieC14 =[ $deathC14, ad_dguard_dieC14 ] {ad_monster_deadbody_check();};
	self.state (240.0f, G->ad_dguard_dieC14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguard.qc:427
void ad_dguard_dieD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD1);
	// void() ad_dguard_dieD1 =[ $deathD1, ad_dguard_dieD2 ] {};
	game::self ().state (241.0f, G->ad_dguard_dieD2);
}

// ad/ad_mon_dguard.qc:428
void ad_dguard_dieD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD2);
	// void() ad_dguard_dieD2 =[ $deathD2, ad_dguard_dieD3 ] {ad_monster_check_gib();};
	game::self ().state (242.0f, G->ad_dguard_dieD3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dguard.qc:429
void ad_dguard_dieD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD3);
	// void() ad_dguard_dieD3 =[ $deathD3, ad_dguard_dieD4 ] {ad_monster_check_gib();
	game::self ().state (243.0f, G->ad_dguard_dieD4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dguard.qc:431
void ad_dguard_dieD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD4);
	// void() ad_dguard_dieD4 =[ $deathD4, ad_dguard_dieD5 ] {};
	game::self ().state (244.0f, G->ad_dguard_dieD5);
}

// ad/ad_mon_dguard.qc:432
void ad_dguard_dieD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD5);
	// void() ad_dguard_dieD5 =[ $deathD5, ad_dguard_dieD6 ] {};
	game::self ().state (245.0f, G->ad_dguard_dieD6);
}

// ad/ad_mon_dguard.qc:433
void ad_dguard_dieD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD6);
	// void() ad_dguard_dieD6 =[ $deathD6, ad_dguard_dieD7 ] {};
	game::self ().state (246.0f, G->ad_dguard_dieD7);
}

// ad/ad_mon_dguard.qc:434
void ad_dguard_dieD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD7);
	// void() ad_dguard_dieD7 =[ $deathD7, ad_dguard_dieD8 ] {};
	game::self ().state (247.0f, G->ad_dguard_dieD8);
}

// ad/ad_mon_dguard.qc:435
void ad_dguard_dieD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD8);
	// void() ad_dguard_dieD8 =[ $deathD8, ad_dguard_dieD9 ] {
	self.state (248.0f, G->ad_dguard_dieD9);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_);
}

// ad/ad_mon_dguard.qc:437
void ad_dguard_dieD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD9);
	// void() ad_dguard_dieD9 =[ $deathD9, ad_dguard_dieD10 ] {};
	game::self ().state (249.0f, G->ad_dguard_dieD10);
}

// ad/ad_mon_dguard.qc:438
void ad_dguard_dieD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD10);
	// void() ad_dguard_dieD10 =[ $deathD10, ad_dguard_dieD11 ] {};
	game::self ().state (250.0f, G->ad_dguard_dieD11);
}

// ad/ad_mon_dguard.qc:439
void ad_dguard_dieD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD11);
	// void() ad_dguard_dieD11 =[ $deathD11, ad_dguard_dieD12 ] {};
	game::self ().state (251.0f, G->ad_dguard_dieD12);
}

// ad/ad_mon_dguard.qc:440
void ad_dguard_dieD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD12);
	// void() ad_dguard_dieD12 =[ $deathD12, ad_dguard_dieD13 ] {};
	game::self ().state (252.0f, G->ad_dguard_dieD13);
}

// ad/ad_mon_dguard.qc:441
void ad_dguard_dieD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD13);
	// void() ad_dguard_dieD13 =[ $deathD13, ad_dguard_dieD14 ] {};
	game::self ().state (253.0f, G->ad_dguard_dieD14);
}

// ad/ad_mon_dguard.qc:442
void ad_dguard_dieD14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD14);
	// void() ad_dguard_dieD14 =[ $deathD14, ad_dguard_dieD15 ] {ad_monster_death_postcheck();};
	self.state (254.0f, G->ad_dguard_dieD15);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguard.qc:443
void ad_dguard_dieD15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_dieD15);
	// void() ad_dguard_dieD15 =[ $deathD15, ad_dguard_dieD15 ] {ad_monster_deadbody_check();};
	self.state (255.0f, G->ad_dguard_dieD15);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguard.qc:446
void ad_dguard_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::knight_kdeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.75) ad_dguard_dieC1 ();    // Forward - platoon like
		t0 = qbi::random () > 0.75f;
		if (QI (t0))
		{
			qc::ad_dguard_dieC1 (game::self ());
			// };
			return;
		}
		// else if (random() > 0.5) ad_dguard_dieA1 ();  // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dguard_dieA1 (game::self ());
			// };
			return;
		}
		// else ad_dguard_dieB1 ();            // Backward - standard
		qc::ad_dguard_dieB1 ();
	}
	// };
}

// ad/ad_mon_dguard.qc:461
void ad_dguard_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_sword_sound);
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

// ad/ad_mon_dguard.qc:473
void ad_monster_dguard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dguard);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DGUARD)) return; // AD support: an armed death guard with its sword (vr_humrepl.qc; vr_agrunt_repl_dguard)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_RIGHT_UPPER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_dguard.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_dguard_mdl);
	// self.ad_headmdl = "progs/h_dguard.mdl";    // Large head
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dguard_mdl);
	// self.ad_gib1mdl = "progs/w_dguardsword.mdl";  // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_dguardsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, qstr::empty);
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, qstr::empty);
	}
	// self.ad_idle_sound = "knight/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::knight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// self.ad_pain_sound = "knight/khurt.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.ad_sight_sound = "knight/ksight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::knight_ksight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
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
	// if (self.health < 1) self.health = 30;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 30.0f);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_deathstring = " was chopped up by a Death Guard\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_chopped_up_by_a_death);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_stand = ad_dguard_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dguard_stand1);
	// self.ad_th_walk = ad_dguard_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dguard_walk1);
	// self.ad_th_run = ad_dguard_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dguard_run1);
	// self.ad_th_melee = ad_dguard_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_dguard_melee);
	// self.ad_th_pain = ad_dguard_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dguard_pain);
	// self.ad_th_die = ad_dguard_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dguard_die);
	// self.ad_classtype = ad_CT_MONDGUARD;
	game::self ().set (&qfields::ad_classtype, G->VR_LEAN_RANGE_);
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
void ad_dguard_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA1 ();
	QCPP_DONEG ();
}
void ad_dguard_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA2 ();
	QCPP_DONEG ();
}
void ad_dguard_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA3 ();
	QCPP_DONEG ();
}
void ad_dguard_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA4 ();
	QCPP_DONEG ();
}
void ad_dguard_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA5 ();
	QCPP_DONEG ();
}
void ad_dguard_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA6 ();
	QCPP_DONEG ();
}
void ad_dguard_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA7 ();
	QCPP_DONEG ();
}
void ad_dguard_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA8 ();
	QCPP_DONEG ();
}
void ad_dguard_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA9 ();
	QCPP_DONEG ();
}
void ad_dguard_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA10 ();
	QCPP_DONEG ();
}
void ad_dguard_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA11 ();
	QCPP_DONEG ();
}
void ad_dguard_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standA12 ();
	QCPP_DONEG ();
}
void ad_dguard_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB1 ();
	QCPP_DONEG ();
}
void ad_dguard_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB2 ();
	QCPP_DONEG ();
}
void ad_dguard_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB3 ();
	QCPP_DONEG ();
}
void ad_dguard_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB4 ();
	QCPP_DONEG ();
}
void ad_dguard_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB5 ();
	QCPP_DONEG ();
}
void ad_dguard_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB6 ();
	QCPP_DONEG ();
}
void ad_dguard_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB7 ();
	QCPP_DONEG ();
}
void ad_dguard_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB8 ();
	QCPP_DONEG ();
}
void ad_dguard_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB9 ();
	QCPP_DONEG ();
}
void ad_dguard_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB10 ();
	QCPP_DONEG ();
}
void ad_dguard_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB11 ();
	QCPP_DONEG ();
}
void ad_dguard_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB12 ();
	QCPP_DONEG ();
}
void ad_dguard_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB13 ();
	QCPP_DONEG ();
}
void ad_dguard_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB14 ();
	QCPP_DONEG ();
}
void ad_dguard_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB15 ();
	QCPP_DONEG ();
}
void ad_dguard_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB16 ();
	QCPP_DONEG ();
}
void ad_dguard_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB17 ();
	QCPP_DONEG ();
}
void ad_dguard_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB18 ();
	QCPP_DONEG ();
}
void ad_dguard_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB19 ();
	QCPP_DONEG ();
}
void ad_dguard_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB20 ();
	QCPP_DONEG ();
}
void ad_dguard_standB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB21 ();
	QCPP_DONEG ();
}
void ad_dguard_standB22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB22 ();
	QCPP_DONEG ();
}
void ad_dguard_standB23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB23 ();
	QCPP_DONEG ();
}
void ad_dguard_standB24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standB24 ();
	QCPP_DONEG ();
}
void ad_dguard_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC1 ();
	QCPP_DONEG ();
}
void ad_dguard_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC2 ();
	QCPP_DONEG ();
}
void ad_dguard_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC3 ();
	QCPP_DONEG ();
}
void ad_dguard_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC4 ();
	QCPP_DONEG ();
}
void ad_dguard_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC5 ();
	QCPP_DONEG ();
}
void ad_dguard_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC6 ();
	QCPP_DONEG ();
}
void ad_dguard_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC7 ();
	QCPP_DONEG ();
}
void ad_dguard_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC8 ();
	QCPP_DONEG ();
}
void ad_dguard_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC9 ();
	QCPP_DONEG ();
}
void ad_dguard_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC10 ();
	QCPP_DONEG ();
}
void ad_dguard_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC11 ();
	QCPP_DONEG ();
}
void ad_dguard_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC12 ();
	QCPP_DONEG ();
}
void ad_dguard_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC13 ();
	QCPP_DONEG ();
}
void ad_dguard_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC14 ();
	QCPP_DONEG ();
}
void ad_dguard_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC15 ();
	QCPP_DONEG ();
}
void ad_dguard_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC16 ();
	QCPP_DONEG ();
}
void ad_dguard_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC17 ();
	QCPP_DONEG ();
}
void ad_dguard_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC18 ();
	QCPP_DONEG ();
}
void ad_dguard_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC19 ();
	QCPP_DONEG ();
}
void ad_dguard_standC20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC20 ();
	QCPP_DONEG ();
}
void ad_dguard_standC21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC21 ();
	QCPP_DONEG ();
}
void ad_dguard_standC22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC22 ();
	QCPP_DONEG ();
}
void ad_dguard_standC23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC23 ();
	QCPP_DONEG ();
}
void ad_dguard_standC24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standC24 ();
	QCPP_DONEG ();
}
void ad_dguard_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD1 ();
	QCPP_DONEG ();
}
void ad_dguard_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD2 ();
	QCPP_DONEG ();
}
void ad_dguard_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD3 ();
	QCPP_DONEG ();
}
void ad_dguard_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD4 ();
	QCPP_DONEG ();
}
void ad_dguard_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD5 ();
	QCPP_DONEG ();
}
void ad_dguard_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD6 ();
	QCPP_DONEG ();
}
void ad_dguard_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD7 ();
	QCPP_DONEG ();
}
void ad_dguard_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD8 ();
	QCPP_DONEG ();
}
void ad_dguard_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD9 ();
	QCPP_DONEG ();
}
void ad_dguard_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD10 ();
	QCPP_DONEG ();
}
void ad_dguard_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD11 ();
	QCPP_DONEG ();
}
void ad_dguard_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD12 ();
	QCPP_DONEG ();
}
void ad_dguard_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD13 ();
	QCPP_DONEG ();
}
void ad_dguard_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD14 ();
	QCPP_DONEG ();
}
void ad_dguard_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD15 ();
	QCPP_DONEG ();
}
void ad_dguard_standD16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD16 ();
	QCPP_DONEG ();
}
void ad_dguard_standD17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD17 ();
	QCPP_DONEG ();
}
void ad_dguard_standD18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD18 ();
	QCPP_DONEG ();
}
void ad_dguard_standD19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD19 ();
	QCPP_DONEG ();
}
void ad_dguard_standD20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD20 ();
	QCPP_DONEG ();
}
void ad_dguard_standD21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD21 ();
	QCPP_DONEG ();
}
void ad_dguard_standD22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD22 ();
	QCPP_DONEG ();
}
void ad_dguard_standD23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_standD23 ();
	QCPP_DONEG ();
}
void ad_dguard_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand1 ();
	QCPP_DONEG ();
}
void ad_dguard_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand2 ();
	QCPP_DONEG ();
}
void ad_dguard_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand3 ();
	QCPP_DONEG ();
}
void ad_dguard_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand4 ();
	QCPP_DONEG ();
}
void ad_dguard_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand5 ();
	QCPP_DONEG ();
}
void ad_dguard_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand6 ();
	QCPP_DONEG ();
}
void ad_dguard_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand7 ();
	QCPP_DONEG ();
}
void ad_dguard_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand8 ();
	QCPP_DONEG ();
}
void ad_dguard_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand9 ();
	QCPP_DONEG ();
}
void ad_dguard_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand10 ();
	QCPP_DONEG ();
}
void ad_dguard_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand11 ();
	QCPP_DONEG ();
}
void ad_dguard_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_stand12 ();
	QCPP_DONEG ();
}
void ad_dguard_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk1 ();
	QCPP_DONEG ();
}
void ad_dguard_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk2 ();
	QCPP_DONEG ();
}
void ad_dguard_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk3 ();
	QCPP_DONEG ();
}
void ad_dguard_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk4 ();
	QCPP_DONEG ();
}
void ad_dguard_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk5 ();
	QCPP_DONEG ();
}
void ad_dguard_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk6 ();
	QCPP_DONEG ();
}
void ad_dguard_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk7 ();
	QCPP_DONEG ();
}
void ad_dguard_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk8 ();
	QCPP_DONEG ();
}
void ad_dguard_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk9 ();
	QCPP_DONEG ();
}
void ad_dguard_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk10 ();
	QCPP_DONEG ();
}
void ad_dguard_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk11 ();
	QCPP_DONEG ();
}
void ad_dguard_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk12 ();
	QCPP_DONEG ();
}
void ad_dguard_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk13 ();
	QCPP_DONEG ();
}
void ad_dguard_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_walk14 ();
	QCPP_DONEG ();
}
void ad_dguard_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run1 ();
	QCPP_DONEG ();
}
void ad_dguard_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run2 ();
	QCPP_DONEG ();
}
void ad_dguard_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run3 ();
	QCPP_DONEG ();
}
void ad_dguard_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run4 ();
	QCPP_DONEG ();
}
void ad_dguard_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run5 ();
	QCPP_DONEG ();
}
void ad_dguard_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_run6 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk2 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk3 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk5 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk6 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk7 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk8 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk9 ();
	QCPP_DONEG ();
}
void ad_dguard_runatk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk10 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatk11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatkB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatkB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB2 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatkB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB3 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatkB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_runatkB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB5 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB6 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB7 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB8 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB9 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB10 ();
	QCPP_DONEG ();
}
void ad_dguard_runatkB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_runatkB11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk6 ();
	QCPP_DONEG ();
}
void ad_dguard_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk7 ();
	QCPP_DONEG ();
}
void ad_dguard_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk8 ();
	QCPP_DONEG ();
}
void ad_dguard_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk10 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atk11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB2 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB3 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB5 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB6 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB7 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB8 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB10 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB12 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB13 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB14 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB15 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB16 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB17 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB18 ();
	QCPP_DONEG ();
}
void ad_dguard_atkB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB19 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB20 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_atkB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_atkB21 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painA1 ();
	QCPP_DONEG ();
}
void ad_dguard_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painA2 ();
	QCPP_DONEG ();
}
void ad_dguard_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painA3 ();
	QCPP_DONEG ();
}
void ad_dguard_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painA4 ();
	QCPP_DONEG ();
}
void ad_dguard_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painA5 ();
	QCPP_DONEG ();
}
void ad_dguard_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD1 ();
	QCPP_DONEG ();
}
void ad_dguard_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD2 ();
	QCPP_DONEG ();
}
void ad_dguard_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD3 ();
	QCPP_DONEG ();
}
void ad_dguard_painD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_painD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD5 ();
	QCPP_DONEG ();
}
void ad_dguard_painD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD6 ();
	QCPP_DONEG ();
}
void ad_dguard_painD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD7 ();
	QCPP_DONEG ();
}
void ad_dguard_painD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_painD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD9 ();
	QCPP_DONEG ();
}
void ad_dguard_painD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD10 ();
	QCPP_DONEG ();
}
void ad_dguard_painD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_painD11 ();
	QCPP_DONEG ();
}
void ad_dguard_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dguard_dieA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA2 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA3 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA4 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA5 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA6 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA7 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA10 ();
	QCPP_DONEG ();
}
void ad_dguard_dieA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieA12 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB1 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB2 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB3 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB4 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB5 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB6 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB7 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB8 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB10 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB11 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB12 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB13 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB14 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB15 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB16 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB17 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB18 ();
	QCPP_DONEG ();
}
void ad_dguard_dieB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB19 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieB20 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC2 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC3 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC4 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC5 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC6 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC7 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC10 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC11 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC12 ();
	QCPP_DONEG ();
}
void ad_dguard_dieC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC13 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieC14 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD1 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD2 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD3 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD4 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD5 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD6 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD7 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD9 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD10 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD11 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD12 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD13 ();
	QCPP_DONEG ();
}
void ad_dguard_dieD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD14 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_dieD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_dieD15 (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_die ();
	QCPP_DONEG ();
}
void ad_dguard_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dguard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dguard ();
	QCPP_DONEG ();
}
} // namespace qct
