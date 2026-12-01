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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm drole_death_wav {68996}; // "drole/death.wav"
constexpr game::StrImm drole_enrage_wav {68995}; // "drole/enrage.wav"
constexpr game::StrImm drole_fire_wav {68994}; // "drole/fire.wav"
constexpr game::StrImm drole_idle_wav {69002}; // "drole/idle.wav"
constexpr game::StrImm drole_pain_wav {69003}; // "drole/pain.wav"
constexpr game::StrImm drole_r_explode_wav {67647}; // "drole/r_explode.wav"
constexpr game::StrImm drole_sight_wav {69004}; // "drole/sight.wav"
constexpr game::StrImm drole_strike1_wav {68992}; // "drole/strike1.wav"
constexpr game::StrImm drole_strike2_wav {68993}; // "drole/strike2.wav"
constexpr game::StrImm drole_swipe_wav {68991}; // "drole/swipe.wav"
constexpr game::StrImm progs_gib_drolearm1_mdl {68999}; // "progs/gib_drolearm1.mdl"
constexpr game::StrImm progs_gib_drolearm2_mdl {69000}; // "progs/gib_drolearm2.mdl"
constexpr game::StrImm progs_gib_droleleg1_mdl {69001}; // "progs/gib_droleleg1.mdl"
constexpr game::StrImm progs_h_drole_mdl {68998}; // "progs/h_drole.mdl"
constexpr game::StrImm progs_mon_drole_mdl {68997}; // "progs/mon_drole.mdl"
constexpr game::StrImm was_decimated_by_a_drole_nl {69008}; // " was decimated by a Drole\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_drole.qc:64
void ad_drole_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA1);
	// void() ad_drole_standA1 =[ $standA1, ad_drole_standA2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_drole_standA2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:65
void ad_drole_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA2);
	// void() ad_drole_standA2 =[ $standA2, ad_drole_standA3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_drole_standA3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:66
void ad_drole_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA3);
	// void() ad_drole_standA3 =[ $standA3, ad_drole_standA4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_drole_standA4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:67
void ad_drole_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA4);
	// void() ad_drole_standA4 =[ $standA4, ad_drole_standA5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_drole_standA5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:68
void ad_drole_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA5);
	// void() ad_drole_standA5 =[ $standA5, ad_drole_standA6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_drole_standA6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:69
void ad_drole_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA6);
	// void() ad_drole_standA6 =[ $standA6, ad_drole_standA7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_drole_standA7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:70
void ad_drole_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA7);
	// void() ad_drole_standA7 =[ $standA7, ad_drole_standA8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_drole_standA8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:71
void ad_drole_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA8);
	// void() ad_drole_standA8 =[ $standA8, ad_drole_standA9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_drole_standA9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:72
void ad_drole_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA9);
	// void() ad_drole_standA9 =[ $standA9, ad_drole_standA10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_drole_standA10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:73
void ad_drole_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA10);
	// void() ad_drole_standA10 =[ $standA10, ad_drole_standA11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_drole_standA11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:74
void ad_drole_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA11);
	// void() ad_drole_standA11 =[ $standA11, ad_drole_standA12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_drole_standA12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:75
void ad_drole_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA12);
	// void() ad_drole_standA12 =[ $standA12, ad_drole_standA13 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_drole_standA13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:76
void ad_drole_standA13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA13);
	// void() ad_drole_standA13 =[ $standA13, ad_drole_standA14 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_drole_standA14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:77
void ad_drole_standA14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA14);
	// void() ad_drole_standA14 =[ $standA14, ad_drole_standA15 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_drole_standA15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:78
void ad_drole_standA15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA15);
	// void() ad_drole_standA15 =[ $standA15, ad_drole_standA16 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_drole_standA16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:79
void ad_drole_standA16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA16);
	// void() ad_drole_standA16 =[ $standA16, ad_drole_standA17 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_drole_standA17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:80
void ad_drole_standA17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA17);
	// void() ad_drole_standA17 =[ $standA17, ad_drole_standA18 ] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_drole_standA18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:81
void ad_drole_standA18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA18);
	// void() ad_drole_standA18 =[ $standA18, ad_drole_standA19 ] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_drole_standA19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:82
void ad_drole_standA19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA19);
	// void() ad_drole_standA19 =[ $standA19, ad_drole_standA20 ] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_drole_standA20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:83
void ad_drole_standA20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA20);
	// void() ad_drole_standA20 =[ $standA20, ad_drole_standA21 ] {ad_ai_stand();};
	game::self ().state (19.0f, G->ad_drole_standA21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:84
void ad_drole_standA21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA21);
	// void() ad_drole_standA21 =[ $standA21, ad_drole_standA22 ] {ad_ai_stand();};
	game::self ().state (20.0f, G->ad_drole_standA22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:85
void ad_drole_standA22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA22);
	// void() ad_drole_standA22 =[ $standA22, ad_drole_standA23 ] {ad_ai_stand();};
	game::self ().state (21.0f, G->ad_drole_standA23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:86
void ad_drole_standA23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA23);
	// void() ad_drole_standA23 =[ $standA23, ad_drole_standA24 ] {ad_ai_stand();};
	game::self ().state (22.0f, G->ad_drole_standA24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:87
void ad_drole_standA24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA24);
	// void() ad_drole_standA24 =[ $standA24, ad_drole_standA25 ] {ad_ai_stand();};
	game::self ().state (23.0f, G->ad_drole_standA25);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:88
void ad_drole_standA25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA25);
	// void() ad_drole_standA25 =[ $standA25, ad_drole_standA26 ] {ad_ai_stand();};
	game::self ().state (24.0f, G->ad_drole_standA26);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:89
void ad_drole_standA26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA26);
	// void() ad_drole_standA26 =[ $standA26, ad_drole_standA27 ] {ad_ai_stand();};
	game::self ().state (25.0f, G->ad_drole_standA27);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:90
void ad_drole_standA27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA27);
	// void() ad_drole_standA27 =[ $standA27, ad_drole_standA28 ] {ad_ai_stand();};
	game::self ().state (26.0f, G->ad_drole_standA28);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:91
void ad_drole_standA28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA28);
	// void() ad_drole_standA28 =[ $standA28, ad_drole_standA29 ] {ad_ai_stand();};
	game::self ().state (27.0f, G->ad_drole_standA29);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:92
void ad_drole_standA29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA29);
	// void() ad_drole_standA29 =[ $standA29, ad_drole_standA30 ] {ad_ai_stand();};
	game::self ().state (28.0f, G->ad_drole_standA30);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:93
void ad_drole_standA30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standA30);
	// void() ad_drole_standA30 =[ $standA30, ad_drole_standC1 ] {ad_ai_stand();};
	game::self ().state (29.0f, G->ad_drole_standC1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:96
void ad_drole_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB1);
	// void() ad_drole_standB1 =[ $standB1, ad_drole_standB2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (30.0f, G->ad_drole_standB2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:97
