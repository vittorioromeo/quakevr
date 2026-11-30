// ad_mon_drole.cpp -- the game code of QuakeC's ad/ad_mon_drole.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_drole.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_drole.h"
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
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_drole_standA1 = 14824;
constexpr int ad_drole_standA2 = 14825;
constexpr int ad_drole_standA3 = 14826;
constexpr int ad_drole_standA4 = 14827;
constexpr int ad_drole_standA5 = 14828;
constexpr int ad_drole_standA6 = 14829;
constexpr int ad_drole_standA7 = 14830;
constexpr int ad_drole_standA8 = 14831;
constexpr int ad_drole_standA9 = 14832;
constexpr int ad_drole_standA10 = 14833;
constexpr int ad_drole_standA11 = 14834;
constexpr int ad_drole_standA12 = 14835;
constexpr int ad_drole_standA13 = 14836;
constexpr int ad_drole_standA14 = 14837;
constexpr int ad_drole_standA15 = 14838;
constexpr int ad_drole_standA16 = 14839;
constexpr int ad_drole_standA17 = 14840;
constexpr int ad_drole_standA18 = 14841;
constexpr int ad_drole_standA19 = 14842;
constexpr int ad_drole_standA20 = 14843;
constexpr int ad_drole_standA21 = 14844;
constexpr int ad_drole_standA22 = 14845;
constexpr int ad_drole_standA23 = 14846;
constexpr int ad_drole_standA24 = 14847;
constexpr int ad_drole_standA25 = 14848;
constexpr int ad_drole_standA26 = 14849;
constexpr int ad_drole_standA27 = 14850;
constexpr int ad_drole_standA28 = 14851;
constexpr int ad_drole_standA29 = 14852;
constexpr int ad_drole_standA30 = 14853;
constexpr int ad_drole_standB1 = 14854;
constexpr int ad_drole_standB2 = 14855;
constexpr int ad_drole_standB3 = 14856;
constexpr int ad_drole_standB4 = 14857;
constexpr int ad_drole_standB5 = 14858;
constexpr int ad_drole_standB6 = 14859;
constexpr int ad_drole_standB7 = 14860;
constexpr int ad_drole_standB8 = 14861;
constexpr int ad_drole_standB9 = 14862;
constexpr int ad_drole_standB10 = 14863;
constexpr int ad_drole_standB11 = 14864;
constexpr int ad_drole_standB12 = 14865;
constexpr int ad_drole_standB13 = 14866;
constexpr int ad_drole_standB14 = 14867;
constexpr int ad_drole_standB15 = 14868;
constexpr int ad_drole_standB16 = 14869;
constexpr int ad_drole_standB17 = 14870;
constexpr int ad_drole_standB18 = 14871;
constexpr int ad_drole_standB19 = 14872;
constexpr int ad_drole_standB20 = 14873;
constexpr int ad_drole_standB21 = 14874;
constexpr int ad_drole_standB22 = 14875;
constexpr int ad_drole_standB23 = 14876;
constexpr int ad_drole_standB24 = 14877;
constexpr int ad_drole_standB25 = 14878;
constexpr int ad_drole_standB26 = 14879;
constexpr int ad_drole_standB27 = 14880;
constexpr int ad_drole_standB28 = 14881;
constexpr int ad_drole_standB29 = 14882;
constexpr int ad_drole_standB30 = 14883;
constexpr int ad_drole_standB31 = 14884;
constexpr int ad_drole_standB32 = 14885;
constexpr int ad_drole_standB33 = 14886;
constexpr int ad_drole_standB34 = 14887;
constexpr int ad_drole_standB35 = 14888;
constexpr int ad_drole_standB36 = 14889;
constexpr int ad_drole_standB37 = 14890;
constexpr int ad_drole_standB38 = 14891;
constexpr int ad_drole_standB39 = 14892;
constexpr int ad_drole_standB40 = 14893;
constexpr int ad_drole_standC1 = 14894;
constexpr int ad_drole_standC2 = 14895;
constexpr int ad_drole_standC3 = 14896;
constexpr int ad_drole_standC4 = 14897;
constexpr int ad_drole_standC5 = 14898;
constexpr int ad_drole_standC6 = 14899;
constexpr int ad_drole_standC7 = 14900;
constexpr int ad_drole_standC8 = 14901;
constexpr int ad_drole_standC9 = 14902;
constexpr int ad_drole_standC10 = 14903;
constexpr int ad_drole_standC11 = 14904;
constexpr int ad_drole_standC12 = 14905;
constexpr int ad_drole_standC13 = 14906;
constexpr int ad_drole_standC14 = 14907;
constexpr int ad_drole_standC15 = 14908;
constexpr int ad_drole_standC16 = 14909;
constexpr int ad_drole_standC17 = 14910;
constexpr int ad_drole_standC18 = 14911;
constexpr int ad_drole_standC19 = 14912;
constexpr int ad_drole_standC20 = 14913;
constexpr int ad_drole_standC21 = 14914;
constexpr int ad_drole_standC22 = 14915;
constexpr int ad_drole_standC23 = 14916;
constexpr int ad_drole_standC24 = 14917;
constexpr int ad_drole_standC25 = 14918;
constexpr int ad_drole_standC26 = 14919;
constexpr int ad_drole_standC27 = 14920;
constexpr int ad_drole_standC28 = 14921;
constexpr int ad_drole_standC29 = 14922;
constexpr int ad_drole_standC30 = 14923;
constexpr int ad_drole_walk1 = 14924;
constexpr int ad_drole_walk2 = 14925;
constexpr int ad_drole_walk3 = 14926;
constexpr int ad_drole_walk4 = 14927;
constexpr int ad_drole_walk5 = 14928;
constexpr int ad_drole_walk6 = 14929;
constexpr int ad_drole_walk7 = 14930;
constexpr int ad_drole_walk8 = 14931;
constexpr int ad_drole_rage1 = 14932;
constexpr int ad_drole_rage2 = 14933;
constexpr int ad_drole_rage3 = 14934;
constexpr int ad_drole_rage4 = 14935;
constexpr int ad_drole_rage5 = 14936;
constexpr int ad_drole_rage6 = 14937;
constexpr int ad_drole_rage7 = 14938;
constexpr int ad_drole_rage8 = 14939;
constexpr int ad_drole_run1 = 14940;
constexpr int ad_drole_run2 = 14941;
constexpr int ad_drole_run3 = 14942;
constexpr int ad_drole_run4 = 14943;
constexpr int ad_drole_run5 = 14944;
constexpr int ad_drole_run6 = 14945;
constexpr int ad_drole_run7 = 14946;
constexpr int ad_drole_run8 = 14947;
constexpr int ad_drole_run = 14948;
constexpr int ad_drole_claw = 14949;
constexpr int ad_drole_charge = 14950;
constexpr int ad_drole_clawR1 = 14951;
constexpr int ad_drole_clawR2 = 14952;
constexpr int ad_drole_clawR3 = 14953;
constexpr int ad_drole_clawR4 = 14954;
constexpr int ad_drole_clawR5 = 14955;
constexpr int ad_drole_clawR6 = 14956;
constexpr int ad_drole_clawR7 = 14957;
constexpr int ad_drole_clawR8 = 14958;
constexpr int ad_drole_clawR9 = 14959;
constexpr int ad_drole_clawR10 = 14960;
constexpr int ad_drole_clawR11 = 14961;
constexpr int ad_drole_clawR12 = 14962;
constexpr int ad_drole_clawR13 = 14963;
constexpr int ad_drole_clawR14 = 14964;
constexpr int ad_drole_clawR15 = 14965;
constexpr int ad_drole_clawR16 = 14966;
constexpr int ad_drole_clawL1 = 14967;
constexpr int ad_drole_clawL2 = 14968;
constexpr int ad_drole_clawL3 = 14969;
constexpr int ad_drole_clawL4 = 14970;
constexpr int ad_drole_clawL5 = 14971;
constexpr int ad_drole_clawL6 = 14972;
constexpr int ad_drole_clawL7 = 14973;
constexpr int ad_drole_clawL8 = 14974;
constexpr int ad_drole_clawL9 = 14975;
constexpr int ad_drole_clawL10 = 14976;
constexpr int ad_drole_clawL11 = 14977;
constexpr int ad_drole_clawL12 = 14978;
constexpr int ad_drole_clawL13 = 14979;
constexpr int ad_drole_clawL14 = 14980;
constexpr int ad_drole_clawL15 = 14981;
constexpr int ad_drole_clawL16 = 14982;
constexpr int ad_drole_melee = 14983;
constexpr int ad_drole_rocket1 = 14984;
constexpr int ad_drole_rocket2 = 14985;
constexpr int ad_drole_rocket3 = 14986;
constexpr int ad_drole_rocket4 = 14987;
constexpr int ad_drole_fire = 14988;
constexpr int ad_drole_magic1 = 14989;
constexpr int ad_drole_magic2 = 14990;
constexpr int ad_drole_magic3 = 14991;
constexpr int ad_drole_magic4 = 14992;
constexpr int ad_drole_magic5 = 14993;
constexpr int ad_drole_magic6 = 14994;
constexpr int ad_drole_magic7 = 14995;
constexpr int ad_drole_magic8 = 14996;
constexpr int ad_drole_magic9 = 14997;
constexpr int ad_drole_pain1 = 14998;
constexpr int ad_drole_pain2 = 14999;
constexpr int ad_drole_pain3 = 15000;
constexpr int ad_drole_pain4 = 15001;
constexpr int ad_drole_pain5 = 15002;
constexpr int ad_drole_pain6 = 15003;
constexpr int ad_drole_pain = 15004;
constexpr int ad_drole_death1 = 15005;
constexpr int ad_drole_death2 = 15006;
constexpr int ad_drole_death3 = 15007;
constexpr int ad_drole_death4 = 15008;
constexpr int ad_drole_death5 = 15009;
constexpr int ad_drole_death6 = 15010;
constexpr int ad_drole_death7 = 15011;
constexpr int ad_drole_death8 = 15012;
constexpr int ad_drole_death9 = 15013;
constexpr int ad_drole_death10 = 15014;
constexpr int ad_drole_death11 = 15015;
constexpr int ad_drole_death12 = 15016;
constexpr int ad_drole_death13 = 15017;
constexpr int ad_drole_death14 = 15018;
constexpr int ad_drole_death15 = 15019;
constexpr int ad_drole_death16 = 15020;
constexpr int ad_drole_death17 = 15021;
constexpr int ad_drole_death18 = 15022;
constexpr int ad_drole_death19 = 15023;
constexpr int ad_drole_death20 = 15024;
constexpr int ad_drole_death21 = 15025;
constexpr int ad_drole_death22 = 15026;
constexpr int ad_drole_death23 = 15027;
constexpr int ad_drole_death24 = 15028;
constexpr int ad_drole_death25 = 15029;
constexpr int ad_drole_death26 = 15030;
constexpr int ad_drole_die = 15031;
constexpr int ad_monster_drole = 15032;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_drole.qc:64
void ad_drole_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA1, 2);
	// void() ad_drole_standA1 =[ $standA1, ad_drole_standA2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_drole_standA2);
	QCPP_CALL(562166, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(562167, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:65
void ad_drole_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA2, 2);
	// void() ad_drole_standA2 =[ $standA2, ad_drole_standA3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_drole_standA3);
	QCPP_CALL(562170, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:66
void ad_drole_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA3, 2);
	// void() ad_drole_standA3 =[ $standA3, ad_drole_standA4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_drole_standA4);
	QCPP_CALL(562173, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:67
void ad_drole_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA4, 2);
	// void() ad_drole_standA4 =[ $standA4, ad_drole_standA5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_drole_standA5);
	QCPP_CALL(562176, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:68
void ad_drole_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA5, 2);
	// void() ad_drole_standA5 =[ $standA5, ad_drole_standA6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_drole_standA6);
	QCPP_CALL(562179, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:69
void ad_drole_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA6, 2);
	// void() ad_drole_standA6 =[ $standA6, ad_drole_standA7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_drole_standA7);
	QCPP_CALL(562182, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:70
void ad_drole_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA7, 2);
	// void() ad_drole_standA7 =[ $standA7, ad_drole_standA8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_drole_standA8);
	QCPP_CALL(562185, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:71
void ad_drole_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA8, 2);
	// void() ad_drole_standA8 =[ $standA8, ad_drole_standA9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_drole_standA9);
	QCPP_CALL(562188, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:72
void ad_drole_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA9, 2);
	// void() ad_drole_standA9 =[ $standA9, ad_drole_standA10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_drole_standA10);
	QCPP_CALL(562191, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:73
void ad_drole_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA10, 2);
	// void() ad_drole_standA10 =[ $standA10, ad_drole_standA11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_drole_standA11);
	QCPP_CALL(562194, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:74
void ad_drole_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA11, 2);
	// void() ad_drole_standA11 =[ $standA11, ad_drole_standA12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_drole_standA12);
	QCPP_CALL(562197, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:75
void ad_drole_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA12, 2);
	// void() ad_drole_standA12 =[ $standA12, ad_drole_standA13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_drole_standA13);
	QCPP_CALL(562200, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:76
void ad_drole_standA13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA13, 2);
	// void() ad_drole_standA13 =[ $standA13, ad_drole_standA14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_drole_standA14);
	QCPP_CALL(562203, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:77
void ad_drole_standA14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA14, 2);
	// void() ad_drole_standA14 =[ $standA14, ad_drole_standA15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_drole_standA15);
	QCPP_CALL(562206, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:78
void ad_drole_standA15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA15, 2);
	// void() ad_drole_standA15 =[ $standA15, ad_drole_standA16 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_drole_standA16);
	QCPP_CALL(562209, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:79
void ad_drole_standA16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA16, 2);
	// void() ad_drole_standA16 =[ $standA16, ad_drole_standA17 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_drole_standA17);
	QCPP_CALL(562212, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:80
void ad_drole_standA17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA17, 2);
	// void() ad_drole_standA17 =[ $standA17, ad_drole_standA18 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_drole_standA18);
	QCPP_CALL(562215, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:81
void ad_drole_standA18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA18, 2);
	// void() ad_drole_standA18 =[ $standA18, ad_drole_standA19 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_drole_standA19);
	QCPP_CALL(562218, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:82
void ad_drole_standA19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA19, 2);
	// void() ad_drole_standA19 =[ $standA19, ad_drole_standA20 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_drole_standA20);
	QCPP_CALL(562221, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:83
void ad_drole_standA20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA20, 2);
	// void() ad_drole_standA20 =[ $standA20, ad_drole_standA21 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_drole_standA21);
	QCPP_CALL(562224, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:84
void ad_drole_standA21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA21, 2);
	// void() ad_drole_standA21 =[ $standA21, ad_drole_standA22 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_drole_standA22);
	QCPP_CALL(562227, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:85
void ad_drole_standA22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA22, 2);
	// void() ad_drole_standA22 =[ $standA22, ad_drole_standA23 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_drole_standA23);
	QCPP_CALL(562230, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:86
void ad_drole_standA23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA23, 2);
	// void() ad_drole_standA23 =[ $standA23, ad_drole_standA24 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_drole_standA24);
	QCPP_CALL(562233, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:87
void ad_drole_standA24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA24, 2);
	// void() ad_drole_standA24 =[ $standA24, ad_drole_standA25 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_drole_standA25);
	QCPP_CALL(562236, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:88
void ad_drole_standA25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA25, 2);
	// void() ad_drole_standA25 =[ $standA25, ad_drole_standA26 ] {ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_drole_standA26);
	QCPP_CALL(562239, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:89
void ad_drole_standA26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA26, 2);
	// void() ad_drole_standA26 =[ $standA26, ad_drole_standA27 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_drole_standA27);
	QCPP_CALL(562242, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:90
void ad_drole_standA27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA27, 2);
	// void() ad_drole_standA27 =[ $standA27, ad_drole_standA28 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_drole_standA28);
	QCPP_CALL(562245, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:91
void ad_drole_standA28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA28, 2);
	// void() ad_drole_standA28 =[ $standA28, ad_drole_standA29 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_drole_standA29);
	QCPP_CALL(562248, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:92
void ad_drole_standA29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA29, 2);
	// void() ad_drole_standA29 =[ $standA29, ad_drole_standA30 ] {ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_drole_standA30);
	QCPP_CALL(562251, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:93
void ad_drole_standA30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA30, 2);
	// void() ad_drole_standA30 =[ $standA30, ad_drole_standC1 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_drole_standC1);
	QCPP_CALL(562254, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:96
void ad_drole_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB1, 2);
	// void() ad_drole_standB1 =[ $standB1, ad_drole_standB2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_drole_standB2);
	QCPP_CALL(562257, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(562258, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:97
void ad_drole_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB2, 2);
	// void() ad_drole_standB2 =[ $standB2, ad_drole_standB3 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_drole_standB3);
	QCPP_CALL(562261, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:98
void ad_drole_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB3, 2);
	// void() ad_drole_standB3 =[ $standB3, ad_drole_standB4 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_drole_standB4);
	QCPP_CALL(562264, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:99
void ad_drole_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB4, 2);
	// void() ad_drole_standB4 =[ $standB4, ad_drole_standB5 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_drole_standB5);
	QCPP_CALL(562267, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:100
void ad_drole_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB5, 2);
	// void() ad_drole_standB5 =[ $standB5, ad_drole_standB6 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_drole_standB6);
	QCPP_CALL(562270, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:101
void ad_drole_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB6, 2);
	// void() ad_drole_standB6 =[ $standB6, ad_drole_standB7 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_drole_standB7);
	QCPP_CALL(562273, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:102
void ad_drole_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB7, 2);
	// void() ad_drole_standB7 =[ $standB7, ad_drole_standB8 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_drole_standB8);
	QCPP_CALL(562276, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:103
void ad_drole_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB8, 2);
	// void() ad_drole_standB8 =[ $standB8, ad_drole_standB9 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_drole_standB9);
	QCPP_CALL(562279, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:104
void ad_drole_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB9, 2);
	// void() ad_drole_standB9 =[ $standB9, ad_drole_standB10 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_drole_standB10);
	QCPP_CALL(562282, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:105
void ad_drole_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB10, 2);
	// void() ad_drole_standB10 =[ $standB10, ad_drole_standB11 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_drole_standB11);
	QCPP_CALL(562285, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:106
void ad_drole_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB11, 2);
	// void() ad_drole_standB11 =[ $standB11, ad_drole_standB12 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_drole_standB12);
	QCPP_CALL(562288, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:107
void ad_drole_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB12, 2);
	// void() ad_drole_standB12 =[ $standB12, ad_drole_standB13 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_drole_standB13);
	QCPP_CALL(562291, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:108
void ad_drole_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB13, 2);
	// void() ad_drole_standB13 =[ $standB13, ad_drole_standB14 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_drole_standB14);
	QCPP_CALL(562294, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:109
void ad_drole_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB14, 2);
	// void() ad_drole_standB14 =[ $standB14, ad_drole_standB15 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_drole_standB15);
	QCPP_CALL(562297, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:110
void ad_drole_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB15, 2);
	// void() ad_drole_standB15 =[ $standB15, ad_drole_standB16 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_drole_standB16);
	QCPP_CALL(562300, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:111
void ad_drole_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB16, 2);
	// void() ad_drole_standB16 =[ $standB16, ad_drole_standB17 ] {ad_ai_stand();};
	QCPP_STATE(45.0f, G->ad_drole_standB17);
	QCPP_CALL(562303, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:112
void ad_drole_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB17, 2);
	// void() ad_drole_standB17 =[ $standB17, ad_drole_standB18 ] {ad_ai_stand();};
	QCPP_STATE(46.0f, G->ad_drole_standB18);
	QCPP_CALL(562306, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:113
void ad_drole_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB18, 2);
	// void() ad_drole_standB18 =[ $standB18, ad_drole_standB19 ] {ad_ai_stand();};
	QCPP_STATE(47.0f, G->ad_drole_standB19);
	QCPP_CALL(562309, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:114
void ad_drole_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB19, 2);
	// void() ad_drole_standB19 =[ $standB19, ad_drole_standB20 ] {ad_ai_stand();};
	QCPP_STATE(48.0f, G->ad_drole_standB20);
	QCPP_CALL(562312, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:115
void ad_drole_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB20, 2);
	// void() ad_drole_standB20 =[ $standB20, ad_drole_standB21 ] {ad_ai_stand();};
	QCPP_STATE(49.0f, G->ad_drole_standB21);
	QCPP_CALL(562315, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:116
void ad_drole_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB21, 2);
	// void() ad_drole_standB21 =[ $standB21, ad_drole_standB22 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_drole_standB22);
	QCPP_CALL(562318, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:117
void ad_drole_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB22, 2);
	// void() ad_drole_standB22 =[ $standB22, ad_drole_standB23 ] {ad_ai_stand();};
	QCPP_STATE(51.0f, G->ad_drole_standB23);
	QCPP_CALL(562321, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:118
void ad_drole_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB23, 2);
	// void() ad_drole_standB23 =[ $standB23, ad_drole_standB24 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_drole_standB24);
	QCPP_CALL(562324, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:119
void ad_drole_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB24, 2);
	// void() ad_drole_standB24 =[ $standB24, ad_drole_standB25 ] {ad_ai_stand();};
	QCPP_STATE(53.0f, G->ad_drole_standB25);
	QCPP_CALL(562327, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:120
void ad_drole_standB25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB25, 2);
	// void() ad_drole_standB25 =[ $standB25, ad_drole_standB26 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_drole_standB26);
	QCPP_CALL(562330, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:121
void ad_drole_standB26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB26, 2);
	// void() ad_drole_standB26 =[ $standB26, ad_drole_standB27 ] {ad_ai_stand();};
	QCPP_STATE(55.0f, G->ad_drole_standB27);
	QCPP_CALL(562333, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:122
void ad_drole_standB27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB27, 2);
	// void() ad_drole_standB27 =[ $standB27, ad_drole_standB28 ] {ad_ai_stand();};
	QCPP_STATE(56.0f, G->ad_drole_standB28);
	QCPP_CALL(562336, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:123
void ad_drole_standB28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB28, 2);
	// void() ad_drole_standB28 =[ $standB28, ad_drole_standB29 ] {ad_ai_stand();};
	QCPP_STATE(57.0f, G->ad_drole_standB29);
	QCPP_CALL(562339, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:124
void ad_drole_standB29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB29, 2);
	// void() ad_drole_standB29 =[ $standB29, ad_drole_standB30 ] {ad_ai_stand();};
	QCPP_STATE(58.0f, G->ad_drole_standB30);
	QCPP_CALL(562342, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:125
void ad_drole_standB30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB30, 2);
	// void() ad_drole_standB30 =[ $standB30, ad_drole_standB31 ] {ad_ai_stand();};
	QCPP_STATE(59.0f, G->ad_drole_standB31);
	QCPP_CALL(562345, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:126
void ad_drole_standB31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB31, 2);
	// void() ad_drole_standB31 =[ $standB31, ad_drole_standB32 ] {ad_ai_stand();};
	QCPP_STATE(60.0f, G->ad_drole_standB32);
	QCPP_CALL(562348, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:127
void ad_drole_standB32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB32, 2);
	// void() ad_drole_standB32 =[ $standB32, ad_drole_standB33 ] {ad_ai_stand();};
	QCPP_STATE(61.0f, G->ad_drole_standB33);
	QCPP_CALL(562351, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:128
void ad_drole_standB33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB33, 2);
	// void() ad_drole_standB33 =[ $standB33, ad_drole_standB34 ] {ad_ai_stand();};
	QCPP_STATE(62.0f, G->ad_drole_standB34);
	QCPP_CALL(562354, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:129
void ad_drole_standB34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB34, 2);
	// void() ad_drole_standB34 =[ $standB34, ad_drole_standB35 ] {ad_ai_stand();};
	QCPP_STATE(63.0f, G->ad_drole_standB35);
	QCPP_CALL(562357, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:130
void ad_drole_standB35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB35, 2);
	// void() ad_drole_standB35 =[ $standB35, ad_drole_standB36 ] {ad_ai_stand();};
	QCPP_STATE(64.0f, G->ad_drole_standB36);
	QCPP_CALL(562360, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:131
void ad_drole_standB36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB36, 2);
	// void() ad_drole_standB36 =[ $standB36, ad_drole_standB37 ] {ad_ai_stand();};
	QCPP_STATE(65.0f, G->ad_drole_standB37);
	QCPP_CALL(562363, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:132
void ad_drole_standB37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB37, 2);
	// void() ad_drole_standB37 =[ $standB37, ad_drole_standB38 ] {ad_ai_stand();};
	QCPP_STATE(66.0f, G->ad_drole_standB38);
	QCPP_CALL(562366, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:133
void ad_drole_standB38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB38, 2);
	// void() ad_drole_standB38 =[ $standB38, ad_drole_standB39 ] {ad_ai_stand();};
	QCPP_STATE(67.0f, G->ad_drole_standB39);
	QCPP_CALL(562369, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:134
void ad_drole_standB39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB39, 2);
	// void() ad_drole_standB39 =[ $standB39, ad_drole_standB40 ] {ad_ai_stand();};
	QCPP_STATE(68.0f, G->ad_drole_standB40);
	QCPP_CALL(562372, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:135
void ad_drole_standB40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB40, 2);
	// void() ad_drole_standB40 =[ $standB40, ad_drole_standC1 ] {ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_drole_standC1);
	QCPP_CALL(562375, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:138
void ad_drole_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC1, 2);
	// void() ad_drole_standC1 =[ $standC1, ad_drole_standC2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_drole_standC2);
	QCPP_CALL(562378, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(562379, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:139
void ad_drole_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC2, 2);
	// void() ad_drole_standC2 =[ $standC2, ad_drole_standC3 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_drole_standC3);
	QCPP_CALL(562382, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:140
void ad_drole_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC3, 2);
	// void() ad_drole_standC3 =[ $standC3, ad_drole_standC4 ] {ad_ai_stand();};
	QCPP_STATE(72.0f, G->ad_drole_standC4);
	QCPP_CALL(562385, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:141
void ad_drole_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC4, 2);
	// void() ad_drole_standC4 =[ $standC4, ad_drole_standC5 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_drole_standC5);
	QCPP_CALL(562388, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:142
void ad_drole_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC5, 2);
	// void() ad_drole_standC5 =[ $standC5, ad_drole_standC6 ] {ad_ai_stand();};
	QCPP_STATE(74.0f, G->ad_drole_standC6);
	QCPP_CALL(562391, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:143
void ad_drole_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC6, 2);
	// void() ad_drole_standC6 =[ $standC6, ad_drole_standC7 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_drole_standC7);
	QCPP_CALL(562394, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:144
void ad_drole_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC7, 2);
	// void() ad_drole_standC7 =[ $standC7, ad_drole_standC8 ] {ad_ai_stand();};
	QCPP_STATE(76.0f, G->ad_drole_standC8);
	QCPP_CALL(562397, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:145
void ad_drole_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC8, 2);
	// void() ad_drole_standC8 =[ $standC8, ad_drole_standC9 ] {ad_ai_stand();};
	QCPP_STATE(77.0f, G->ad_drole_standC9);
	QCPP_CALL(562400, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:146
void ad_drole_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC9, 2);
	// void() ad_drole_standC9 =[ $standC9, ad_drole_standC10 ] {ad_ai_stand();};
	QCPP_STATE(78.0f, G->ad_drole_standC10);
	QCPP_CALL(562403, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:147
void ad_drole_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC10, 2);
	// void() ad_drole_standC10 =[ $standC10, ad_drole_standC11 ] {ad_ai_stand();};
	QCPP_STATE(79.0f, G->ad_drole_standC11);
	QCPP_CALL(562406, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:148
void ad_drole_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC11, 2);
	// void() ad_drole_standC11 =[ $standC11, ad_drole_standC12 ] {ad_ai_stand();};
	QCPP_STATE(80.0f, G->ad_drole_standC12);
	QCPP_CALL(562409, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:149
void ad_drole_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC12, 2);
	// void() ad_drole_standC12 =[ $standC12, ad_drole_standC13 ] {ad_ai_stand();};
	QCPP_STATE(81.0f, G->ad_drole_standC13);
	QCPP_CALL(562412, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:150
void ad_drole_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC13, 2);
	// void() ad_drole_standC13 =[ $standC13, ad_drole_standC14 ] {ad_ai_stand();};
	QCPP_STATE(82.0f, G->ad_drole_standC14);
	QCPP_CALL(562415, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:151
void ad_drole_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC14, 2);
	// void() ad_drole_standC14 =[ $standC14, ad_drole_standC15 ] {ad_ai_stand();};
	QCPP_STATE(83.0f, G->ad_drole_standC15);
	QCPP_CALL(562418, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:152
void ad_drole_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC15, 2);
	// void() ad_drole_standC15 =[ $standC15, ad_drole_standC16 ] {ad_ai_stand();};
	QCPP_STATE(84.0f, G->ad_drole_standC16);
	QCPP_CALL(562421, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:153
void ad_drole_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC16, 2);
	// void() ad_drole_standC16 =[ $standC16, ad_drole_standC17 ] {ad_ai_stand();};
	QCPP_STATE(85.0f, G->ad_drole_standC17);
	QCPP_CALL(562424, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:154
void ad_drole_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC17, 2);
	// void() ad_drole_standC17 =[ $standC17, ad_drole_standC18 ] {ad_ai_stand();};
	QCPP_STATE(86.0f, G->ad_drole_standC18);
	QCPP_CALL(562427, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:155
void ad_drole_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC18, 2);
	// void() ad_drole_standC18 =[ $standC18, ad_drole_standC19 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_drole_standC19);
	QCPP_CALL(562430, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:156
void ad_drole_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC19, 2);
	// void() ad_drole_standC19 =[ $standC19, ad_drole_standC20 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_drole_standC20);
	QCPP_CALL(562433, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:157
void ad_drole_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC20, 2);
	// void() ad_drole_standC20 =[ $standC20, ad_drole_standC21 ] {ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_drole_standC21);
	QCPP_CALL(562436, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:158
void ad_drole_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC21, 2);
	// void() ad_drole_standC21 =[ $standC21, ad_drole_standC22 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_drole_standC22);
	QCPP_CALL(562439, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:159
void ad_drole_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC22, 2);
	// void() ad_drole_standC22 =[ $standC22, ad_drole_standC23 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_drole_standC23);
	QCPP_CALL(562442, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:160
void ad_drole_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC23, 2);
	// void() ad_drole_standC23 =[ $standC23, ad_drole_standC24 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_drole_standC24);
	QCPP_CALL(562445, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:161
void ad_drole_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC24, 2);
	// void() ad_drole_standC24 =[ $standC24, ad_drole_standC25 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_drole_standC25);
	QCPP_CALL(562448, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:162
void ad_drole_standC25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC25, 2);
	// void() ad_drole_standC25 =[ $standC25, ad_drole_standC26 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_drole_standC26);
	QCPP_CALL(562451, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:163
void ad_drole_standC26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC26, 2);
	// void() ad_drole_standC26 =[ $standC26, ad_drole_standC27 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_drole_standC27);
	QCPP_CALL(562454, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:164
void ad_drole_standC27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC27, 2);
	// void() ad_drole_standC27 =[ $standC27, ad_drole_standC28 ] {ad_ai_stand();};
	QCPP_STATE(96.0f, G->ad_drole_standC28);
	QCPP_CALL(562457, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:165
void ad_drole_standC28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC28, 2);
	// void() ad_drole_standC28 =[ $standC28, ad_drole_standC29 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_drole_standC29);
	QCPP_CALL(562460, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:166
void ad_drole_standC29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC29, 2);
	// void() ad_drole_standC29 =[ $standC29, ad_drole_standC30 ] {ad_ai_stand();};
	QCPP_STATE(98.0f, G->ad_drole_standC30);
	QCPP_CALL(562463, 0, qct::ad_ai_stand);
}

// ad/ad_mon_drole.qc:167
void ad_drole_standC30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC30, 4);
	// void() ad_drole_standC30 =[ $standC30, ad_drole_standC1 ] {
	QCPP_STATE(99.0f, G->ad_drole_standC1);
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = random();
		F(OFS_RETURN) = qbi::random();
		game::self ().set (&qfields::lefty, F(OFS_RETURN));
		// if (self.lefty < 0.3) self.think = ad_drole_standA1;
		if (E(G->self)->lefty < 0.300000012f)
		{
			game::self ().set (&qfields::think, G->ad_drole_standA1);
			// else if (self.lefty < 0.6) self.think = ad_drole_standB1;
		}
		else if (E(G->self)->lefty < 0.600000024f)
		{
			game::self ().set (&qfields::think, G->ad_drole_standB1);
			// else self.think = ad_drole_standC1;
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_drole_standC1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_drole.qc:180
void ad_drole_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk1, 3);
	// void() ad_drole_walk1 =[ $walk1, ad_drole_walk2 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(109.0f, G->ad_drole_walk2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562494, 1, qct::ad_monster_footstep);
	// ad_monster_idle_sound(); ad_ai_walk(10);};
	QCPP_CALL(562495, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(562497, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:182
void ad_drole_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk2, 3);
	// void() ad_drole_walk2 =[ $walk2, ad_drole_walk3 ] {ad_ai_walk(9);};
	QCPP_STATE(110.0f, G->ad_drole_walk3);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(562501, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:183
void ad_drole_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk3, 3);
	// void() ad_drole_walk3 =[ $walk3, ad_drole_walk4 ] {ad_ai_walk(9);};
	QCPP_STATE(111.0f, G->ad_drole_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(562505, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:184
void ad_drole_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk4, 3);
	// void() ad_drole_walk4 =[ $walk4, ad_drole_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(112.0f, G->ad_drole_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(562509, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:185
void ad_drole_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk5, 3);
	// void() ad_drole_walk5 =[ $walk5, ad_drole_walk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(6);};
	QCPP_STATE(113.0f, G->ad_drole_walk6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562513, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(562515, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:186
void ad_drole_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk6, 3);
	// void() ad_drole_walk6 =[ $walk6, ad_drole_walk7 ] {ad_ai_walk(12);};
	QCPP_STATE(114.0f, G->ad_drole_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(562519, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:187
void ad_drole_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk7, 3);
	// void() ad_drole_walk7 =[ $walk7, ad_drole_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(115.0f, G->ad_drole_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(562523, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:188
void ad_drole_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk8, 3);
	// void() ad_drole_walk8 =[ $walk8, ad_drole_walk1 ] {ad_ai_walk(3);};
	QCPP_STATE(116.0f, G->ad_drole_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(562527, 1, qct::ad_ai_walk);
}

// ad/ad_mon_drole.qc:198
void ad_drole_rage1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage1, 2);
	// void() ad_drole_rage1 = [ $run1, ad_drole_rage2 ] {ad_monster_idle_sound();ad_ai_run(27);};
	QCPP_STATE(123.0f, G->ad_drole_rage2);
	QCPP_CALL(562530, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562532, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:199
void ad_drole_rage2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage2, 3);
	// void() ad_drole_rage2 = [ $run2, ad_drole_rage3 ] {ad_ai_run(26);};
	QCPP_STATE(124.0f, G->ad_drole_rage3);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562536, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:200
void ad_drole_rage3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage3, 3);
	// void() ad_drole_rage3 = [ $run3, ad_drole_rage4 ] {ad_ai_run(30);};
	QCPP_STATE(125.0f, G->ad_drole_rage4);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562540, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:201
void ad_drole_rage4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage4, 3);
	// void() ad_drole_rage4 = [ $run4, ad_drole_rage5 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(28);};
	QCPP_STATE(126.0f, G->ad_drole_rage5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562544, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562546, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:202
void ad_drole_rage5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage5, 3);
	// void() ad_drole_rage5 = [ $run5, ad_drole_rage6 ] {ad_ai_run(27);};
	QCPP_STATE(127.0f, G->ad_drole_rage6);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562550, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:203
void ad_drole_rage6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage6, 3);
	// void() ad_drole_rage6 = [ $run6, ad_drole_rage7 ] {ad_ai_run(26);};
	QCPP_STATE(128.0f, G->ad_drole_rage7);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562554, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:204
void ad_drole_rage7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage7, 3);
	// void() ad_drole_rage7 = [ $run7, ad_drole_rage8 ] {ad_ai_run(30);};
	QCPP_STATE(129.0f, G->ad_drole_rage8);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562558, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:205
void ad_drole_rage8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage8, 3);
	// void() ad_drole_rage8 = [ $run8, ad_drole_run ] {ad_monster_footstep(ad_FALSE); ad_ai_run(28);};
	QCPP_STATE(130.0f, G->ad_drole_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562562, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562564, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:208
void ad_drole_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run1, 3);
	// void() ad_drole_run1 = [ $walk1, ad_drole_run2 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(15);};
	QCPP_STATE(109.0f, G->ad_drole_run2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562568, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(562570, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:209
void ad_drole_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run2, 2);
	// void() ad_drole_run2 = [ $walk2, ad_drole_run3 ] {ad_monster_idle_sound();ad_ai_run(14);};
	QCPP_STATE(110.0f, G->ad_drole_run3);
	QCPP_CALL(562573, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(562575, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:210
void ad_drole_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run3, 3);
	// void() ad_drole_run3 = [ $walk3, ad_drole_run4 ] {ad_ai_run(14);};
	QCPP_STATE(111.0f, G->ad_drole_run4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(562579, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:211
void ad_drole_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run4, 3);
	// void() ad_drole_run4 = [ $walk4, ad_drole_run5 ] {ad_ai_run(10);};
	QCPP_STATE(112.0f, G->ad_drole_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(562583, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:212
void ad_drole_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run5, 3);
	// void() ad_drole_run5 = [ $walk5, ad_drole_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(11);};
	QCPP_STATE(113.0f, G->ad_drole_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562587, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(562589, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:213
void ad_drole_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run6, 3);
	// void() ad_drole_run6 = [ $walk6, ad_drole_run7 ] {ad_ai_run(17);};
	QCPP_STATE(114.0f, G->ad_drole_run7);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(562593, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:214
void ad_drole_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run7, 3);
	// void() ad_drole_run7 = [ $walk7, ad_drole_run8 ] {ad_ai_run(13);};
	QCPP_STATE(115.0f, G->ad_drole_run8);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(562597, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:215
void ad_drole_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run8, 3);
	// void() ad_drole_run8 = [ $walk8, ad_drole_run ] {ad_ai_run(8);};
	QCPP_STATE(116.0f, G->ad_drole_run);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(562601, 1, qct::ad_ai_run);
}

// ad/ad_mon_drole.qc:219
void ad_drole_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run, 3);
	// if (self.ad_attack_rage) ad_drole_rage1();
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		qc::ad_drole_rage1();
		// };
		return;
	}
	// else ad_drole_run1();
	qc::ad_drole_run1();
	// };
}

// ad/ad_mon_drole.qc:228
void ad_drole_claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_claw, 2);
	float ad_ldmg;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin();
	qc::ad_ai_face();
	qc::VR_MeleeArc_TurnEnd();
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable(50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDROLE1,ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE) // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F(OFS_RETURN) = qc::ad_ai_checkmelee(G->VR_GREN_BOUNCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI(!qc::VR_MeleeBlow(F(OFS_RETURN), float(ad_side != 0.0f), G->cVR_OffHand));
	// || !self.enemy.takedamage) {
	if (!t0)
	{
		t1 = QI(!E(E(G->self)->enemy)->takedamage);
	}
	if (QF(t0) || QF(t1))
	{
		// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68991, "drole/swipe.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "drole/strike1.wav", 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68992, "drole/strike1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "drole/strike2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68993, "drole/strike2.wav"), 1.0f, G->TRUE_);
		// ad_ldmg = 12 + 6*random();
	}
	t0 = QI(6.0f * qbi::random());
	ad_ldmg = 12.0f + QF(t0);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_side);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// };
}