void ad_drole_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB2);
	// void() ad_drole_standB2 =[ $standB2, ad_drole_standB3 ] {ad_ai_stand();};
	game::self ().state (31.0f, G->ad_drole_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:98
void ad_drole_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB3);
	// void() ad_drole_standB3 =[ $standB3, ad_drole_standB4 ] {ad_ai_stand();};
	game::self ().state (32.0f, G->ad_drole_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:99
void ad_drole_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB4);
	// void() ad_drole_standB4 =[ $standB4, ad_drole_standB5 ] {ad_ai_stand();};
	game::self ().state (33.0f, G->ad_drole_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:100
void ad_drole_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB5);
	// void() ad_drole_standB5 =[ $standB5, ad_drole_standB6 ] {ad_ai_stand();};
	game::self ().state (34.0f, G->ad_drole_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:101
void ad_drole_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB6);
	// void() ad_drole_standB6 =[ $standB6, ad_drole_standB7 ] {ad_ai_stand();};
	game::self ().state (35.0f, G->ad_drole_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:102
void ad_drole_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB7);
	// void() ad_drole_standB7 =[ $standB7, ad_drole_standB8 ] {ad_ai_stand();};
	game::self ().state (36.0f, G->ad_drole_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:103
void ad_drole_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB8);
	// void() ad_drole_standB8 =[ $standB8, ad_drole_standB9 ] {ad_ai_stand();};
	game::self ().state (37.0f, G->ad_drole_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:104
void ad_drole_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB9);
	// void() ad_drole_standB9 =[ $standB9, ad_drole_standB10 ] {ad_ai_stand();};
	game::self ().state (38.0f, G->ad_drole_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:105
void ad_drole_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB10);
	// void() ad_drole_standB10 =[ $standB10, ad_drole_standB11 ] {ad_ai_stand();};
	game::self ().state (39.0f, G->ad_drole_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:106
void ad_drole_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB11);
	// void() ad_drole_standB11 =[ $standB11, ad_drole_standB12 ] {ad_ai_stand();};
	game::self ().state (40.0f, G->ad_drole_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:107
void ad_drole_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB12);
	// void() ad_drole_standB12 =[ $standB12, ad_drole_standB13 ] {ad_ai_stand();};
	game::self ().state (41.0f, G->ad_drole_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:108
void ad_drole_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB13);
	// void() ad_drole_standB13 =[ $standB13, ad_drole_standB14 ] {ad_ai_stand();};
	game::self ().state (42.0f, G->ad_drole_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:109
void ad_drole_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB14);
	// void() ad_drole_standB14 =[ $standB14, ad_drole_standB15 ] {ad_ai_stand();};
	game::self ().state (43.0f, G->ad_drole_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:110
void ad_drole_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB15);
	// void() ad_drole_standB15 =[ $standB15, ad_drole_standB16 ] {ad_ai_stand();};
	game::self ().state (44.0f, G->ad_drole_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:111
void ad_drole_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB16);
	// void() ad_drole_standB16 =[ $standB16, ad_drole_standB17 ] {ad_ai_stand();};
	game::self ().state (45.0f, G->ad_drole_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:112
void ad_drole_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB17);
	// void() ad_drole_standB17 =[ $standB17, ad_drole_standB18 ] {ad_ai_stand();};
	game::self ().state (46.0f, G->ad_drole_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:113
void ad_drole_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB18);
	// void() ad_drole_standB18 =[ $standB18, ad_drole_standB19 ] {ad_ai_stand();};
	game::self ().state (47.0f, G->ad_drole_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:114
void ad_drole_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB19);
	// void() ad_drole_standB19 =[ $standB19, ad_drole_standB20 ] {ad_ai_stand();};
	game::self ().state (48.0f, G->ad_drole_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:115
void ad_drole_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB20);
	// void() ad_drole_standB20 =[ $standB20, ad_drole_standB21 ] {ad_ai_stand();};
	game::self ().state (49.0f, G->ad_drole_standB21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:116
void ad_drole_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB21);
	// void() ad_drole_standB21 =[ $standB21, ad_drole_standB22 ] {ad_ai_stand();};
	game::self ().state (50.0f, G->ad_drole_standB22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:117
void ad_drole_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB22);
	// void() ad_drole_standB22 =[ $standB22, ad_drole_standB23 ] {ad_ai_stand();};
	game::self ().state (51.0f, G->ad_drole_standB23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:118
void ad_drole_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB23);
	// void() ad_drole_standB23 =[ $standB23, ad_drole_standB24 ] {ad_ai_stand();};
	game::self ().state (52.0f, G->ad_drole_standB24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:119
void ad_drole_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB24);
	// void() ad_drole_standB24 =[ $standB24, ad_drole_standB25 ] {ad_ai_stand();};
	game::self ().state (53.0f, G->ad_drole_standB25);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:120
void ad_drole_standB25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB25);
	// void() ad_drole_standB25 =[ $standB25, ad_drole_standB26 ] {ad_ai_stand();};
	game::self ().state (54.0f, G->ad_drole_standB26);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:121
void ad_drole_standB26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB26);
	// void() ad_drole_standB26 =[ $standB26, ad_drole_standB27 ] {ad_ai_stand();};
	game::self ().state (55.0f, G->ad_drole_standB27);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:122
void ad_drole_standB27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB27);
	// void() ad_drole_standB27 =[ $standB27, ad_drole_standB28 ] {ad_ai_stand();};
	game::self ().state (56.0f, G->ad_drole_standB28);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:123
void ad_drole_standB28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB28);
	// void() ad_drole_standB28 =[ $standB28, ad_drole_standB29 ] {ad_ai_stand();};
	game::self ().state (57.0f, G->ad_drole_standB29);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:124
void ad_drole_standB29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB29);
	// void() ad_drole_standB29 =[ $standB29, ad_drole_standB30 ] {ad_ai_stand();};
	game::self ().state (58.0f, G->ad_drole_standB30);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:125
void ad_drole_standB30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB30);
	// void() ad_drole_standB30 =[ $standB30, ad_drole_standB31 ] {ad_ai_stand();};
	game::self ().state (59.0f, G->ad_drole_standB31);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:126
void ad_drole_standB31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB31);
	// void() ad_drole_standB31 =[ $standB31, ad_drole_standB32 ] {ad_ai_stand();};
	game::self ().state (60.0f, G->ad_drole_standB32);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:127
void ad_drole_standB32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB32);
	// void() ad_drole_standB32 =[ $standB32, ad_drole_standB33 ] {ad_ai_stand();};
	game::self ().state (61.0f, G->ad_drole_standB33);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:128
void ad_drole_standB33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB33);
	// void() ad_drole_standB33 =[ $standB33, ad_drole_standB34 ] {ad_ai_stand();};
	game::self ().state (62.0f, G->ad_drole_standB34);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:129
void ad_drole_standB34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB34);
	// void() ad_drole_standB34 =[ $standB34, ad_drole_standB35 ] {ad_ai_stand();};
	game::self ().state (63.0f, G->ad_drole_standB35);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:130
void ad_drole_standB35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB35);
	// void() ad_drole_standB35 =[ $standB35, ad_drole_standB36 ] {ad_ai_stand();};
	game::self ().state (64.0f, G->ad_drole_standB36);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:131
void ad_drole_standB36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB36);
	// void() ad_drole_standB36 =[ $standB36, ad_drole_standB37 ] {ad_ai_stand();};
	game::self ().state (65.0f, G->ad_drole_standB37);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:132
void ad_drole_standB37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB37);
	// void() ad_drole_standB37 =[ $standB37, ad_drole_standB38 ] {ad_ai_stand();};
	game::self ().state (66.0f, G->ad_drole_standB38);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:133
void ad_drole_standB38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB38);
	// void() ad_drole_standB38 =[ $standB38, ad_drole_standB39 ] {ad_ai_stand();};
	game::self ().state (67.0f, G->ad_drole_standB39);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:134
void ad_drole_standB39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB39);
	// void() ad_drole_standB39 =[ $standB39, ad_drole_standB40 ] {ad_ai_stand();};
	game::self ().state (68.0f, G->ad_drole_standB40);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:135
void ad_drole_standB40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standB40);
	// void() ad_drole_standB40 =[ $standB40, ad_drole_standC1 ] {ad_ai_stand();};
	game::self ().state (69.0f, G->ad_drole_standC1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:138
void ad_drole_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC1);
	// void() ad_drole_standC1 =[ $standC1, ad_drole_standC2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (70.0f, G->ad_drole_standC2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:139
void ad_drole_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC2);
	// void() ad_drole_standC2 =[ $standC2, ad_drole_standC3 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_drole_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:140
void ad_drole_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC3);
	// void() ad_drole_standC3 =[ $standC3, ad_drole_standC4 ] {ad_ai_stand();};
	game::self ().state (72.0f, G->ad_drole_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:141
void ad_drole_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC4);
	// void() ad_drole_standC4 =[ $standC4, ad_drole_standC5 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_drole_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:142
void ad_drole_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC5);
	// void() ad_drole_standC5 =[ $standC5, ad_drole_standC6 ] {ad_ai_stand();};
	game::self ().state (74.0f, G->ad_drole_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:143
void ad_drole_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC6);
	// void() ad_drole_standC6 =[ $standC6, ad_drole_standC7 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_drole_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:144