// ad/ad_mon_drole.qc:256
void ad_drole_charge (float ad_ragespd)
{
	const FnFrame frame (fnum::ad_drole_charge, 3);
	const Ent self = game::self ();
	// if (self.ad_attack_rage) ad_ai_charge(ad_ragespd);
	if (self->ad_attack_rage != 0.0f)
	{
		qc::ad_ai_charge(ad_ragespd);
		// }
		return;
	}
	// else ad_ai_charge(rint(ad_ragespd*0.7));
	qc::ad_ai_charge(qbi::rint(ad_ragespd * 0.699999988f));
	// }
}

// ad/ad_mon_drole.qc:264
void ad_drole_clawR1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR1, 3);
	// void() ad_drole_clawR1 = [ $clawR1, ad_drole_clawR2 ] {ad_drole_charge(27);};
	QCPP_STATE(137.0f, G->ad_drole_clawR2);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562692, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:265
void ad_drole_clawR2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR2, 3);
	// void() ad_drole_clawR2 = [ $clawR2, ad_drole_clawR3 ] {ad_drole_charge(26);
	QCPP_STATE(138.0f, G->ad_drole_clawR3);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562696, 1, qct::ad_drole_charge);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68991, "drole/swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(562702, 5, qct::sound);
}

// ad/ad_mon_drole.qc:267
void ad_drole_clawR3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR3, 3);
	// void() ad_drole_clawR3 = [ $clawR3, ad_drole_clawR4 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(139.0f, G->ad_drole_clawR4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562706, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562708, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:268
void ad_drole_clawR4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR4, 3);
	// void() ad_drole_clawR4 = [ $clawR4, ad_drole_clawR5 ] {ad_drole_charge(28);};
	QCPP_STATE(140.0f, G->ad_drole_clawR5);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562712, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:269
void ad_drole_clawR5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR5, 3);
	// void() ad_drole_clawR5 = [ $clawR5, ad_drole_clawR6 ] {ad_drole_charge(27);
	QCPP_STATE(141.0f, G->ad_drole_clawR6);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562716, 1, qct::ad_drole_charge);
	// ad_drole_claw(-250);};
	F(OFS_PARM0) = -250.0f;
	QCPP_CALL(562718, 1, qct::ad_drole_claw);
}

// ad/ad_mon_drole.qc:271
void ad_drole_clawR6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR6, 3);
	// void() ad_drole_clawR6 = [ $clawR6, ad_drole_clawR7 ] {ad_drole_charge(26);};
	QCPP_STATE(142.0f, G->ad_drole_clawR7);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562722, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:272
void ad_drole_clawR7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR7, 3);
	// void() ad_drole_clawR7 = [ $clawR7, ad_drole_clawR8 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(143.0f, G->ad_drole_clawR8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562726, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562728, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:273
void ad_drole_clawR8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR8, 3);
	// void() ad_drole_clawR8 = [ $clawR8, ad_drole_clawR9 ] {ad_drole_charge(28);};
	QCPP_STATE(144.0f, G->ad_drole_clawR9);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562732, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:274