void ad_drole_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC7);
	// void() ad_drole_standC7 =[ $standC7, ad_drole_standC8 ] {ad_ai_stand();};
	game::self ().state (76.0f, G->ad_drole_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:145
void ad_drole_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC8);
	// void() ad_drole_standC8 =[ $standC8, ad_drole_standC9 ] {ad_ai_stand();};
	game::self ().state (77.0f, G->ad_drole_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:146
void ad_drole_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC9);
	// void() ad_drole_standC9 =[ $standC9, ad_drole_standC10 ] {ad_ai_stand();};
	game::self ().state (78.0f, G->ad_drole_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:147
void ad_drole_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC10);
	// void() ad_drole_standC10 =[ $standC10, ad_drole_standC11 ] {ad_ai_stand();};
	game::self ().state (79.0f, G->ad_drole_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:148
void ad_drole_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC11);
	// void() ad_drole_standC11 =[ $standC11, ad_drole_standC12 ] {ad_ai_stand();};
	game::self ().state (80.0f, G->ad_drole_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:149
void ad_drole_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC12);
	// void() ad_drole_standC12 =[ $standC12, ad_drole_standC13 ] {ad_ai_stand();};
	game::self ().state (81.0f, G->ad_drole_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:150
void ad_drole_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC13);
	// void() ad_drole_standC13 =[ $standC13, ad_drole_standC14 ] {ad_ai_stand();};
	game::self ().state (82.0f, G->ad_drole_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:151
void ad_drole_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC14);
	// void() ad_drole_standC14 =[ $standC14, ad_drole_standC15 ] {ad_ai_stand();};
	game::self ().state (83.0f, G->ad_drole_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:152
void ad_drole_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC15);
	// void() ad_drole_standC15 =[ $standC15, ad_drole_standC16 ] {ad_ai_stand();};
	game::self ().state (84.0f, G->ad_drole_standC16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:153
void ad_drole_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC16);
	// void() ad_drole_standC16 =[ $standC16, ad_drole_standC17 ] {ad_ai_stand();};
	game::self ().state (85.0f, G->ad_drole_standC17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:154
void ad_drole_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC17);
	// void() ad_drole_standC17 =[ $standC17, ad_drole_standC18 ] {ad_ai_stand();};
	game::self ().state (86.0f, G->ad_drole_standC18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:155
void ad_drole_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC18);
	// void() ad_drole_standC18 =[ $standC18, ad_drole_standC19 ] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_drole_standC19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:156
void ad_drole_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC19);
	// void() ad_drole_standC19 =[ $standC19, ad_drole_standC20 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_drole_standC20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:157
void ad_drole_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC20);
	// void() ad_drole_standC20 =[ $standC20, ad_drole_standC21 ] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_drole_standC21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:158
void ad_drole_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC21);
	// void() ad_drole_standC21 =[ $standC21, ad_drole_standC22 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_drole_standC22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:159
void ad_drole_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC22);
	// void() ad_drole_standC22 =[ $standC22, ad_drole_standC23 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_drole_standC23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:160
void ad_drole_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC23);
	// void() ad_drole_standC23 =[ $standC23, ad_drole_standC24 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_drole_standC24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:161
void ad_drole_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC24);
	// void() ad_drole_standC24 =[ $standC24, ad_drole_standC25 ] {ad_ai_stand();};
	game::self ().state (93.0f, G->ad_drole_standC25);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:162
void ad_drole_standC25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC25);
	// void() ad_drole_standC25 =[ $standC25, ad_drole_standC26 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_drole_standC26);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:163
void ad_drole_standC26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC26);
	// void() ad_drole_standC26 =[ $standC26, ad_drole_standC27 ] {ad_ai_stand();};
	game::self ().state (95.0f, G->ad_drole_standC27);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:164
void ad_drole_standC27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC27);
	// void() ad_drole_standC27 =[ $standC27, ad_drole_standC28 ] {ad_ai_stand();};
	game::self ().state (96.0f, G->ad_drole_standC28);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:165
void ad_drole_standC28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC28);
	// void() ad_drole_standC28 =[ $standC28, ad_drole_standC29 ] {ad_ai_stand();};
	game::self ().state (97.0f, G->ad_drole_standC29);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:166
void ad_drole_standC29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC29);
	// void() ad_drole_standC29 =[ $standC29, ad_drole_standC30 ] {ad_ai_stand();};
	game::self ().state (98.0f, G->ad_drole_standC30);
	qc::ad_ai_stand ();
}

// ad/ad_mon_drole.qc:167
void ad_drole_standC30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_standC30);
	// void() ad_drole_standC30 =[ $standC30, ad_drole_standC1 ] {
	game::self ().state (99.0f, G->ad_drole_standC1);
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lefty, F (OFS_RETURN));
		// if (self.lefty < 0.3) self.think = ad_drole_standA1;
		if (E (G->self)->lefty < 0.300000012f)
		{
			game::self ().set (&qfields::think, G->ad_drole_standA1);
			// else if (self.lefty < 0.6) self.think = ad_drole_standB1;
		}
		else if (E (G->self)->lefty < 0.600000024f)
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
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_drole.qc:180
void ad_drole_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk1);
	// void() ad_drole_walk1 =[ $walk1, ad_drole_walk2 ] {ad_monster_footstep(ad_FALSE);
	game::self ().state (109.0f, G->ad_drole_walk2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// ad_monster_idle_sound(); ad_ai_walk(10);};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (10.0f);
}

// ad/ad_mon_drole.qc:182
void ad_drole_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk2);
	// void() ad_drole_walk2 =[ $walk2, ad_drole_walk3 ] {ad_ai_walk(9);};
	game::self ().state (110.0f, G->ad_drole_walk3);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_drole.qc:183
void ad_drole_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk3);
	// void() ad_drole_walk3 =[ $walk3, ad_drole_walk4 ] {ad_ai_walk(9);};
	game::self ().state (111.0f, G->ad_drole_walk4);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_drole.qc:184
void ad_drole_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk4);
	// void() ad_drole_walk4 =[ $walk4, ad_drole_walk5 ] {ad_ai_walk(5);};
	game::self ().state (112.0f, G->ad_drole_walk5);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_drole.qc:185
void ad_drole_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk5);
	// void() ad_drole_walk5 =[ $walk5, ad_drole_walk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(6);};
	game::self ().state (113.0f, G->ad_drole_walk6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_drole.qc:186
void ad_drole_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk6);
	// void() ad_drole_walk6 =[ $walk6, ad_drole_walk7 ] {ad_ai_walk(12);};
	game::self ().state (114.0f, G->ad_drole_walk7);
	qc::ad_ai_walk (12.0f);
}

// ad/ad_mon_drole.qc:187
void ad_drole_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk7);
	// void() ad_drole_walk7 =[ $walk7, ad_drole_walk8 ] {ad_ai_walk(8);};
	game::self ().state (115.0f, G->ad_drole_walk8);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_drole.qc:188
void ad_drole_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_walk8);
	// void() ad_drole_walk8 =[ $walk8, ad_drole_walk1 ] {ad_ai_walk(3);};
	game::self ().state (116.0f, G->ad_drole_walk1);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_drole.qc:198
void ad_drole_rage1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage1);
	// void() ad_drole_rage1 = [ $run1, ad_drole_rage2 ] {ad_monster_idle_sound();ad_ai_run(27);};
	game::self ().state (123.0f, G->ad_drole_rage2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (27.0f);
}

// ad/ad_mon_drole.qc:199
void ad_drole_rage2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage2);
	// void() ad_drole_rage2 = [ $run2, ad_drole_rage3 ] {ad_ai_run(26);};
	game::self ().state (124.0f, G->ad_drole_rage3);
	qc::ad_ai_run (26.0f);
}

// ad/ad_mon_drole.qc:200
void ad_drole_rage3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage3);
	// void() ad_drole_rage3 = [ $run3, ad_drole_rage4 ] {ad_ai_run(30);};
	game::self ().state (125.0f, G->ad_drole_rage4);
	qc::ad_ai_run (30.0f);
}

// ad/ad_mon_drole.qc:201
void ad_drole_rage4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage4);
	// void() ad_drole_rage4 = [ $run4, ad_drole_rage5 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(28);};
	game::self ().state (126.0f, G->ad_drole_rage5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (28.0f);
}

// ad/ad_mon_drole.qc:202
void ad_drole_rage5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage5);
	// void() ad_drole_rage5 = [ $run5, ad_drole_rage6 ] {ad_ai_run(27);};
	game::self ().state (127.0f, G->ad_drole_rage6);
	qc::ad_ai_run (27.0f);
}

// ad/ad_mon_drole.qc:203
void ad_drole_rage6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage6);
	// void() ad_drole_rage6 = [ $run6, ad_drole_rage7 ] {ad_ai_run(26);};
	game::self ().state (128.0f, G->ad_drole_rage7);
	qc::ad_ai_run (26.0f);
}

// ad/ad_mon_drole.qc:204
void ad_drole_rage7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage7);
	// void() ad_drole_rage7 = [ $run7, ad_drole_rage8 ] {ad_ai_run(30);};
	game::self ().state (129.0f, G->ad_drole_rage8);
	qc::ad_ai_run (30.0f);
}

// ad/ad_mon_drole.qc:205
void ad_drole_rage8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rage8);
	// void() ad_drole_rage8 = [ $run8, ad_drole_run ] {ad_monster_footstep(ad_FALSE); ad_ai_run(28);};
	game::self ().state (130.0f, G->ad_drole_run);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (28.0f);
}

// ad/ad_mon_drole.qc:208
void ad_drole_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run1);
	// void() ad_drole_run1 = [ $walk1, ad_drole_run2 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(15);};
	game::self ().state (109.0f, G->ad_drole_run2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_drole.qc:209
void ad_drole_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run2);
	// void() ad_drole_run2 = [ $walk2, ad_drole_run3 ] {ad_monster_idle_sound();ad_ai_run(14);};
	game::self ().state (110.0f, G->ad_drole_run3);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_drole.qc:210
void ad_drole_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run3);
	// void() ad_drole_run3 = [ $walk3, ad_drole_run4 ] {ad_ai_run(14);};
	game::self ().state (111.0f, G->ad_drole_run4);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_drole.qc:211
void ad_drole_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run4);
	// void() ad_drole_run4 = [ $walk4, ad_drole_run5 ] {ad_ai_run(10);};
	game::self ().state (112.0f, G->ad_drole_run5);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_drole.qc:212
void ad_drole_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run5);
	// void() ad_drole_run5 = [ $walk5, ad_drole_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(11);};
	game::self ().state (113.0f, G->ad_drole_run6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (11.0f);
}

// ad/ad_mon_drole.qc:213
void ad_drole_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run6);
	// void() ad_drole_run6 = [ $walk6, ad_drole_run7 ] {ad_ai_run(17);};
	game::self ().state (114.0f, G->ad_drole_run7);
	qc::ad_ai_run (17.0f);
}

// ad/ad_mon_drole.qc:214
void ad_drole_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run7);
	// void() ad_drole_run7 = [ $walk7, ad_drole_run8 ] {ad_ai_run(13);};
	game::self ().state (115.0f, G->ad_drole_run8);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_drole.qc:215
void ad_drole_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run8);
	// void() ad_drole_run8 = [ $walk8, ad_drole_run ] {ad_ai_run(8);};
	game::self ().state (116.0f, G->ad_drole_run);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_drole.qc:219
void ad_drole_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run);
	// if (self.ad_attack_rage) ad_drole_rage1();
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		qc::ad_drole_rage1 ();
		// };
		return;
	}
	// else ad_drole_run1();
	qc::ad_drole_run1 ();
	// };
}

// ad/ad_mon_drole.qc:228
void ad_drole_claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_claw);
	float ad_ldmg;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin (game::self ());
	qc::ad_ai_face (game::self ());
	qc::VR_MeleeArc_TurnEnd (game::self ());
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable (50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDROLE1,ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE) // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), G->VR_GREN_BOUNCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (!qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	// || !self.enemy.takedamage) {
	if (!t0)
	{
		t1 = QI (!E (E (G->self)->enemy)->takedamage);
	}
	if (QF (t0) || QF (t1))
	{
		// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "drole/strike1.wav", 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->TRUE_, qstr::drole_strike1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "drole/strike2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::drole_strike2_wav, 1.0f, G->TRUE_);
		// ad_ldmg = 12 + 6*random();
	}
	t0 = QI (6.0f * qbi::random ());
	ad_ldmg = 12.0f + QF (t0);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// };
}

// ad/ad_mon_drole.qc:256
void ad_drole_charge (Ent self, float ad_ragespd)
{
	const FnFrame frame (fnum::ad_drole_charge);
	// if (self.ad_attack_rage) ad_ai_charge(ad_ragespd);
	if (self->ad_attack_rage != 0.0f)
	{
		qc::ad_ai_charge (self, ad_ragespd);
		// }
		return;
	}
	// else ad_ai_charge(rint(ad_ragespd*0.7));
	qc::ad_ai_charge (self, qbi::rint (ad_ragespd * 0.699999988f));
	// }
}

// ad/ad_mon_drole.qc:264
void ad_drole_clawR1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR1);
	// void() ad_drole_clawR1 = [ $clawR1, ad_drole_clawR2 ] {ad_drole_charge(27);};
	self.state (137.0f, G->ad_drole_clawR2);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:265
void ad_drole_clawR2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR2);
	// void() ad_drole_clawR2 = [ $clawR2, ad_drole_clawR3 ] {ad_drole_charge(26);
	self.state (138.0f, G->ad_drole_clawR3);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:267
void ad_drole_clawR3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR3);
	// void() ad_drole_clawR3 = [ $clawR3, ad_drole_clawR4 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (139.0f, G->ad_drole_clawR4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:268
void ad_drole_clawR4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR4);
	// void() ad_drole_clawR4 = [ $clawR4, ad_drole_clawR5 ] {ad_drole_charge(28);};
	self.state (140.0f, G->ad_drole_clawR5);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:269
void ad_drole_clawR5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR5);
	// void() ad_drole_clawR5 = [ $clawR5, ad_drole_clawR6 ] {ad_drole_charge(27);
	game::self ().state (141.0f, G->ad_drole_clawR6);
	qc::ad_drole_charge (game::self (), 27.0f);
	// ad_drole_claw(-250);};
	qc::ad_drole_claw (-250.0f);
}

// ad/ad_mon_drole.qc:271
void ad_drole_clawR6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR6);
	// void() ad_drole_clawR6 = [ $clawR6, ad_drole_clawR7 ] {ad_drole_charge(26);};
	self.state (142.0f, G->ad_drole_clawR7);
	qc::ad_drole_charge (self, 26.0f);
}

// ad/ad_mon_drole.qc:272
void ad_drole_clawR7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR7);
	// void() ad_drole_clawR7 = [ $clawR7, ad_drole_clawR8 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (143.0f, G->ad_drole_clawR8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:273
void ad_drole_clawR8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR8);
	// void() ad_drole_clawR8 = [ $clawR8, ad_drole_clawR9 ] {ad_drole_charge(28);};
	self.state (144.0f, G->ad_drole_clawR9);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:274
void ad_drole_clawR9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR9);
	// void() ad_drole_clawR9 = [ $clawR9, ad_drole_clawR10 ] {ad_drole_charge(27);};
	self.state (145.0f, G->ad_drole_clawR10);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:275
void ad_drole_clawR10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR10);
	// void() ad_drole_clawR10 = [ $clawR10, ad_drole_clawR11 ] {ad_drole_charge(26);};
	self.state (146.0f, G->ad_drole_clawR11);
	qc::ad_drole_charge (self, 26.0f);
}

// ad/ad_mon_drole.qc:276
void ad_drole_clawR11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR11);
	// void() ad_drole_clawR11 = [ $clawR11, ad_drole_clawR12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	game::self ().state (147.0f, G->ad_drole_clawR12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_drole_charge (game::self (), 30.0f);
	// ad_drole_claw(-250);};
	qc::ad_drole_claw (-250.0f);
}

// ad/ad_mon_drole.qc:278
void ad_drole_clawR12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR12);
	// void() ad_drole_clawR12 = [ $clawR12, ad_drole_clawR13 ] {ad_drole_charge(28);};
	self.state (148.0f, G->ad_drole_clawR13);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:279
void ad_drole_clawR13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR13);
	// void() ad_drole_clawR13 = [ $clawR13, ad_drole_clawR14 ] {ad_drole_charge(27);};
	self.state (149.0f, G->ad_drole_clawR14);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:280
void ad_drole_clawR14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR14);
	// void() ad_drole_clawR14 = [ $clawR14, ad_drole_clawR15 ] {ad_drole_charge(26);
	self.state (150.0f, G->ad_drole_clawR15);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:282