void ad_drole_clawR9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR9, 3);
	// void() ad_drole_clawR9 = [ $clawR9, ad_drole_clawR10 ] {ad_drole_charge(27);};
	QCPP_STATE(145.0f, G->ad_drole_clawR10);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562736, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:275
void ad_drole_clawR10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR10, 3);
	// void() ad_drole_clawR10 = [ $clawR10, ad_drole_clawR11 ] {ad_drole_charge(26);};
	QCPP_STATE(146.0f, G->ad_drole_clawR11);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562740, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:276
void ad_drole_clawR11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR11, 3);
	// void() ad_drole_clawR11 = [ $clawR11, ad_drole_clawR12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	QCPP_STATE(147.0f, G->ad_drole_clawR12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562744, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562746, 1, qct::ad_drole_charge);
	// ad_drole_claw(-250);};
	F(OFS_PARM0) = -250.0f;
	QCPP_CALL(562748, 1, qct::ad_drole_claw);
}

// ad/ad_mon_drole.qc:278
void ad_drole_clawR12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR12, 3);
	// void() ad_drole_clawR12 = [ $clawR12, ad_drole_clawR13 ] {ad_drole_charge(28);};
	QCPP_STATE(148.0f, G->ad_drole_clawR13);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562752, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:279
void ad_drole_clawR13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR13, 3);
	// void() ad_drole_clawR13 = [ $clawR13, ad_drole_clawR14 ] {ad_drole_charge(27);};
	QCPP_STATE(149.0f, G->ad_drole_clawR14);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562756, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:280
void ad_drole_clawR14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR14, 3);
	// void() ad_drole_clawR14 = [ $clawR14, ad_drole_clawR15 ] {ad_drole_charge(26);
	QCPP_STATE(150.0f, G->ad_drole_clawR15);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562760, 1, qct::ad_drole_charge);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68991, "drole/swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(562766, 5, qct::sound);
}

// ad/ad_mon_drole.qc:282
void ad_drole_clawR15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR15, 3);
	// void() ad_drole_clawR15 = [ $clawR15, ad_drole_clawR16 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(151.0f, G->ad_drole_clawR16);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562770, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562772, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:283
void ad_drole_clawR16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR16, 3);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	bool t0;
	// void() ad_drole_clawR16 = [ $clawR16, ad_drole_run ] {ad_drole_charge(28);
	QCPP_STATE(152.0f, G->ad_drole_run);
	qc::ad_drole_charge(28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random() < 0.5f && qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawL1();
		t1 = QI(E(self->enemy)->health > 0.0f);
	}
	if ((t0 && QF(t1)) && qc::ad_visible(QI(self->enemy.bits ())))
	{
		qc::ad_drole_clawL1();
	}
	// };
}

// ad/ad_mon_drole.qc:289
void ad_drole_clawL1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL1, 3);
	// void() ad_drole_clawL1 = [ $clawL1, ad_drole_clawL2 ] {ad_drole_charge(27);};
	QCPP_STATE(153.0f, G->ad_drole_clawL2);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562798, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:290
void ad_drole_clawL2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL2, 3);
	// void() ad_drole_clawL2 = [ $clawL2, ad_drole_clawL3 ] {ad_drole_charge(26);
	QCPP_STATE(154.0f, G->ad_drole_clawL3);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562802, 1, qct::ad_drole_charge);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68991, "drole/swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(562808, 5, qct::sound);
}

// ad/ad_mon_drole.qc:292
void ad_drole_clawL3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL3, 3);
	// void() ad_drole_clawL3 = [ $clawL3, ad_drole_clawL4 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(155.0f, G->ad_drole_clawL4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562812, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562814, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:293
void ad_drole_clawL4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL4, 3);
	// void() ad_drole_clawL4 = [ $clawL4, ad_drole_clawL5 ] {ad_drole_charge(28);};
	QCPP_STATE(156.0f, G->ad_drole_clawL5);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562818, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:294
void ad_drole_clawL5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL5, 3);
	// void() ad_drole_clawL5 = [ $clawL5, ad_drole_clawL6 ] {ad_drole_charge(27);
	QCPP_STATE(157.0f, G->ad_drole_clawL6);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562822, 1, qct::ad_drole_charge);
	// ad_drole_claw(250);};
	F(OFS_PARM0) = 250.0f;
	QCPP_CALL(562824, 1, qct::ad_drole_claw);
}

// ad/ad_mon_drole.qc:296
void ad_drole_clawL6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL6, 3);
	// void() ad_drole_clawL6 = [ $clawL6, ad_drole_clawL7 ] {ad_drole_charge(26);};
	QCPP_STATE(158.0f, G->ad_drole_clawL7);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562828, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:297
void ad_drole_clawL7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL7, 3);
	// void() ad_drole_clawL7 = [ $clawL7, ad_drole_clawL8 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(159.0f, G->ad_drole_clawL8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562832, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562834, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:298
void ad_drole_clawL8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL8, 3);
	// void() ad_drole_clawL8 = [ $clawL8, ad_drole_clawL9 ] {ad_drole_charge(28);};
	QCPP_STATE(160.0f, G->ad_drole_clawL9);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562838, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:299
void ad_drole_clawL9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL9, 3);
	// void() ad_drole_clawL9 = [ $clawL9, ad_drole_clawL10 ] {ad_drole_charge(27);};
	QCPP_STATE(161.0f, G->ad_drole_clawL10);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562842, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:300
void ad_drole_clawL10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL10, 3);
	// void() ad_drole_clawL10 = [ $clawL10, ad_drole_clawL11 ] {ad_drole_charge(26);};
	QCPP_STATE(162.0f, G->ad_drole_clawL11);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562846, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:301
void ad_drole_clawL11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL11, 3);
	// void() ad_drole_clawL11 = [ $clawL11, ad_drole_clawL12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	QCPP_STATE(163.0f, G->ad_drole_clawL12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562850, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562852, 1, qct::ad_drole_charge);
	// ad_drole_claw(250);};
	F(OFS_PARM0) = 250.0f;
	QCPP_CALL(562854, 1, qct::ad_drole_claw);
}

// ad/ad_mon_drole.qc:303
void ad_drole_clawL12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL12, 3);
	// void() ad_drole_clawL12 = [ $clawL12, ad_drole_clawL13 ] {ad_drole_charge(28);};
	QCPP_STATE(164.0f, G->ad_drole_clawL13);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(562858, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:304
void ad_drole_clawL13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL13, 3);
	// void() ad_drole_clawL13 = [ $clawL13, ad_drole_clawL14 ] {ad_drole_charge(27);};
	QCPP_STATE(165.0f, G->ad_drole_clawL14);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(562862, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:305
void ad_drole_clawL14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL14, 3);
	// void() ad_drole_clawL14 = [ $clawL14, ad_drole_clawL15 ] {ad_drole_charge(26);
	QCPP_STATE(166.0f, G->ad_drole_clawL15);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(562866, 1, qct::ad_drole_charge);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68991, "drole/swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(562872, 5, qct::sound);
}

// ad/ad_mon_drole.qc:307
void ad_drole_clawL15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL15, 3);
	// void() ad_drole_clawL15 = [ $clawL15, ad_drole_clawL16 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	QCPP_STATE(167.0f, G->ad_drole_clawL16);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(562876, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(562878, 1, qct::ad_drole_charge);
}

// ad/ad_mon_drole.qc:308
void ad_drole_clawL16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL16, 3);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	bool t0;
	// void() ad_drole_clawL16 = [ $clawL16, ad_drole_run ] {ad_drole_charge(28);
	QCPP_STATE(168.0f, G->ad_drole_run);
	qc::ad_drole_charge(28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random() < 0.5f && qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawR1();
		t1 = QI(E(self->enemy)->health > 0.0f);
	}
	if ((t0 && QF(t1)) && qc::ad_visible(QI(self->enemy.bits ())))
	{
		qc::ad_drole_clawR1();
	}
	// };
}

// ad/ad_mon_drole.qc:315
void ad_drole_melee ()
{
	const FnFrame frame (fnum::ad_drole_melee, 1);
	bool t0;
	// if (random() < 0.5) ad_drole_clawR1();
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		qc::ad_drole_clawR1();
		// };
		return;
	}
	// else ad_drole_clawL1();
	qc::ad_drole_clawL1();
	// };
}

// ad/ad_mon_drole.qc:328
void ad_drole_rocket1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket1, 5);
	const Ent self = game::self ();
	// void() ad_drole_rocket1 = [ 1, ad_drole_rocket2 ] {self.nextthink = time + 0.2;};
	QCPP_STATE(1.0f, G->ad_drole_rocket2);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// ad/ad_mon_drole.qc:329
void ad_drole_rocket2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket2, 6);
	const Ent self = game::self ();
	// void() ad_drole_rocket2 = [ 2, ad_drole_rocket3 ] {self.velocity = self.velocity * 1.5;};
	QCPP_STATE(2.0f, G->ad_drole_rocket3);
	self.set (&qfields::velocity, self->velocity * 1.5f);
}

// ad/ad_mon_drole.qc:330
void ad_drole_rocket3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket3, 6);
	const Ent self = game::self ();
	// void() ad_drole_rocket3 = [ 3, ad_drole_rocket4 ] {self.velocity = self.velocity * 1.5;};
	QCPP_STATE(3.0f, G->ad_drole_rocket4);
	self.set (&qfields::velocity, self->velocity * 1.5f);
}

// ad/ad_mon_drole.qc:331
void ad_drole_rocket4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket4, 6);
	const Ent self = game::self ();
	// void() ad_drole_rocket4 = [ 3, ad_SUB_Remove ] {
	QCPP_STATE(3.0f, G->ad_SUB_Remove);
	// self.nextthink = time + 5;
	self.set (&qfields::nextthink, G->time + 5.0f);
	// if (ad_skill == ad_SKILL_EASY) self.velocity = self.velocity * 3.5;
	if (G->ad_skill == G->cVR_OffHand)
	{
		self.set (&qfields::velocity, self->velocity * 3.5f);
		// };
		return;
	}
	// else self.velocity = self.velocity * 4.5;
	self.set (&qfields::velocity, self->velocity * 4.5f);
	// };
}

// ad/ad_mon_drole.qc:339
void ad_drole_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if (VR_AimCone_Wait(ad_drole_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_drole_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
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
	// self.ad_attack_speed = 80;
	self.set (&qfields::ad_attack_speed, 80.0f);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_dir = normalize((self.ad_attack_track + '0 0 -8') - ad_org);
	ad_dir = qbi::normalize((self->ad_attack_track + glm::vec3(0.0f, 0.0f, -8.0f)) - ad_org);
	// ad_avel = ad_avel = ad_vecrand(100,200,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
	ad_avel = QV(OFS_RETURN);
	ad_avel = QV(OFS_RETURN);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_DROLE, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DROLE, self->ad_attack_speed);
	// };
}

// ad/ad_mon_drole.qc:356
void ad_drole_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic1, 11);
	const Ent self = game::self ();
	glm::vec3 v0;
	// void() ad_drole_magic1 = [ $magic1, ad_drole_magic2 ] {
	QCPP_STATE(100.0f, G->ad_drole_magic2);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E(self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound(self, ad_CHAN_WEAPON, "drole/fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68994, "drole/fire.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_drole.qc:360
void ad_drole_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic2, 2);
	// void() ad_drole_magic2 = [ $magic2, ad_drole_magic3 ] {ad_ai_trackenemy();};
	QCPP_STATE(101.0f, G->ad_drole_magic3);
	QCPP_CALL(562994, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_drole.qc:361
void ad_drole_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic3, 2);
	// void() ad_drole_magic3 = [ $magic3, ad_drole_magic4 ] {ad_ai_trackenemy();};
	QCPP_STATE(102.0f, G->ad_drole_magic4);
	QCPP_CALL(562997, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_drole.qc:362
void ad_drole_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic4, 2);
	// void() ad_drole_magic4 = [ $magic4, ad_drole_magic5 ] {ad_ai_trackenemy();ad_drole_fire();};
	QCPP_STATE(103.0f, G->ad_drole_magic5);
	QCPP_CALL(563000, 0, qct::ad_ai_trackenemy);
	QCPP_CALL(563001, 0, qct::ad_drole_fire);
}

// ad/ad_mon_drole.qc:363
void ad_drole_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic5, 2);
	// void() ad_drole_magic5 = [ $magic5, ad_drole_magic6 ] {ad_ai_face();};
	QCPP_STATE(104.0f, G->ad_drole_magic6);
	QCPP_CALL(563004, 0, qct::ad_ai_face);
}

// ad/ad_mon_drole.qc:364
void ad_drole_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic6, 2);
	// void() ad_drole_magic6 = [ $magic6, ad_drole_magic7 ] {ad_ai_face();};
	QCPP_STATE(105.0f, G->ad_drole_magic7);
	QCPP_CALL(563007, 0, qct::ad_ai_face);
}

// ad/ad_mon_drole.qc:365
void ad_drole_magic7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic7, 2);
	// void() ad_drole_magic7 = [ $magic7, ad_drole_magic8 ] {ad_ai_face();};
	QCPP_STATE(106.0f, G->ad_drole_magic8);
	QCPP_CALL(563010, 0, qct::ad_ai_face);
}

// ad/ad_mon_drole.qc:366
void ad_drole_magic8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic8, 2);
	// void() ad_drole_magic8 = [ $magic8, ad_drole_magic9 ] {ad_ai_face();};
	QCPP_STATE(107.0f, G->ad_drole_magic9);
	QCPP_CALL(563013, 0, qct::ad_ai_face);
}

// ad/ad_mon_drole.qc:367
void ad_drole_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic9, 2);
	// void() ad_drole_magic9 = [ $magic9, ad_drole_run ] {ad_ai_face();};
	QCPP_STATE(108.0f, G->ad_drole_run);
	QCPP_CALL(563016, 0, qct::ad_ai_face);
}

// ad/ad_mon_drole.qc:370
void ad_drole_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain1, 3);
	// void() ad_drole_pain1 = [ $pain1, ad_drole_pain2 ] {ad_ai_back(8);};
	QCPP_STATE(131.0f, G->ad_drole_pain2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(563020, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:371
void ad_drole_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain2, 3);
	// void() ad_drole_pain2 = [ $pain2, ad_drole_pain3 ] {ad_ai_back(10);};
	QCPP_STATE(132.0f, G->ad_drole_pain3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(563024, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:372
void ad_drole_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain3, 3);
	// void() ad_drole_pain3 = [ $pain3, ad_drole_pain4 ] {ad_ai_back(10);};
	QCPP_STATE(133.0f, G->ad_drole_pain4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(563028, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:373
void ad_drole_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain4, 3);
	// void() ad_drole_pain4 = [ $pain4, ad_drole_pain5 ] {ad_ai_back(8);};
	QCPP_STATE(134.0f, G->ad_drole_pain5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(563032, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:374
void ad_drole_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain5, 3);
	// void() ad_drole_pain5 = [ $pain5, ad_drole_pain6 ] {ad_ai_back(6);};
	QCPP_STATE(135.0f, G->ad_drole_pain6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(563036, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:375
void ad_drole_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain6, 3);
	// void() ad_drole_pain6 = [ $pain6, ad_drole_run ] {ad_ai_back(4);};
	QCPP_STATE(136.0f, G->ad_drole_run);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563040, 1, qct::ad_ai_back);
}

// ad/ad_mon_drole.qc:379
void ad_drole_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_attack_rage) sound (self, ad_CHAN_VOICE, "drole/enrage.wav", 0.5, ad_ATTN_NORM);
		if (self->ad_attack_rage != 0.0f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(68995, "drole/enrage.wav"), 0.5f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_drole_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_drole_pain1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_drole_pain1 ();
			qc::ad_drole_pain1();
		}
		// };
	}
}

// ad/ad_mon_drole.qc:399
void ad_drole_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death1, 2);
	// void() ad_drole_death1 = [ $death1, ad_drole_death2 ] {};
	QCPP_STATE(169.0f, G->ad_drole_death2);
}

// ad/ad_mon_drole.qc:400
void ad_drole_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death2, 2);
	// void() ad_drole_death2 = [ $death2, ad_drole_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(170.0f, G->ad_drole_death3);
	QCPP_CALL(563082, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_drole.qc:401
void ad_drole_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death3, 2);
	// void() ad_drole_death3 = [ $death3, ad_drole_death4 ] {ad_monster_check_gib();
	QCPP_STATE(171.0f, G->ad_drole_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_drole.qc:403
void ad_drole_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death4, 2);
	// void() ad_drole_death4 = [ $death4, ad_drole_death5 ] {};
	QCPP_STATE(172.0f, G->ad_drole_death5);
}

// ad/ad_mon_drole.qc:404
void ad_drole_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death5, 2);
	// void() ad_drole_death5 = [ $death5, ad_drole_death6 ] {};
	QCPP_STATE(173.0f, G->ad_drole_death6);
}

// ad/ad_mon_drole.qc:405
void ad_drole_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death6, 2);
	// void() ad_drole_death6 = [ $death6, ad_drole_death7 ] {};
	QCPP_STATE(174.0f, G->ad_drole_death7);
}

// ad/ad_mon_drole.qc:406
void ad_drole_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death7, 2);
	// void() ad_drole_death7 = [ $death7, ad_drole_death8 ] {};
	QCPP_STATE(175.0f, G->ad_drole_death8);
}

// ad/ad_mon_drole.qc:407
void ad_drole_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death8, 2);
	// void() ad_drole_death8 = [ $death8, ad_drole_death9 ] {};
	QCPP_STATE(176.0f, G->ad_drole_death9);
}

// ad/ad_mon_drole.qc:408
void ad_drole_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death9, 2);
	// void() ad_drole_death9 = [ $death9, ad_drole_death10 ] {};
	QCPP_STATE(177.0f, G->ad_drole_death10);
}

// ad/ad_mon_drole.qc:409
void ad_drole_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death10, 2);
	// void() ad_drole_death10 = [ $death10, ad_drole_death11 ] {};
	QCPP_STATE(178.0f, G->ad_drole_death11);
}

// ad/ad_mon_drole.qc:410
void ad_drole_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death11, 2);
	// void() ad_drole_death11 = [ $death11, ad_drole_death12 ] {};
	QCPP_STATE(179.0f, G->ad_drole_death12);
}

// ad/ad_mon_drole.qc:411
void ad_drole_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death12, 2);
	// void() ad_drole_death12 = [ $death12, ad_drole_death13 ] {};
	QCPP_STATE(180.0f, G->ad_drole_death13);
}

// ad/ad_mon_drole.qc:412
void ad_drole_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death13, 2);
	// void() ad_drole_death13 = [ $death13, ad_drole_death14 ] {};
	QCPP_STATE(181.0f, G->ad_drole_death14);
}

// ad/ad_mon_drole.qc:413
void ad_drole_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death14, 2);
	// void() ad_drole_death14 = [ $death14, ad_drole_death15 ] {};
	QCPP_STATE(182.0f, G->ad_drole_death15);
}

// ad/ad_mon_drole.qc:414
void ad_drole_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death15, 2);
	// void() ad_drole_death15 = [ $death15, ad_drole_death16 ] {};
	QCPP_STATE(183.0f, G->ad_drole_death16);
}

// ad/ad_mon_drole.qc:415
void ad_drole_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death16, 2);
	// void() ad_drole_death16 = [ $death16, ad_drole_death17 ] {};
	QCPP_STATE(184.0f, G->ad_drole_death17);
}

// ad/ad_mon_drole.qc:416
void ad_drole_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death17, 2);
	// void() ad_drole_death17 = [ $death17, ad_drole_death18 ] {};
	QCPP_STATE(185.0f, G->ad_drole_death18);
}

// ad/ad_mon_drole.qc:417
void ad_drole_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death18, 2);
	// void() ad_drole_death18 = [ $death18, ad_drole_death19 ] {};
	QCPP_STATE(186.0f, G->ad_drole_death19);
}