void ad_drole_clawR15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR15);
	// void() ad_drole_clawR15 = [ $clawR15, ad_drole_clawR16 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (151.0f, G->ad_drole_clawR16);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:283
void ad_drole_clawR16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawR16);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	bool t0;
	// void() ad_drole_clawR16 = [ $clawR16, ad_drole_run ] {ad_drole_charge(28);
	game::self ().state (152.0f, G->ad_drole_run);
	qc::ad_drole_charge (self, 28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random () < 0.5f && qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawL1();
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if ((t0 && QF (t1)) && qc::ad_visible (self, self->enemy))
	{
		qc::ad_drole_clawL1 (self);
	}
	// };
}

// ad/ad_mon_drole.qc:289
void ad_drole_clawL1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL1);
	// void() ad_drole_clawL1 = [ $clawL1, ad_drole_clawL2 ] {ad_drole_charge(27);};
	self.state (153.0f, G->ad_drole_clawL2);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:290
void ad_drole_clawL2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL2);
	// void() ad_drole_clawL2 = [ $clawL2, ad_drole_clawL3 ] {ad_drole_charge(26);
	self.state (154.0f, G->ad_drole_clawL3);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:292
void ad_drole_clawL3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL3);
	// void() ad_drole_clawL3 = [ $clawL3, ad_drole_clawL4 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (155.0f, G->ad_drole_clawL4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:293
void ad_drole_clawL4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL4);
	// void() ad_drole_clawL4 = [ $clawL4, ad_drole_clawL5 ] {ad_drole_charge(28);};
	self.state (156.0f, G->ad_drole_clawL5);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:294
void ad_drole_clawL5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL5);
	// void() ad_drole_clawL5 = [ $clawL5, ad_drole_clawL6 ] {ad_drole_charge(27);
	game::self ().state (157.0f, G->ad_drole_clawL6);
	qc::ad_drole_charge (game::self (), 27.0f);
	// ad_drole_claw(250);};
	qc::ad_drole_claw (250.0f);
}

// ad/ad_mon_drole.qc:296
void ad_drole_clawL6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL6);
	// void() ad_drole_clawL6 = [ $clawL6, ad_drole_clawL7 ] {ad_drole_charge(26);};
	self.state (158.0f, G->ad_drole_clawL7);
	qc::ad_drole_charge (self, 26.0f);
}

// ad/ad_mon_drole.qc:297
void ad_drole_clawL7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL7);
	// void() ad_drole_clawL7 = [ $clawL7, ad_drole_clawL8 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (159.0f, G->ad_drole_clawL8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:298
void ad_drole_clawL8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL8);
	// void() ad_drole_clawL8 = [ $clawL8, ad_drole_clawL9 ] {ad_drole_charge(28);};
	self.state (160.0f, G->ad_drole_clawL9);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:299
void ad_drole_clawL9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL9);
	// void() ad_drole_clawL9 = [ $clawL9, ad_drole_clawL10 ] {ad_drole_charge(27);};
	self.state (161.0f, G->ad_drole_clawL10);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:300
void ad_drole_clawL10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL10);
	// void() ad_drole_clawL10 = [ $clawL10, ad_drole_clawL11 ] {ad_drole_charge(26);};
	self.state (162.0f, G->ad_drole_clawL11);
	qc::ad_drole_charge (self, 26.0f);
}

// ad/ad_mon_drole.qc:301
void ad_drole_clawL11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL11);
	// void() ad_drole_clawL11 = [ $clawL11, ad_drole_clawL12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	game::self ().state (163.0f, G->ad_drole_clawL12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_drole_charge (game::self (), 30.0f);
	// ad_drole_claw(250);};
	qc::ad_drole_claw (250.0f);
}

// ad/ad_mon_drole.qc:303
void ad_drole_clawL12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL12);
	// void() ad_drole_clawL12 = [ $clawL12, ad_drole_clawL13 ] {ad_drole_charge(28);};
	self.state (164.0f, G->ad_drole_clawL13);
	qc::ad_drole_charge (self, 28.0f);
}

// ad/ad_mon_drole.qc:304
void ad_drole_clawL13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL13);
	// void() ad_drole_clawL13 = [ $clawL13, ad_drole_clawL14 ] {ad_drole_charge(27);};
	self.state (165.0f, G->ad_drole_clawL14);
	qc::ad_drole_charge (self, 27.0f);
}

// ad/ad_mon_drole.qc:305
void ad_drole_clawL14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL14);
	// void() ad_drole_clawL14 = [ $clawL14, ad_drole_clawL15 ] {ad_drole_charge(26);
	self.state (166.0f, G->ad_drole_clawL15);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:307
void ad_drole_clawL15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL15);
	// void() ad_drole_clawL15 = [ $clawL15, ad_drole_clawL16 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);};
	self.state (167.0f, G->ad_drole_clawL16);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_drole_charge (self, 30.0f);
}

// ad/ad_mon_drole.qc:308
void ad_drole_clawL16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_clawL16);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	bool t0;
	// void() ad_drole_clawL16 = [ $clawL16, ad_drole_run ] {ad_drole_charge(28);
	game::self ().state (168.0f, G->ad_drole_run);
	qc::ad_drole_charge (self, 28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random () < 0.5f && qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawR1();
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if ((t0 && QF (t1)) && qc::ad_visible (self, self->enemy))
	{
		qc::ad_drole_clawR1 (self);
	}
	// };
}

// ad/ad_mon_drole.qc:315
void ad_drole_melee ()
{
	const FnFrame frame (fnum::ad_drole_melee);
	bool t0;
	// if (random() < 0.5) ad_drole_clawR1();
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		qc::ad_drole_clawR1 (game::self ());
		// };
		return;
	}
	// else ad_drole_clawL1();
	qc::ad_drole_clawL1 (game::self ());
	// };
}

// ad/ad_mon_drole.qc:328
void ad_drole_rocket1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket1);
	// void() ad_drole_rocket1 = [ 1, ad_drole_rocket2 ] {self.nextthink = time + 0.2;};
	self.state (1.0f, G->ad_drole_rocket2);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// ad/ad_mon_drole.qc:329
void ad_drole_rocket2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket2);
	// void() ad_drole_rocket2 = [ 2, ad_drole_rocket3 ] {self.velocity = self.velocity * 1.5;};
	self.state (2.0f, G->ad_drole_rocket3);
	self.set (&qfields::velocity, self->velocity * 1.5f);
}

// ad/ad_mon_drole.qc:330
void ad_drole_rocket3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket3);
	// void() ad_drole_rocket3 = [ 3, ad_drole_rocket4 ] {self.velocity = self.velocity * 1.5;};
	self.state (3.0f, G->ad_drole_rocket4);
	self.set (&qfields::velocity, self->velocity * 1.5f);
}

// ad/ad_mon_drole.qc:331
void ad_drole_rocket4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_rocket4);
	// void() ad_drole_rocket4 = [ 3, ad_SUB_Remove ] {
	self.state (3.0f, G->ad_SUB_Remove);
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
void ad_drole_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_fire);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if (VR_AimCone_Wait(ad_drole_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_drole_fire, G->TRUE_) != 0.0f;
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
	// self.ad_attack_speed = 80;
	self.set (&qfields::ad_attack_speed, 80.0f);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize((self.ad_attack_track + '0 0 -8') - ad_org);
	ad_dir = qbi::normalize ((self->ad_attack_track + glm::vec3 (0.0f, 0.0f, -8.0f)) - ad_org);
	// ad_avel = ad_avel = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	ad_avel = QV (OFS_RETURN);
	ad_avel = QV (OFS_RETURN);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_DROLE, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DROLE, self->ad_attack_speed);
	// };
}

// ad/ad_mon_drole.qc:356
void ad_drole_magic1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic1);
	glm::vec3 v0;
	// void() ad_drole_magic1 = [ $magic1, ad_drole_magic2 ] {
	self.state (100.0f, G->ad_drole_magic2);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound(self, ad_CHAN_WEAPON, "drole/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::drole_fire_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_drole.qc:360
void ad_drole_magic2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic2);
	// void() ad_drole_magic2 = [ $magic2, ad_drole_magic3 ] {ad_ai_trackenemy();};
	self.state (101.0f, G->ad_drole_magic3);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_drole.qc:361
void ad_drole_magic3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic3);
	// void() ad_drole_magic3 = [ $magic3, ad_drole_magic4 ] {ad_ai_trackenemy();};
	self.state (102.0f, G->ad_drole_magic4);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_drole.qc:362
void ad_drole_magic4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic4);
	// void() ad_drole_magic4 = [ $magic4, ad_drole_magic5 ] {ad_ai_trackenemy();ad_drole_fire();};
	self.state (103.0f, G->ad_drole_magic5);
	qc::ad_ai_trackenemy (self);
	qc::ad_drole_fire (self);
}

// ad/ad_mon_drole.qc:363
void ad_drole_magic5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic5);
	// void() ad_drole_magic5 = [ $magic5, ad_drole_magic6 ] {ad_ai_face();};
	self.state (104.0f, G->ad_drole_magic6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_drole.qc:364
void ad_drole_magic6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic6);
	// void() ad_drole_magic6 = [ $magic6, ad_drole_magic7 ] {ad_ai_face();};
	self.state (105.0f, G->ad_drole_magic7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_drole.qc:365
void ad_drole_magic7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic7);
	// void() ad_drole_magic7 = [ $magic7, ad_drole_magic8 ] {ad_ai_face();};
	self.state (106.0f, G->ad_drole_magic8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_drole.qc:366
void ad_drole_magic8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic8);
	// void() ad_drole_magic8 = [ $magic8, ad_drole_magic9 ] {ad_ai_face();};
	self.state (107.0f, G->ad_drole_magic9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_drole.qc:367
void ad_drole_magic9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_magic9);
	// void() ad_drole_magic9 = [ $magic9, ad_drole_run ] {ad_ai_face();};
	self.state (108.0f, G->ad_drole_run);
	qc::ad_ai_face (self);
}

// ad/ad_mon_drole.qc:370
void ad_drole_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain1);
	// void() ad_drole_pain1 = [ $pain1, ad_drole_pain2 ] {ad_ai_back(8);};
	self.state (131.0f, G->ad_drole_pain2);
	qc::ad_ai_back (self, 8.0f);
}

// ad/ad_mon_drole.qc:371
void ad_drole_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain2);
	// void() ad_drole_pain2 = [ $pain2, ad_drole_pain3 ] {ad_ai_back(10);};
	self.state (132.0f, G->ad_drole_pain3);
	qc::ad_ai_back (self, 10.0f);
}

// ad/ad_mon_drole.qc:372
void ad_drole_pain3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain3);
	// void() ad_drole_pain3 = [ $pain3, ad_drole_pain4 ] {ad_ai_back(10);};
	self.state (133.0f, G->ad_drole_pain4);
	qc::ad_ai_back (self, 10.0f);
}

// ad/ad_mon_drole.qc:373
void ad_drole_pain4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain4);
	// void() ad_drole_pain4 = [ $pain4, ad_drole_pain5 ] {ad_ai_back(8);};
	self.state (134.0f, G->ad_drole_pain5);
	qc::ad_ai_back (self, 8.0f);
}

// ad/ad_mon_drole.qc:374
void ad_drole_pain5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain5);
	// void() ad_drole_pain5 = [ $pain5, ad_drole_pain6 ] {ad_ai_back(6);};
	self.state (135.0f, G->ad_drole_pain6);
	qc::ad_ai_back (self, 6.0f);
}

// ad/ad_mon_drole.qc:375
void ad_drole_pain6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain6);
	// void() ad_drole_pain6 = [ $pain6, ad_drole_run ] {ad_ai_back(4);};
	self.state (136.0f, G->ad_drole_run);
	qc::ad_ai_back (self, 4.0f);
}

// ad/ad_mon_drole.qc:379
void ad_drole_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_attack_rage) sound (self, ad_CHAN_VOICE, "drole/enrage.wav", 0.5, ad_ATTN_NORM);
		if (self->ad_attack_rage != 0.0f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::drole_enrage_wav, 0.5f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_drole_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_drole_pain1 (self);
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
			qc::ad_drole_pain1 (self);
		}
		// };
	}
}

// ad/ad_mon_drole.qc:399
void ad_drole_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death1);
	// void() ad_drole_death1 = [ $death1, ad_drole_death2 ] {};
	game::self ().state (169.0f, G->ad_drole_death2);
}

// ad/ad_mon_drole.qc:400
void ad_drole_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death2);
	// void() ad_drole_death2 = [ $death2, ad_drole_death3 ] {ad_monster_check_gib();};
	game::self ().state (170.0f, G->ad_drole_death3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_drole.qc:401
void ad_drole_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death3);
	// void() ad_drole_death3 = [ $death3, ad_drole_death4 ] {ad_monster_check_gib();
	game::self ().state (171.0f, G->ad_drole_death4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_drole.qc:403
void ad_drole_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death4);
	// void() ad_drole_death4 = [ $death4, ad_drole_death5 ] {};
	game::self ().state (172.0f, G->ad_drole_death5);
}

// ad/ad_mon_drole.qc:404
void ad_drole_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death5);
	// void() ad_drole_death5 = [ $death5, ad_drole_death6 ] {};
	game::self ().state (173.0f, G->ad_drole_death6);
}

// ad/ad_mon_drole.qc:405
void ad_drole_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death6);
	// void() ad_drole_death6 = [ $death6, ad_drole_death7 ] {};
	game::self ().state (174.0f, G->ad_drole_death7);
}

// ad/ad_mon_drole.qc:406
void ad_drole_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death7);
	// void() ad_drole_death7 = [ $death7, ad_drole_death8 ] {};
	game::self ().state (175.0f, G->ad_drole_death8);
}

// ad/ad_mon_drole.qc:407
void ad_drole_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death8);
	// void() ad_drole_death8 = [ $death8, ad_drole_death9 ] {};
	game::self ().state (176.0f, G->ad_drole_death9);
}

// ad/ad_mon_drole.qc:408
void ad_drole_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death9);
	// void() ad_drole_death9 = [ $death9, ad_drole_death10 ] {};
	game::self ().state (177.0f, G->ad_drole_death10);
}

// ad/ad_mon_drole.qc:409
void ad_drole_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death10);
	// void() ad_drole_death10 = [ $death10, ad_drole_death11 ] {};
	game::self ().state (178.0f, G->ad_drole_death11);
}

// ad/ad_mon_drole.qc:410
void ad_drole_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death11);
	// void() ad_drole_death11 = [ $death11, ad_drole_death12 ] {};
	game::self ().state (179.0f, G->ad_drole_death12);
}

// ad/ad_mon_drole.qc:411
void ad_drole_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death12);
	// void() ad_drole_death12 = [ $death12, ad_drole_death13 ] {};
	game::self ().state (180.0f, G->ad_drole_death13);
}

// ad/ad_mon_drole.qc:412
void ad_drole_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death13);
	// void() ad_drole_death13 = [ $death13, ad_drole_death14 ] {};
	game::self ().state (181.0f, G->ad_drole_death14);
}

// ad/ad_mon_drole.qc:413
void ad_drole_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death14);
	// void() ad_drole_death14 = [ $death14, ad_drole_death15 ] {};
	game::self ().state (182.0f, G->ad_drole_death15);
}

// ad/ad_mon_drole.qc:414
void ad_drole_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death15);
	// void() ad_drole_death15 = [ $death15, ad_drole_death16 ] {};
	game::self ().state (183.0f, G->ad_drole_death16);
}

// ad/ad_mon_drole.qc:415
void ad_drole_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death16);
	// void() ad_drole_death16 = [ $death16, ad_drole_death17 ] {};
	game::self ().state (184.0f, G->ad_drole_death17);
}

// ad/ad_mon_drole.qc:416
void ad_drole_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death17);
	// void() ad_drole_death17 = [ $death17, ad_drole_death18 ] {};
	game::self ().state (185.0f, G->ad_drole_death18);
}

// ad/ad_mon_drole.qc:417
void ad_drole_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death18);
	// void() ad_drole_death18 = [ $death18, ad_drole_death19 ] {};
	game::self ().state (186.0f, G->ad_drole_death19);
}

// ad/ad_mon_drole.qc:418
void ad_drole_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death19);
	// void() ad_drole_death19 = [ $death19, ad_drole_death20 ] {};
	game::self ().state (187.0f, G->ad_drole_death20);
}