// ad/ad_mon_drole.qc:418
void ad_drole_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death19, 2);
	// void() ad_drole_death19 = [ $death19, ad_drole_death20 ] {};
	QCPP_STATE(187.0f, G->ad_drole_death20);
}

// ad/ad_mon_drole.qc:419
void ad_drole_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death20, 2);
	// void() ad_drole_death20 = [ $death20, ad_drole_death21 ] {};
	QCPP_STATE(188.0f, G->ad_drole_death21);
}

// ad/ad_mon_drole.qc:420
void ad_drole_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death21, 2);
	// void() ad_drole_death21 = [ $death21, ad_drole_death22 ] {};
	QCPP_STATE(189.0f, G->ad_drole_death22);
}

// ad/ad_mon_drole.qc:421
void ad_drole_death22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death22, 2);
	// void() ad_drole_death22 = [ $death22, ad_drole_death23 ] {};
	QCPP_STATE(190.0f, G->ad_drole_death23);
}

// ad/ad_mon_drole.qc:422
void ad_drole_death23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death23, 2);
	// void() ad_drole_death23 = [ $death23, ad_drole_death24 ] {};
	QCPP_STATE(191.0f, G->ad_drole_death24);
}

// ad/ad_mon_drole.qc:423
void ad_drole_death24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death24, 2);
	// void() ad_drole_death24 = [ $death24, ad_drole_death25 ] {};
	QCPP_STATE(192.0f, G->ad_drole_death25);
}

// ad/ad_mon_drole.qc:424
void ad_drole_death25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death25, 2);
	// void() ad_drole_death25 = [ $death25, ad_drole_death26 ] {ad_monster_death_postcheck();};
	QCPP_STATE(193.0f, G->ad_drole_death26);
	QCPP_CALL(563132, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_drole.qc:425
void ad_drole_death26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death26, 2);
	// void() ad_drole_death26 = [ $death26, ad_drole_death26 ] {ad_monster_deadbody_check();};
	QCPP_STATE(194.0f, G->ad_drole_death26);
	QCPP_CALL(563135, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_drole.qc:429
void ad_drole_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "drole/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(68996, "drole/death.wav"), 1.0f, G->TRUE_);
		// ad_drole_death1 ();
		qc::ad_drole_death1();
	}
	// };
}