// ad/ad_mon_drole.qc:419
void ad_drole_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death20);
	// void() ad_drole_death20 = [ $death20, ad_drole_death21 ] {};
	game::self ().state (188.0f, G->ad_drole_death21);
}

// ad/ad_mon_drole.qc:420
void ad_drole_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death21);
	// void() ad_drole_death21 = [ $death21, ad_drole_death22 ] {};
	game::self ().state (189.0f, G->ad_drole_death22);
}

// ad/ad_mon_drole.qc:421
void ad_drole_death22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death22);
	// void() ad_drole_death22 = [ $death22, ad_drole_death23 ] {};
	game::self ().state (190.0f, G->ad_drole_death23);
}

// ad/ad_mon_drole.qc:422
void ad_drole_death23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death23);
	// void() ad_drole_death23 = [ $death23, ad_drole_death24 ] {};
	game::self ().state (191.0f, G->ad_drole_death24);
}

// ad/ad_mon_drole.qc:423
void ad_drole_death24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death24);
	// void() ad_drole_death24 = [ $death24, ad_drole_death25 ] {};
	game::self ().state (192.0f, G->ad_drole_death25);
}

// ad/ad_mon_drole.qc:424
void ad_drole_death25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death25);
	// void() ad_drole_death25 = [ $death25, ad_drole_death26 ] {ad_monster_death_postcheck();};
	self.state (193.0f, G->ad_drole_death26);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_drole.qc:425
void ad_drole_death26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_death26);
	// void() ad_drole_death26 = [ $death26, ad_drole_death26 ] {ad_monster_deadbody_check();};
	self.state (194.0f, G->ad_drole_death26);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_drole.qc:429
void ad_drole_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "drole/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::drole_death_wav, 1.0f, G->TRUE_);
		// ad_drole_death1 ();
		qc::ad_drole_death1 ();
	}
	// };
}

// ad/ad_mon_drole.qc:444
void ad_monster_drole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_drole);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_drole.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_drole_mdl);
	// self.ad_headmdl = "progs/h_drole.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_drole_mdl);
	// self.ad_gib1mdl = "progs/gib_drolearm1.mdl"; // Top arm (pose 1)
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_drolearm1_mdl);
	// self.ad_gib2mdl = "progs/gib_drolearm2.mdl"; // Top arm (pose 2)
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_drolearm2_mdl);
	// self.ad_gib3mdl = "progs/gib_droleleg1.mdl"; // stretched out leg
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_droleleg1_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (ad_MODEL_PROJ_DROLE);  // growing fireball
	bi::precache_model (Str (G->ad_MODEL_PROJ_DROLE));
	// self.ad_idle_sound = "drole/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::drole_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("drole/enrage.wav"); // sight2.wav
	bi::precache_sound (qstr::drole_enrage_wav);
	// precache_sound ("drole/death.wav");
	bi::precache_sound (qstr::drole_death_wav);
	// self.ad_pain_sound = "drole/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::drole_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("drole/fire.wav");  // Launch rockets
	bi::precache_sound (qstr::drole_fire_wav);
	// precache_sound ("drole/r_explode.wav"); // unique explosion sound
	bi::precache_sound (qstr::drole_r_explode_wav);
	// precache_sound ("drole/strike1.wav"); // melee impacts
	bi::precache_sound (qstr::drole_strike1_wav);
	// precache_sound ("drole/strike2.wav");
	bi::precache_sound (qstr::drole_strike2_wav);
	// precache_sound ("drole/swipe.wav");  // Missed melee
	bi::precache_sound (qstr::drole_swipe_wav);
	// self.ad_sight_sound = "drole/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::drole_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_DROLEGRN); // growing poisonball
		bi::precache_model (Str (G->ad_MODEL_PROJ_DROLEGRN));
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
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 34.0f));
	// self.ad_deathstring = " was decimated by a Drole\n";
	self.set (&qfields::ad_deathstring, qstr::was_decimated_by_a_drole_nl);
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
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_drole_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA1 ();
	QCPP_DONEG ();
}
void ad_drole_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA2 ();
	QCPP_DONEG ();
}
void ad_drole_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA3 ();
	QCPP_DONEG ();
}
void ad_drole_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA4 ();
	QCPP_DONEG ();
}
void ad_drole_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA5 ();
	QCPP_DONEG ();
}
void ad_drole_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA6 ();
	QCPP_DONEG ();
}
void ad_drole_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA7 ();
	QCPP_DONEG ();
}
void ad_drole_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA8 ();
	QCPP_DONEG ();
}
void ad_drole_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA9 ();
	QCPP_DONEG ();
}
void ad_drole_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA10 ();
	QCPP_DONEG ();
}
void ad_drole_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA11 ();
	QCPP_DONEG ();
}
void ad_drole_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA12 ();
	QCPP_DONEG ();
}
void ad_drole_standA13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA13 ();
	QCPP_DONEG ();
}
void ad_drole_standA14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA14 ();
	QCPP_DONEG ();
}
void ad_drole_standA15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA15 ();
	QCPP_DONEG ();
}
void ad_drole_standA16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA16 ();
	QCPP_DONEG ();
}
void ad_drole_standA17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA17 ();
	QCPP_DONEG ();
}
void ad_drole_standA18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA18 ();
	QCPP_DONEG ();
}
void ad_drole_standA19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA19 ();
	QCPP_DONEG ();
}
void ad_drole_standA20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA20 ();
	QCPP_DONEG ();
}
void ad_drole_standA21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA21 ();
	QCPP_DONEG ();
}
void ad_drole_standA22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA22 ();
	QCPP_DONEG ();
}
void ad_drole_standA23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA23 ();
	QCPP_DONEG ();
}
void ad_drole_standA24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA24 ();
	QCPP_DONEG ();
}
void ad_drole_standA25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA25 ();
	QCPP_DONEG ();
}
void ad_drole_standA26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA26 ();
	QCPP_DONEG ();
}
void ad_drole_standA27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA27 ();
	QCPP_DONEG ();
}
void ad_drole_standA28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA28 ();
	QCPP_DONEG ();
}
void ad_drole_standA29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA29 ();
	QCPP_DONEG ();
}
void ad_drole_standA30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standA30 ();
	QCPP_DONEG ();
}
void ad_drole_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB1 ();
	QCPP_DONEG ();
}
void ad_drole_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB2 ();
	QCPP_DONEG ();
}
void ad_drole_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB3 ();
	QCPP_DONEG ();
}
void ad_drole_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB4 ();
	QCPP_DONEG ();
}
void ad_drole_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB5 ();
	QCPP_DONEG ();
}
void ad_drole_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB6 ();
	QCPP_DONEG ();
}
void ad_drole_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB7 ();
	QCPP_DONEG ();
}
void ad_drole_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB8 ();
	QCPP_DONEG ();
}
void ad_drole_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB9 ();
	QCPP_DONEG ();
}
void ad_drole_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB10 ();
	QCPP_DONEG ();
}
void ad_drole_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB11 ();
	QCPP_DONEG ();
}
void ad_drole_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB12 ();
	QCPP_DONEG ();
}
void ad_drole_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB13 ();
	QCPP_DONEG ();
}
void ad_drole_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB14 ();
	QCPP_DONEG ();
}
void ad_drole_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB15 ();
	QCPP_DONEG ();
}
void ad_drole_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB16 ();
	QCPP_DONEG ();
}
void ad_drole_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB17 ();
	QCPP_DONEG ();
}
void ad_drole_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB18 ();
	QCPP_DONEG ();
}
void ad_drole_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB19 ();
	QCPP_DONEG ();
}
void ad_drole_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB20 ();
	QCPP_DONEG ();
}
void ad_drole_standB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB21 ();
	QCPP_DONEG ();
}
void ad_drole_standB22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB22 ();
	QCPP_DONEG ();
}
void ad_drole_standB23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB23 ();
	QCPP_DONEG ();
}
void ad_drole_standB24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB24 ();
	QCPP_DONEG ();
}
void ad_drole_standB25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB25 ();
	QCPP_DONEG ();
}
void ad_drole_standB26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB26 ();
	QCPP_DONEG ();
}
void ad_drole_standB27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB27 ();
	QCPP_DONEG ();
}
void ad_drole_standB28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB28 ();
	QCPP_DONEG ();
}
void ad_drole_standB29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB29 ();
	QCPP_DONEG ();
}
void ad_drole_standB30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB30 ();
	QCPP_DONEG ();
}
void ad_drole_standB31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB31 ();
	QCPP_DONEG ();
}
void ad_drole_standB32 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB32 ();
	QCPP_DONEG ();
}
void ad_drole_standB33 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB33 ();
	QCPP_DONEG ();
}
void ad_drole_standB34 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB34 ();
	QCPP_DONEG ();
}
void ad_drole_standB35 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB35 ();
	QCPP_DONEG ();
}
void ad_drole_standB36 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB36 ();
	QCPP_DONEG ();
}
void ad_drole_standB37 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB37 ();
	QCPP_DONEG ();
}
void ad_drole_standB38 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB38 ();
	QCPP_DONEG ();
}
void ad_drole_standB39 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB39 ();
	QCPP_DONEG ();
}
void ad_drole_standB40 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standB40 ();
	QCPP_DONEG ();
}
void ad_drole_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC1 ();
	QCPP_DONEG ();
}
void ad_drole_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC2 ();
	QCPP_DONEG ();
}
void ad_drole_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC3 ();
	QCPP_DONEG ();
}
void ad_drole_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC4 ();
	QCPP_DONEG ();
}
void ad_drole_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC5 ();
	QCPP_DONEG ();
}
void ad_drole_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC6 ();
	QCPP_DONEG ();
}
void ad_drole_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC7 ();
	QCPP_DONEG ();
}
void ad_drole_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC8 ();
	QCPP_DONEG ();
}
void ad_drole_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC9 ();
	QCPP_DONEG ();
}
void ad_drole_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC10 ();
	QCPP_DONEG ();
}
void ad_drole_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC11 ();
	QCPP_DONEG ();
}
void ad_drole_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC12 ();
	QCPP_DONEG ();
}
void ad_drole_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC13 ();
	QCPP_DONEG ();
}
void ad_drole_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC14 ();
	QCPP_DONEG ();
}
void ad_drole_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC15 ();
	QCPP_DONEG ();
}
void ad_drole_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC16 ();
	QCPP_DONEG ();
}
void ad_drole_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC17 ();
	QCPP_DONEG ();
}
void ad_drole_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC18 ();
	QCPP_DONEG ();
}
void ad_drole_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC19 ();
	QCPP_DONEG ();
}
void ad_drole_standC20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC20 ();
	QCPP_DONEG ();
}
void ad_drole_standC21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC21 ();
	QCPP_DONEG ();
}
void ad_drole_standC22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC22 ();
	QCPP_DONEG ();
}
void ad_drole_standC23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC23 ();
	QCPP_DONEG ();
}
void ad_drole_standC24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC24 ();
	QCPP_DONEG ();
}
void ad_drole_standC25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC25 ();
	QCPP_DONEG ();
}
void ad_drole_standC26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC26 ();
	QCPP_DONEG ();
}
void ad_drole_standC27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC27 ();
	QCPP_DONEG ();
}
void ad_drole_standC28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC28 ();
	QCPP_DONEG ();
}
void ad_drole_standC29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC29 ();
	QCPP_DONEG ();
}
void ad_drole_standC30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_standC30 ();
	QCPP_DONEG ();
}
void ad_drole_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk1 ();
	QCPP_DONEG ();
}
void ad_drole_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk2 ();
	QCPP_DONEG ();
}
void ad_drole_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk3 ();
	QCPP_DONEG ();
}
void ad_drole_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk4 ();
	QCPP_DONEG ();
}
void ad_drole_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk5 ();
	QCPP_DONEG ();
}
void ad_drole_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk6 ();
	QCPP_DONEG ();
}
void ad_drole_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk7 ();
	QCPP_DONEG ();
}
void ad_drole_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_walk8 ();
	QCPP_DONEG ();
}
void ad_drole_rage1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage1 ();
	QCPP_DONEG ();
}
void ad_drole_rage2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage2 ();
	QCPP_DONEG ();
}
void ad_drole_rage3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage3 ();
	QCPP_DONEG ();
}
void ad_drole_rage4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage4 ();
	QCPP_DONEG ();
}
void ad_drole_rage5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage5 ();
	QCPP_DONEG ();
}
void ad_drole_rage6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage6 ();
	QCPP_DONEG ();
}
void ad_drole_rage7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage7 ();
	QCPP_DONEG ();
}
void ad_drole_rage8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rage8 ();
	QCPP_DONEG ();
}
void ad_drole_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run1 ();
	QCPP_DONEG ();
}
void ad_drole_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run2 ();
	QCPP_DONEG ();
}
void ad_drole_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run3 ();
	QCPP_DONEG ();
}
void ad_drole_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run4 ();
	QCPP_DONEG ();
}
void ad_drole_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run5 ();
	QCPP_DONEG ();
}
void ad_drole_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run6 ();
	QCPP_DONEG ();
}
void ad_drole_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run7 ();
	QCPP_DONEG ();
}
void ad_drole_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run8 ();
	QCPP_DONEG ();
}
void ad_drole_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run ();
	QCPP_DONEG ();
}
void ad_drole_claw ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_claw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_drole_charge ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_charge (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_drole_clawR1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR1 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR2 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR3 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR4 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR5 ();
	QCPP_DONEG ();
}
void ad_drole_clawR6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR6 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR7 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR8 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR9 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR10 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR11 ();
	QCPP_DONEG ();
}
void ad_drole_clawR12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR12 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR13 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR14 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR15 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawR16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawR16 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL1 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL2 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL3 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL4 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL5 ();
	QCPP_DONEG ();
}
void ad_drole_clawL6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL6 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL7 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL8 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL9 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL10 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL11 ();
	QCPP_DONEG ();
}
void ad_drole_clawL12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL12 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL13 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL14 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL15 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_clawL16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_clawL16 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_melee ();
	QCPP_DONEG ();
}
void ad_drole_rocket1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rocket1 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_rocket2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rocket2 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_rocket3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rocket3 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_rocket4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_rocket4 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_fire (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic1 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic2 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic3 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic4 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic5 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic6 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic7 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic8 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_magic9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_magic9 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain1 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain2 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain3 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain4 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain5 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain6 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_drole_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death1 ();
	QCPP_DONEG ();
}
void ad_drole_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death2 ();
	QCPP_DONEG ();
}
void ad_drole_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death3 ();
	QCPP_DONEG ();
}
void ad_drole_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death4 ();
	QCPP_DONEG ();
}
void ad_drole_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death5 ();
	QCPP_DONEG ();
}
void ad_drole_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death6 ();
	QCPP_DONEG ();
}
void ad_drole_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death7 ();
	QCPP_DONEG ();
}
void ad_drole_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death8 ();
	QCPP_DONEG ();
}
void ad_drole_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death9 ();
	QCPP_DONEG ();
}
void ad_drole_death10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death10 ();
	QCPP_DONEG ();
}
void ad_drole_death11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death11 ();
	QCPP_DONEG ();
}
void ad_drole_death12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death12 ();
	QCPP_DONEG ();
}
void ad_drole_death13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death13 ();
	QCPP_DONEG ();
}
void ad_drole_death14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death14 ();
	QCPP_DONEG ();
}
void ad_drole_death15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death15 ();
	QCPP_DONEG ();
}
void ad_drole_death16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death16 ();
	QCPP_DONEG ();
}
void ad_drole_death17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death17 ();
	QCPP_DONEG ();
}
void ad_drole_death18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death18 ();
	QCPP_DONEG ();
}
void ad_drole_death19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death19 ();
	QCPP_DONEG ();
}
void ad_drole_death20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death20 ();
	QCPP_DONEG ();
}
void ad_drole_death21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death21 ();
	QCPP_DONEG ();
}
void ad_drole_death22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death22 ();
	QCPP_DONEG ();
}
void ad_drole_death23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death23 ();
	QCPP_DONEG ();
}
void ad_drole_death24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death24 ();
	QCPP_DONEG ();
}
void ad_drole_death25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death25 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_death26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_death26 (game::self ());
	QCPP_DONEG ();
}
void ad_drole_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_die ();
	QCPP_DONEG ();
}
void ad_monster_drole ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_drole ();
	QCPP_DONEG ();
}
} // namespace qct