// ad/ad_mon_drole.qc:444
void ad_monster_drole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_drole, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_drole.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68997, "progs/mon_drole.mdl")));
	// self.ad_headmdl = "progs/h_drole.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(68998, "progs/h_drole.mdl")));
	// self.ad_gib1mdl = "progs/gib_drolearm1.mdl"; // Top arm (pose 1)
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68999, "progs/gib_drolearm1.mdl")));
	// self.ad_gib2mdl = "progs/gib_drolearm2.mdl"; // Top arm (pose 2)
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69000, "progs/gib_drolearm2.mdl")));
	// self.ad_gib3mdl = "progs/gib_droleleg1.mdl"; // stretched out leg
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69001, "progs/gib_droleleg1.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (ad_MODEL_PROJ_DROLE);  // growing fireball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_DROLE);
	// self.ad_idle_sound = "drole/idle.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69002, "drole/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound ("drole/enrage.wav"); // sight2.wav
	QBUILTIN(qb::precache_sound, QSTR(68995, "drole/enrage.wav"));
	// precache_sound ("drole/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(68996, "drole/death.wav"));
	// self.ad_pain_sound = "drole/pain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69003, "drole/pain.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound ("drole/fire.wav");  // Launch rockets
	QBUILTIN(qb::precache_sound, QSTR(68994, "drole/fire.wav"));
	// precache_sound ("drole/r_explode.wav"); // unique explosion sound
	QBUILTIN(qb::precache_sound, QSTR(67647, "drole/r_explode.wav"));
	// precache_sound ("drole/strike1.wav"); // melee impacts
	QBUILTIN(qb::precache_sound, QSTR(68992, "drole/strike1.wav"));
	// precache_sound ("drole/strike2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68993, "drole/strike2.wav"));
	// precache_sound ("drole/swipe.wav");  // Missed melee
	QBUILTIN(qb::precache_sound, QSTR(68991, "drole/swipe.wav"));
	// self.ad_sight_sound = "drole/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69004, "drole/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_DROLEGRN); // growing poisonball
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_DROLEGRN);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -60;    // Hard to gib
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 34';  // Middle of chest
	self.set (&qfields::ad_attack_offset, glm::vec3(0.0f, 0.0f, 34.0f));
	// self.ad_deathstring = " was decimated by a Drole\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69008, " was decimated by a Drole\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DroleCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DroleCheckAttack);
	// self.ad_th_stand = ad_drole_standC1;
	self.set (&qfields::ad_th_stand, G->ad_drole_standC1);
	// self.ad_th_walk = ad_drole_walk1;
	self.set (&qfields::ad_th_walk, G->ad_drole_walk1);
	// self.ad_th_run = ad_drole_run;
	self.set (&qfields::ad_th_run, G->ad_drole_run);
	// self.ad_th_melee = ad_drole_melee;  // Claw attack
	self.set (&qfields::ad_th_melee, G->ad_drole_melee);
	// self.ad_th_missile = ad_drole_magic1;  // Fireball incoming!
	self.set (&qfields::ad_th_missile, G->ad_drole_magic1);
	// self.ad_th_updmissile = ad_drole_rocket1; // Update flying rocket
	self.set (&qfields::ad_th_updmissile, G->ad_drole_rocket1);
	// self.ad_th_pain = ad_drole_pain;
	self.set (&qfields::ad_th_pain, G->ad_drole_pain);
	// self.ad_th_die = ad_drole_die;
	self.set (&qfields::ad_th_die, G->ad_drole_die);
	// self.ad_classtype = ad_CT_MONDROLE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDROLE);
	// self.ad_classgroup = ad_CG_DEMON;
	self.set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_drole_standA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA1 ();
	QCPP_DONEG();
}
void ad_drole_standA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA2 ();
	QCPP_DONEG();
}
void ad_drole_standA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA3 ();
	QCPP_DONEG();
}
void ad_drole_standA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA4 ();
	QCPP_DONEG();
}
void ad_drole_standA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA5 ();
	QCPP_DONEG();
}
void ad_drole_standA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA6 ();
	QCPP_DONEG();
}
void ad_drole_standA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA7 ();
	QCPP_DONEG();
}
void ad_drole_standA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA8 ();
	QCPP_DONEG();
}
void ad_drole_standA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA9 ();
	QCPP_DONEG();
}
void ad_drole_standA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA10 ();
	QCPP_DONEG();
}
void ad_drole_standA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA11 ();
	QCPP_DONEG();
}
void ad_drole_standA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA12 ();
	QCPP_DONEG();
}
void ad_drole_standA13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA13 ();
	QCPP_DONEG();
}
void ad_drole_standA14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA14 ();
	QCPP_DONEG();
}
void ad_drole_standA15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA15 ();
	QCPP_DONEG();
}
void ad_drole_standA16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA16 ();
	QCPP_DONEG();
}
void ad_drole_standA17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA17 ();
	QCPP_DONEG();
}
void ad_drole_standA18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA18 ();
	QCPP_DONEG();
}
void ad_drole_standA19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA19 ();
	QCPP_DONEG();
}
void ad_drole_standA20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA20 ();
	QCPP_DONEG();
}
void ad_drole_standA21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA21 ();
	QCPP_DONEG();
}
void ad_drole_standA22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA22 ();
	QCPP_DONEG();
}
void ad_drole_standA23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA23 ();
	QCPP_DONEG();
}
void ad_drole_standA24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA24 ();
	QCPP_DONEG();
}
void ad_drole_standA25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA25 ();
	QCPP_DONEG();
}
void ad_drole_standA26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA26 ();
	QCPP_DONEG();
}
void ad_drole_standA27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA27 ();
	QCPP_DONEG();
}
void ad_drole_standA28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA28 ();
	QCPP_DONEG();
}
void ad_drole_standA29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA29 ();
	QCPP_DONEG();
}
void ad_drole_standA30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standA30 ();
	QCPP_DONEG();
}
void ad_drole_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB1 ();
	QCPP_DONEG();
}
void ad_drole_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB2 ();
	QCPP_DONEG();
}
void ad_drole_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB3 ();
	QCPP_DONEG();
}
void ad_drole_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB4 ();
	QCPP_DONEG();
}
void ad_drole_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB5 ();
	QCPP_DONEG();
}
void ad_drole_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB6 ();
	QCPP_DONEG();
}
void ad_drole_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB7 ();
	QCPP_DONEG();
}
void ad_drole_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB8 ();
	QCPP_DONEG();
}
void ad_drole_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB9 ();
	QCPP_DONEG();
}
void ad_drole_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB10 ();
	QCPP_DONEG();
}
void ad_drole_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB11 ();
	QCPP_DONEG();
}
void ad_drole_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB12 ();
	QCPP_DONEG();
}
void ad_drole_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB13 ();
	QCPP_DONEG();
}
void ad_drole_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB14 ();
	QCPP_DONEG();
}
void ad_drole_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB15 ();
	QCPP_DONEG();
}
void ad_drole_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB16 ();
	QCPP_DONEG();
}
void ad_drole_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB17 ();
	QCPP_DONEG();
}
void ad_drole_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB18 ();
	QCPP_DONEG();
}
void ad_drole_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB19 ();
	QCPP_DONEG();
}
void ad_drole_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB20 ();
	QCPP_DONEG();
}
void ad_drole_standB21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB21 ();
	QCPP_DONEG();
}
void ad_drole_standB22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB22 ();
	QCPP_DONEG();
}
void ad_drole_standB23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB23 ();
	QCPP_DONEG();
}
void ad_drole_standB24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB24 ();
	QCPP_DONEG();
}
void ad_drole_standB25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB25 ();
	QCPP_DONEG();
}
void ad_drole_standB26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB26 ();
	QCPP_DONEG();
}
void ad_drole_standB27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB27 ();
	QCPP_DONEG();
}
void ad_drole_standB28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB28 ();
	QCPP_DONEG();
}
void ad_drole_standB29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB29 ();
	QCPP_DONEG();
}
void ad_drole_standB30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB30 ();
	QCPP_DONEG();
}
void ad_drole_standB31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB31 ();
	QCPP_DONEG();
}
void ad_drole_standB32 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB32 ();
	QCPP_DONEG();
}
void ad_drole_standB33 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB33 ();
	QCPP_DONEG();
}
void ad_drole_standB34 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB34 ();
	QCPP_DONEG();
}
void ad_drole_standB35 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB35 ();
	QCPP_DONEG();
}
void ad_drole_standB36 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB36 ();
	QCPP_DONEG();
}
void ad_drole_standB37 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB37 ();
	QCPP_DONEG();
}
void ad_drole_standB38 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB38 ();
	QCPP_DONEG();
}
void ad_drole_standB39 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB39 ();
	QCPP_DONEG();
}
void ad_drole_standB40 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standB40 ();
	QCPP_DONEG();
}
void ad_drole_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC1 ();
	QCPP_DONEG();
}
void ad_drole_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC2 ();
	QCPP_DONEG();
}
void ad_drole_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC3 ();
	QCPP_DONEG();
}
void ad_drole_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC4 ();
	QCPP_DONEG();
}
void ad_drole_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC5 ();
	QCPP_DONEG();
}
void ad_drole_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC6 ();
	QCPP_DONEG();
}
void ad_drole_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC7 ();
	QCPP_DONEG();
}
void ad_drole_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC8 ();
	QCPP_DONEG();
}
void ad_drole_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC9 ();
	QCPP_DONEG();
}
void ad_drole_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC10 ();
	QCPP_DONEG();
}
void ad_drole_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC11 ();
	QCPP_DONEG();
}
void ad_drole_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC12 ();
	QCPP_DONEG();
}
void ad_drole_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC13 ();
	QCPP_DONEG();
}
void ad_drole_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC14 ();
	QCPP_DONEG();
}
void ad_drole_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC15 ();
	QCPP_DONEG();
}
void ad_drole_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC16 ();
	QCPP_DONEG();
}
void ad_drole_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC17 ();
	QCPP_DONEG();
}
void ad_drole_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC18 ();
	QCPP_DONEG();
}
void ad_drole_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC19 ();
	QCPP_DONEG();
}
void ad_drole_standC20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC20 ();
	QCPP_DONEG();
}
void ad_drole_standC21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC21 ();
	QCPP_DONEG();
}
void ad_drole_standC22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC22 ();
	QCPP_DONEG();
}
void ad_drole_standC23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC23 ();
	QCPP_DONEG();
}
void ad_drole_standC24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC24 ();
	QCPP_DONEG();
}
void ad_drole_standC25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC25 ();
	QCPP_DONEG();
}
void ad_drole_standC26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC26 ();
	QCPP_DONEG();
}
void ad_drole_standC27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC27 ();
	QCPP_DONEG();
}
void ad_drole_standC28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC28 ();
	QCPP_DONEG();
}
void ad_drole_standC29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC29 ();
	QCPP_DONEG();
}
void ad_drole_standC30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_standC30 ();
	QCPP_DONEG();
}
void ad_drole_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk1 ();
	QCPP_DONEG();
}
void ad_drole_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk2 ();
	QCPP_DONEG();
}
void ad_drole_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk3 ();
	QCPP_DONEG();
}
void ad_drole_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk4 ();
	QCPP_DONEG();
}
void ad_drole_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk5 ();
	QCPP_DONEG();
}
void ad_drole_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk6 ();
	QCPP_DONEG();
}
void ad_drole_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk7 ();
	QCPP_DONEG();
}
void ad_drole_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_walk8 ();
	QCPP_DONEG();
}
void ad_drole_rage1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage1 ();
	QCPP_DONEG();
}
void ad_drole_rage2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage2 ();
	QCPP_DONEG();
}
void ad_drole_rage3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage3 ();
	QCPP_DONEG();
}
void ad_drole_rage4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage4 ();
	QCPP_DONEG();
}
void ad_drole_rage5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage5 ();
	QCPP_DONEG();
}
void ad_drole_rage6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage6 ();
	QCPP_DONEG();
}
void ad_drole_rage7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage7 ();
	QCPP_DONEG();
}
void ad_drole_rage8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rage8 ();
	QCPP_DONEG();
}
void ad_drole_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run1 ();
	QCPP_DONEG();
}
void ad_drole_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run2 ();
	QCPP_DONEG();
}
void ad_drole_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run3 ();
	QCPP_DONEG();
}
void ad_drole_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run4 ();
	QCPP_DONEG();
}
void ad_drole_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run5 ();
	QCPP_DONEG();
}
void ad_drole_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run6 ();
	QCPP_DONEG();
}
void ad_drole_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run7 ();
	QCPP_DONEG();
}
void ad_drole_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run8 ();
	QCPP_DONEG();
}
void ad_drole_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_run ();
	QCPP_DONEG();
}
void ad_drole_claw ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_claw (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_drole_charge ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_charge (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_drole_clawR1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR1 ();
	QCPP_DONEG();
}
void ad_drole_clawR2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR2 ();
	QCPP_DONEG();
}
void ad_drole_clawR3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR3 ();
	QCPP_DONEG();
}
void ad_drole_clawR4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR4 ();
	QCPP_DONEG();
}
void ad_drole_clawR5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR5 ();
	QCPP_DONEG();
}
void ad_drole_clawR6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR6 ();
	QCPP_DONEG();
}
void ad_drole_clawR7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR7 ();
	QCPP_DONEG();
}
void ad_drole_clawR8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR8 ();
	QCPP_DONEG();
}
void ad_drole_clawR9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR9 ();
	QCPP_DONEG();
}
void ad_drole_clawR10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR10 ();
	QCPP_DONEG();
}
void ad_drole_clawR11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR11 ();
	QCPP_DONEG();
}
void ad_drole_clawR12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR12 ();
	QCPP_DONEG();
}
void ad_drole_clawR13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR13 ();
	QCPP_DONEG();
}
void ad_drole_clawR14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR14 ();
	QCPP_DONEG();
}
void ad_drole_clawR15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR15 ();
	QCPP_DONEG();
}
void ad_drole_clawR16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawR16 ();
	QCPP_DONEG();
}
void ad_drole_clawL1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL1 ();
	QCPP_DONEG();
}
void ad_drole_clawL2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL2 ();
	QCPP_DONEG();
}
void ad_drole_clawL3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL3 ();
	QCPP_DONEG();
}
void ad_drole_clawL4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL4 ();
	QCPP_DONEG();
}
void ad_drole_clawL5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL5 ();
	QCPP_DONEG();
}
void ad_drole_clawL6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL6 ();
	QCPP_DONEG();
}
void ad_drole_clawL7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL7 ();
	QCPP_DONEG();
}
void ad_drole_clawL8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL8 ();
	QCPP_DONEG();
}
void ad_drole_clawL9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL9 ();
	QCPP_DONEG();
}
void ad_drole_clawL10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL10 ();
	QCPP_DONEG();
}
void ad_drole_clawL11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL11 ();
	QCPP_DONEG();
}
void ad_drole_clawL12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL12 ();
	QCPP_DONEG();
}
void ad_drole_clawL13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL13 ();
	QCPP_DONEG();
}
void ad_drole_clawL14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL14 ();
	QCPP_DONEG();
}
void ad_drole_clawL15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL15 ();
	QCPP_DONEG();
}
void ad_drole_clawL16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_clawL16 ();
	QCPP_DONEG();
}
void ad_drole_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_melee ();
	QCPP_DONEG();
}
void ad_drole_rocket1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rocket1 ();
	QCPP_DONEG();
}
void ad_drole_rocket2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rocket2 ();
	QCPP_DONEG();
}
void ad_drole_rocket3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rocket3 ();
	QCPP_DONEG();
}
void ad_drole_rocket4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_rocket4 ();
	QCPP_DONEG();
}
void ad_drole_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_fire ();
	QCPP_DONEG();
}
void ad_drole_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic1 ();
	QCPP_DONEG();
}
void ad_drole_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic2 ();
	QCPP_DONEG();
}
void ad_drole_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic3 ();
	QCPP_DONEG();
}
void ad_drole_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic4 ();
	QCPP_DONEG();
}
void ad_drole_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic5 ();
	QCPP_DONEG();
}
void ad_drole_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic6 ();
	QCPP_DONEG();
}
void ad_drole_magic7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic7 ();
	QCPP_DONEG();
}
void ad_drole_magic8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic8 ();
	QCPP_DONEG();
}
void ad_drole_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_magic9 ();
	QCPP_DONEG();
}
void ad_drole_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain1 ();
	QCPP_DONEG();
}
void ad_drole_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain2 ();
	QCPP_DONEG();
}
void ad_drole_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain3 ();
	QCPP_DONEG();
}
void ad_drole_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain4 ();
	QCPP_DONEG();
}
void ad_drole_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain5 ();
	QCPP_DONEG();
}
void ad_drole_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain6 ();
	QCPP_DONEG();
}
void ad_drole_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_drole_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death1 ();
	QCPP_DONEG();
}
void ad_drole_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death2 ();
	QCPP_DONEG();
}
void ad_drole_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death3 ();
	QCPP_DONEG();
}
void ad_drole_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death4 ();
	QCPP_DONEG();
}
void ad_drole_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death5 ();
	QCPP_DONEG();
}
void ad_drole_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death6 ();
	QCPP_DONEG();
}
void ad_drole_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death7 ();
	QCPP_DONEG();
}
void ad_drole_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death8 ();
	QCPP_DONEG();
}
void ad_drole_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death9 ();
	QCPP_DONEG();
}
void ad_drole_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death10 ();
	QCPP_DONEG();
}
void ad_drole_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death11 ();
	QCPP_DONEG();
}
void ad_drole_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death12 ();
	QCPP_DONEG();
}
void ad_drole_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death13 ();
	QCPP_DONEG();
}
void ad_drole_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death14 ();
	QCPP_DONEG();
}
void ad_drole_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death15 ();
	QCPP_DONEG();
}
void ad_drole_death16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death16 ();
	QCPP_DONEG();
}
void ad_drole_death17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death17 ();
	QCPP_DONEG();
}
void ad_drole_death18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death18 ();
	QCPP_DONEG();
}
void ad_drole_death19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death19 ();
	QCPP_DONEG();
}
void ad_drole_death20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death20 ();
	QCPP_DONEG();
}
void ad_drole_death21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death21 ();
	QCPP_DONEG();
}
void ad_drole_death22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death22 ();
	QCPP_DONEG();
}
void ad_drole_death23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death23 ();
	QCPP_DONEG();
}
void ad_drole_death24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death24 ();
	QCPP_DONEG();
}
void ad_drole_death25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death25 ();
	QCPP_DONEG();
}
void ad_drole_death26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_death26 ();
	QCPP_DONEG();
}
void ad_drole_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_drole_die ();
	QCPP_DONEG();
}
void ad_monster_drole ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_drole ();
	QCPP_DONEG();
}
} // namespace qct
