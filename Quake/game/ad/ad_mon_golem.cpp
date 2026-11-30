// ad_mon_golem.cpp -- the game code of QuakeC's ad/ad_mon_golem.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_golem.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_golem.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int velocity_z = 18;
constexpr int pos1_y = 531;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int checkclient = 16;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_golem_stand1 = 15789;
constexpr int ad_golem_stand2 = 15790;
constexpr int ad_golem_stand3 = 15791;
constexpr int ad_golem_stand4 = 15792;
constexpr int ad_golem_stand5 = 15793;
constexpr int ad_golem_stand6 = 15794;
constexpr int ad_golem_stand7 = 15795;
constexpr int ad_golem_stand8 = 15796;
constexpr int ad_golem_stand9 = 15797;
constexpr int ad_golem_stand10 = 15798;
constexpr int ad_golem_stand11 = 15799;
constexpr int ad_golem_stand12 = 15800;
constexpr int ad_golem_stand13 = 15801;
constexpr int ad_golem_stand14 = 15802;
constexpr int ad_golem_stand15 = 15803;
constexpr int ad_golem_stand16 = 15804;
constexpr int ad_golem_stand17 = 15805;
constexpr int ad_golem_stand18 = 15806;
constexpr int ad_golem_stand19 = 15807;
constexpr int ad_golem_stand20 = 15808;
constexpr int ad_golem_stand21 = 15809;
constexpr int ad_golem_ai_walk = 15810;
constexpr int ad_golem_walk1 = 15811;
constexpr int ad_golem_walk2 = 15812;
constexpr int ad_golem_walk3 = 15813;
constexpr int ad_golem_walk4 = 15814;
constexpr int ad_golem_walk5 = 15815;
constexpr int ad_golem_walk6 = 15816;
constexpr int ad_golem_walk7 = 15817;
constexpr int ad_golem_walk8 = 15818;
constexpr int ad_golem_walk9 = 15819;
constexpr int ad_golem_walk10 = 15820;
constexpr int ad_golem_walk11 = 15821;
constexpr int ad_golem_walk12 = 15822;
constexpr int ad_golem_walk13 = 15823;
constexpr int ad_golem_walk14 = 15824;
constexpr int ad_golem_walk15 = 15825;
constexpr int ad_golem_walk16 = 15826;
constexpr int ad_golem_walk17 = 15827;
constexpr int ad_golem_walk18 = 15828;
constexpr int ad_golem_walk19 = 15829;
constexpr int ad_golem_walk20 = 15830;
constexpr int ad_golem_walk21 = 15831;
constexpr int ad_golem_walk22 = 15832;
constexpr int ad_golem_walk23 = 15833;
constexpr int ad_golem_walk24 = 15834;
constexpr int ad_golem_walk25 = 15835;
constexpr int ad_golem_walk26 = 15836;
constexpr int ad_golem_walk27 = 15837;
constexpr int ad_golem_walk28 = 15838;
constexpr int ad_golem_walk29 = 15839;
constexpr int ad_golem_walk30 = 15840;
constexpr int ad_golem_walk31 = 15841;
constexpr int ad_golem_walk32 = 15842;
constexpr int ad_golem_walk33 = 15843;
constexpr int ad_golem_walk34 = 15844;
constexpr int ad_golem_ai_run = 15845;
constexpr int ad_golem_run1 = 15846;
constexpr int ad_golem_run2 = 15847;
constexpr int ad_golem_run3 = 15848;
constexpr int ad_golem_run4 = 15849;
constexpr int ad_golem_run5 = 15850;
constexpr int ad_golem_run6 = 15851;
constexpr int ad_golem_run7 = 15852;
constexpr int ad_golem_run8 = 15853;
constexpr int ad_golem_run9 = 15854;
constexpr int ad_golem_run10 = 15855;
constexpr int ad_golem_run11 = 15856;
constexpr int ad_golem_run12 = 15857;
constexpr int ad_golem_run13 = 15858;
constexpr int ad_golem_run14 = 15859;
constexpr int ad_golem_run15 = 15860;
constexpr int ad_golem_run16 = 15861;
constexpr int ad_golem_run17 = 15862;
constexpr int ad_golem_run18 = 15863;
constexpr int ad_golem_run19 = 15864;
constexpr int ad_golem_run20 = 15865;
constexpr int ad_golem_run21 = 15866;
constexpr int ad_golem_run22 = 15867;
constexpr int ad_golem_run23 = 15868;
constexpr int ad_golem_mcharge = 15869;
constexpr int ad_golem_punch1 = 15870;
constexpr int ad_golem_punch2 = 15871;
constexpr int ad_golem_punch3 = 15872;
constexpr int ad_golem_punch4 = 15873;
constexpr int ad_golem_punch5 = 15874;
constexpr int ad_golem_punch6 = 15875;
constexpr int ad_golem_punch7 = 15876;
constexpr int ad_golem_punch8 = 15877;
constexpr int ad_golem_punch9 = 15878;
constexpr int ad_golem_punch10 = 15879;
constexpr int ad_golem_punch11 = 15880;
constexpr int ad_golem_punch12 = 15881;
constexpr int ad_golem_punch13 = 15882;
constexpr int ad_golem_punch14 = 15883;
constexpr int ad_golem_punch15 = 15884;
constexpr int ad_golem_punch16 = 15885;
constexpr int ad_golem_punch17 = 15886;
constexpr int ad_golem_punch18 = 15887;
constexpr int ad_golem_punch19 = 15888;
constexpr int ad_golem_punch20 = 15889;
constexpr int ad_golem_punch21 = 15890;
constexpr int ad_golem_punch22 = 15891;
constexpr int ad_golem_punch23 = 15892;
constexpr int ad_golem_punch24 = 15893;
constexpr int ad_golem_pound1 = 15894;
constexpr int ad_golem_pound2 = 15895;
constexpr int ad_golem_pound3 = 15896;
constexpr int ad_golem_pound4 = 15897;
constexpr int ad_golem_pound5 = 15898;
constexpr int ad_golem_pound6 = 15899;
constexpr int ad_golem_pound7 = 15900;
constexpr int ad_golem_pound8 = 15901;
constexpr int ad_golem_pound9 = 15902;
constexpr int ad_golem_pound10 = 15903;
constexpr int ad_golem_pound11 = 15904;
constexpr int ad_golem_pound12 = 15905;
constexpr int ad_golem_pound13 = 15906;
constexpr int ad_golem_pound14 = 15907;
constexpr int ad_golem_pound15 = 15908;
constexpr int ad_golem_pound16 = 15909;
constexpr int ad_golem_pound17 = 15910;
constexpr int ad_golem_pound18 = 15911;
constexpr int ad_golem_pound19 = 15912;
constexpr int ad_golem_pound20 = 15913;
constexpr int ad_golem_pound21 = 15914;
constexpr int ad_golem_pound22 = 15915;
constexpr int ad_golem_pound23 = 15916;
constexpr int ad_golem_pound24 = 15917;
constexpr int ad_golem_knock1 = 15918;
constexpr int ad_golem_knock2 = 15919;
constexpr int ad_golem_knock3 = 15920;
constexpr int ad_golem_knock4 = 15921;
constexpr int ad_golem_knock5 = 15922;
constexpr int ad_golem_knock6 = 15923;
constexpr int ad_golem_knock7 = 15924;
constexpr int ad_golem_knock8 = 15925;
constexpr int ad_golem_knock9 = 15926;
constexpr int ad_golem_knock10 = 15927;
constexpr int ad_golem_knock11 = 15928;
constexpr int ad_golem_knock12 = 15929;
constexpr int ad_golem_knock13 = 15930;
constexpr int ad_golem_knock14 = 15931;
constexpr int ad_golem_knock15 = 15932;
constexpr int ad_golem_knock16 = 15933;
constexpr int ad_golem_knock17 = 15934;
constexpr int ad_golem_knock18 = 15935;
constexpr int ad_golem_knock19 = 15936;
constexpr int ad_golem_knock20 = 15937;
constexpr int ad_golem_knock21 = 15938;
constexpr int ad_golem_knock22 = 15939;
constexpr int ad_golem_knock23 = 15940;
constexpr int ad_golem_knock24 = 15941;
constexpr int ad_golem_footstomp = 15942;
constexpr int ad_golem_stomp1 = 15943;
constexpr int ad_golem_stomp2 = 15944;
constexpr int ad_golem_stomp3 = 15945;
constexpr int ad_golem_stomp4 = 15946;
constexpr int ad_golem_stomp5 = 15947;
constexpr int ad_golem_stomp6 = 15948;
constexpr int ad_golem_stomp7 = 15949;
constexpr int ad_golem_stomp8 = 15950;
constexpr int ad_golem_stomp9 = 15951;
constexpr int ad_golem_stomp10 = 15952;
constexpr int ad_golem_stomp11 = 15953;
constexpr int ad_golem_stomp12 = 15954;
constexpr int ad_golem_stomp13 = 15955;
constexpr int ad_golem_stomp14 = 15956;
constexpr int ad_golem_stomp15 = 15957;
constexpr int ad_golem_stomp16 = 15958;
constexpr int ad_golem_stomp17 = 15959;
constexpr int ad_golem_stomp18 = 15960;
constexpr int ad_golem_stomp19 = 15961;
constexpr int ad_golem_stomp20 = 15962;
constexpr int ad_golem_stomp21 = 15963;
constexpr int ad_golem_stomp22 = 15964;
constexpr int ad_golem_stomp23 = 15965;
constexpr int ad_golem_stomp24 = 15966;
constexpr int ad_golem_melee = 15967;
constexpr int ad_golem_rockstorm = 15968;
constexpr int ad_golem_magtime = 15969;
constexpr int ad_golem_magic1 = 15970;
constexpr int ad_golem_magic2 = 15971;
constexpr int ad_golem_magic3 = 15972;
constexpr int ad_golem_magic4 = 15973;
constexpr int ad_golem_magic5 = 15974;
constexpr int ad_golem_magic6 = 15975;
constexpr int ad_golem_magic7 = 15976;
constexpr int ad_golem_magic8 = 15977;
constexpr int ad_golem_magic9 = 15978;
constexpr int ad_golem_magic10 = 15979;
constexpr int ad_golem_magic11 = 15980;
constexpr int ad_golem_magic12 = 15981;
constexpr int ad_golem_magic13 = 15982;
constexpr int ad_golem_magic14 = 15983;
constexpr int ad_golem_magic15 = 15984;
constexpr int ad_golem_magic16 = 15985;
constexpr int ad_golem_magic17 = 15986;
constexpr int ad_golem_magic18 = 15987;
constexpr int ad_golem_magic19 = 15988;
constexpr int ad_golem_magic20 = 15989;
constexpr int ad_golem_magic21 = 15990;
constexpr int ad_golem_magic22 = 15991;
constexpr int ad_golem_magic23 = 15992;
constexpr int ad_golem_magic24 = 15993;
constexpr int ad_golem_painA1 = 15994;
constexpr int ad_golem_painA2 = 15995;
constexpr int ad_golem_painA3 = 15996;
constexpr int ad_golem_painA4 = 15997;
constexpr int ad_golem_painA5 = 15998;
constexpr int ad_golem_painB1 = 15999;
constexpr int ad_golem_painB2 = 16000;
constexpr int ad_golem_painB3 = 16001;
constexpr int ad_golem_painB4 = 16002;
constexpr int ad_golem_painB5 = 16003;
constexpr int ad_golem_painB6 = 16004;
constexpr int ad_golem_painB7 = 16005;
constexpr int ad_golem_painB8 = 16006;
constexpr int ad_golem_painB9 = 16007;
constexpr int ad_golem_pain = 16008;
constexpr int ad_golem_death1 = 16009;
constexpr int ad_golem_death2 = 16010;
constexpr int ad_golem_death3 = 16011;
constexpr int ad_golem_death4 = 16012;
constexpr int ad_golem_death5 = 16013;
constexpr int ad_golem_death6 = 16014;
constexpr int ad_golem_death7 = 16015;
constexpr int ad_golem_death8 = 16016;
constexpr int ad_golem_death9 = 16017;
constexpr int ad_golem_death10 = 16018;
constexpr int ad_golem_death11 = 16019;
constexpr int ad_golem_death12 = 16020;
constexpr int ad_golem_death13 = 16021;
constexpr int ad_golem_death14 = 16022;
constexpr int ad_golem_death15 = 16023;
constexpr int ad_golem_death16 = 16024;
constexpr int ad_golem_death17 = 16025;
constexpr int ad_golem_death18 = 16026;
constexpr int ad_golem_death19 = 16027;
constexpr int ad_golem_death20 = 16028;
constexpr int ad_golem_death21 = 16029;
constexpr int ad_golem_death22 = 16030;
constexpr int ad_golem_die = 16031;
constexpr int ad_golem_birth = 16032;
constexpr int ad_golem_wakefinished = 16033;
constexpr int ad_golem_wake1 = 16034;
constexpr int ad_golem_wake2 = 16035;
constexpr int ad_golem_wake3 = 16036;
constexpr int ad_golem_wake4 = 16037;
constexpr int ad_golem_wake5 = 16038;
constexpr int ad_golem_wake6 = 16039;
constexpr int ad_golem_wake7 = 16040;
constexpr int ad_golem_wake8 = 16041;
constexpr int ad_golem_wake9 = 16042;
constexpr int ad_golem_wake10 = 16043;
constexpr int ad_golem_wake11 = 16044;
constexpr int ad_golem_wake12 = 16045;
constexpr int ad_golem_wake13 = 16046;
constexpr int ad_golem_wake14 = 16047;
constexpr int ad_golem_wake15 = 16048;
constexpr int ad_golem_wake16 = 16049;
constexpr int ad_golem_tranB1 = 16050;
constexpr int ad_golem_tranB2 = 16051;
constexpr int ad_golem_tranB3 = 16052;
constexpr int ad_golem_tranB4 = 16053;
constexpr int ad_golem_tranB5 = 16054;
constexpr int ad_golem_tranB6 = 16055;
constexpr int ad_golem_tranB7 = 16056;
constexpr int ad_golem_tranB8 = 16057;
constexpr int ad_golem_tranB9 = 16058;
constexpr int ad_golem_tranB10 = 16059;
constexpr int ad_golem_tranB11 = 16060;
constexpr int ad_golem_tranB12 = 16061;
constexpr int ad_golem_tranB13 = 16062;
constexpr int ad_golem_wakeup = 16063;
constexpr int ad_golem_statue = 16064;
constexpr int ad_monster_golem = 16065;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_golem.qc:65
void ad_golem_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand1, 2);
	// void() ad_golem_stand1 =[ $wait1, ad_golem_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_golem_stand2);
	QCPP_CALL(569217, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(569218, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:66
void ad_golem_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand2, 2);
	// void() ad_golem_stand2 =[ $wait2, ad_golem_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_golem_stand3);
	QCPP_CALL(569221, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:67
void ad_golem_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand3, 2);
	// void() ad_golem_stand3 =[ $wait3, ad_golem_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_golem_stand4);
	QCPP_CALL(569224, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:68
void ad_golem_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand4, 2);
	// void() ad_golem_stand4 =[ $wait4, ad_golem_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_golem_stand5);
	QCPP_CALL(569227, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:69
void ad_golem_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand5, 2);
	// void() ad_golem_stand5 =[ $wait5, ad_golem_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_golem_stand6);
	QCPP_CALL(569230, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:70
void ad_golem_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand6, 2);
	// void() ad_golem_stand6 =[ $wait6, ad_golem_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_golem_stand7);
	QCPP_CALL(569233, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:71
void ad_golem_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand7, 2);
	// void() ad_golem_stand7 =[ $wait7, ad_golem_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_golem_stand8);
	QCPP_CALL(569236, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:72
void ad_golem_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand8, 2);
	// void() ad_golem_stand8 =[ $wait8, ad_golem_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_golem_stand9);
	QCPP_CALL(569239, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:73
void ad_golem_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand9, 2);
	// void() ad_golem_stand9 =[ $wait9, ad_golem_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_golem_stand10);
	QCPP_CALL(569242, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:74
void ad_golem_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand10, 2);
	// void() ad_golem_stand10 =[ $wait10, ad_golem_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_golem_stand11);
	QCPP_CALL(569245, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:75
void ad_golem_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand11, 2);
	// void() ad_golem_stand11 =[ $wait11, ad_golem_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_golem_stand12);
	QCPP_CALL(569248, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:76
void ad_golem_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand12, 2);
	// void() ad_golem_stand12 =[ $wait12, ad_golem_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_golem_stand13);
	QCPP_CALL(569251, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:77
void ad_golem_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand13, 2);
	// void() ad_golem_stand13 =[ $wait13, ad_golem_stand14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_golem_stand14);
	QCPP_CALL(569254, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:78
void ad_golem_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand14, 2);
	// void() ad_golem_stand14 =[ $wait14, ad_golem_stand15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_golem_stand15);
	QCPP_CALL(569257, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:79
void ad_golem_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand15, 2);
	// void() ad_golem_stand15 =[ $wait15, ad_golem_stand16 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_golem_stand16);
	QCPP_CALL(569260, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:80
void ad_golem_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand16, 2);
	// void() ad_golem_stand16 =[ $wait16, ad_golem_stand17 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_golem_stand17);
	QCPP_CALL(569263, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:81
void ad_golem_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand17, 2);
	// void() ad_golem_stand17 =[ $wait17, ad_golem_stand18 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_golem_stand18);
	QCPP_CALL(569266, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:82
void ad_golem_stand18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand18, 2);
	// void() ad_golem_stand18 =[ $wait18, ad_golem_stand19 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_golem_stand19);
	QCPP_CALL(569269, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:83
void ad_golem_stand19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand19, 2);
	// void() ad_golem_stand19 =[ $wait19, ad_golem_stand20 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_golem_stand20);
	QCPP_CALL(569272, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:84
void ad_golem_stand20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand20, 2);
	// void() ad_golem_stand20 =[ $wait20, ad_golem_stand21 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_golem_stand21);
	QCPP_CALL(569275, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:85
void ad_golem_stand21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stand21, 2);
	// void() ad_golem_stand21 =[ $wait21, ad_golem_stand1 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_golem_stand1);
	QCPP_CALL(569278, 0, qct::ad_ai_stand);
}

// ad/ad_mon_golem.qc:88
void ad_golem_ai_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_ai_walk, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	// if (self.frame == $walk1 || self.frame == $walk17)
	if (E(G->self)->frame == 51.0f || E(G->self)->frame == 67.0f)
	{
		// { ad_ai_walk(0); ad_monster_footstep(ad_FALSE); }
		qc::ad_ai_walk(0.0f);
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.frame == $walk2 || self.frame == $walk18) ad_ai_walk(1);
	}
	else
	{
		if (E(G->self)->frame == 52.0f || E(G->self)->frame == 68.0f)
		{
			qc::ad_ai_walk(1.0f);
			// else ad_ai_walk(2);
		}
		else
		{
			qc::ad_ai_walk(2.0f);
			// self.nextthink = time + 0.05;
		}
	}
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 569305));
	QCPP_STOREP(QI(t1), QI(G->time + 0.0500000007f));
	// if (self.frame == $walk8 || self.frame == $walk25) ad_monster_idle_sound();
	if (E(G->self)->frame == 58.0f || E(G->self)->frame == 75.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// };
}

// ad/ad_mon_golem.qc:97
void ad_golem_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk1, 2);
	// void() ad_golem_walk1 =[ $walk1, ad_golem_walk2 ] {ad_golem_ai_walk();};
	QCPP_STATE(51.0f, G->ad_golem_walk2);
	QCPP_CALL(569317, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:98
void ad_golem_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk2, 2);
	// void() ad_golem_walk2 =[ $walk2, ad_golem_walk3 ] {ad_golem_ai_walk();};
	QCPP_STATE(52.0f, G->ad_golem_walk3);
	QCPP_CALL(569320, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:99
void ad_golem_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk3, 2);
	// void() ad_golem_walk3 =[ $walk3, ad_golem_walk4 ] {ad_golem_ai_walk();};
	QCPP_STATE(53.0f, G->ad_golem_walk4);
	QCPP_CALL(569323, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:100
void ad_golem_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk4, 2);
	// void() ad_golem_walk4 =[ $walk4, ad_golem_walk5 ] {ad_golem_ai_walk();};
	QCPP_STATE(54.0f, G->ad_golem_walk5);
	QCPP_CALL(569326, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:101
void ad_golem_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk5, 2);
	// void() ad_golem_walk5 =[ $walk5, ad_golem_walk6 ] {ad_golem_ai_walk();};
	QCPP_STATE(55.0f, G->ad_golem_walk6);
	QCPP_CALL(569329, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:102
void ad_golem_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk6, 2);
	// void() ad_golem_walk6 =[ $walk6, ad_golem_walk7 ] {ad_golem_ai_walk();};
	QCPP_STATE(56.0f, G->ad_golem_walk7);
	QCPP_CALL(569332, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:103
void ad_golem_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk7, 2);
	// void() ad_golem_walk7 =[ $walk7, ad_golem_walk8 ] {ad_golem_ai_walk();};
	QCPP_STATE(57.0f, G->ad_golem_walk8);
	QCPP_CALL(569335, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:104
void ad_golem_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk8, 2);
	// void() ad_golem_walk8 =[ $walk8, ad_golem_walk9 ] {ad_golem_ai_walk();};
	QCPP_STATE(58.0f, G->ad_golem_walk9);
	QCPP_CALL(569338, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:105
void ad_golem_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk9, 2);
	// void() ad_golem_walk9 =[ $walk9, ad_golem_walk10 ] {ad_golem_ai_walk();};
	QCPP_STATE(59.0f, G->ad_golem_walk10);
	QCPP_CALL(569341, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:106
void ad_golem_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk10, 2);
	// void() ad_golem_walk10 =[ $walk10, ad_golem_walk11 ] {ad_golem_ai_walk();};
	QCPP_STATE(60.0f, G->ad_golem_walk11);
	QCPP_CALL(569344, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:107
void ad_golem_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk11, 2);
	// void() ad_golem_walk11 =[ $walk11, ad_golem_walk12 ] {ad_golem_ai_walk();};
	QCPP_STATE(61.0f, G->ad_golem_walk12);
	QCPP_CALL(569347, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:108
void ad_golem_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk12, 2);
	// void() ad_golem_walk12 =[ $walk12, ad_golem_walk13 ] {ad_golem_ai_walk();};
	QCPP_STATE(62.0f, G->ad_golem_walk13);
	QCPP_CALL(569350, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:109
void ad_golem_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk13, 2);
	// void() ad_golem_walk13 =[ $walk13, ad_golem_walk14 ] {ad_golem_ai_walk();};
	QCPP_STATE(63.0f, G->ad_golem_walk14);
	QCPP_CALL(569353, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:110
void ad_golem_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk14, 2);
	// void() ad_golem_walk14 =[ $walk14, ad_golem_walk15 ] {ad_golem_ai_walk();};
	QCPP_STATE(64.0f, G->ad_golem_walk15);
	QCPP_CALL(569356, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:111
void ad_golem_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk15, 2);
	// void() ad_golem_walk15 =[ $walk15, ad_golem_walk16 ] {ad_golem_ai_walk();};
	QCPP_STATE(65.0f, G->ad_golem_walk16);
	QCPP_CALL(569359, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:112
void ad_golem_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk16, 2);
	// void() ad_golem_walk16 =[ $walk16, ad_golem_walk17 ] {ad_golem_ai_walk();};
	QCPP_STATE(66.0f, G->ad_golem_walk17);
	QCPP_CALL(569362, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:113
void ad_golem_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk17, 2);
	// void() ad_golem_walk17 =[ $walk17, ad_golem_walk18 ] {ad_golem_ai_walk();};
	QCPP_STATE(67.0f, G->ad_golem_walk18);
	QCPP_CALL(569365, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:114
void ad_golem_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk18, 2);
	// void() ad_golem_walk18 =[ $walk18, ad_golem_walk19 ] {ad_golem_ai_walk();};
	QCPP_STATE(68.0f, G->ad_golem_walk19);
	QCPP_CALL(569368, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:115
void ad_golem_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk19, 2);
	// void() ad_golem_walk19 =[ $walk19, ad_golem_walk20 ] {ad_golem_ai_walk();};
	QCPP_STATE(69.0f, G->ad_golem_walk20);
	QCPP_CALL(569371, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:116
void ad_golem_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk20, 2);
	// void() ad_golem_walk20 =[ $walk20, ad_golem_walk21 ] {ad_golem_ai_walk();};
	QCPP_STATE(70.0f, G->ad_golem_walk21);
	QCPP_CALL(569374, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:117
void ad_golem_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk21, 2);
	// void() ad_golem_walk21 =[ $walk21, ad_golem_walk22 ] {ad_golem_ai_walk();};
	QCPP_STATE(71.0f, G->ad_golem_walk22);
	QCPP_CALL(569377, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:118
void ad_golem_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk22, 2);
	// void() ad_golem_walk22 =[ $walk22, ad_golem_walk23 ] {ad_golem_ai_walk();};
	QCPP_STATE(72.0f, G->ad_golem_walk23);
	QCPP_CALL(569380, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:119
void ad_golem_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk23, 2);
	// void() ad_golem_walk23 =[ $walk23, ad_golem_walk24 ] {ad_golem_ai_walk();};
	QCPP_STATE(73.0f, G->ad_golem_walk24);
	QCPP_CALL(569383, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:120
void ad_golem_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk24, 2);
	// void() ad_golem_walk24 =[ $walk24, ad_golem_walk25 ] {ad_golem_ai_walk();};
	QCPP_STATE(74.0f, G->ad_golem_walk25);
	QCPP_CALL(569386, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:121
void ad_golem_walk25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk25, 2);
	// void() ad_golem_walk25 =[ $walk25, ad_golem_walk26 ] {ad_golem_ai_walk();};
	QCPP_STATE(75.0f, G->ad_golem_walk26);
	QCPP_CALL(569389, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:122
void ad_golem_walk26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk26, 2);
	// void() ad_golem_walk26 =[ $walk26, ad_golem_walk27 ] {ad_golem_ai_walk();};
	QCPP_STATE(76.0f, G->ad_golem_walk27);
	QCPP_CALL(569392, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:123
void ad_golem_walk27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk27, 2);
	// void() ad_golem_walk27 =[ $walk27, ad_golem_walk28 ] {ad_golem_ai_walk();};
	QCPP_STATE(77.0f, G->ad_golem_walk28);
	QCPP_CALL(569395, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:124
void ad_golem_walk28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk28, 2);
	// void() ad_golem_walk28 =[ $walk28, ad_golem_walk29 ] {ad_golem_ai_walk();};
	QCPP_STATE(78.0f, G->ad_golem_walk29);
	QCPP_CALL(569398, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:125
void ad_golem_walk29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk29, 2);
	// void() ad_golem_walk29 =[ $walk29, ad_golem_walk30 ] {ad_golem_ai_walk();};
	QCPP_STATE(79.0f, G->ad_golem_walk30);
	QCPP_CALL(569401, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:126
void ad_golem_walk30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk30, 2);
	// void() ad_golem_walk30 =[ $walk30, ad_golem_walk31 ] {ad_golem_ai_walk();};
	QCPP_STATE(80.0f, G->ad_golem_walk31);
	QCPP_CALL(569404, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:127
void ad_golem_walk31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk31, 2);
	// void() ad_golem_walk31 =[ $walk31, ad_golem_walk32 ] {ad_golem_ai_walk();};
	QCPP_STATE(81.0f, G->ad_golem_walk32);
	QCPP_CALL(569407, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:128
void ad_golem_walk32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk32, 2);
	// void() ad_golem_walk32 =[ $walk32, ad_golem_walk33 ] {ad_golem_ai_walk();};
	QCPP_STATE(82.0f, G->ad_golem_walk33);
	QCPP_CALL(569410, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:129
void ad_golem_walk33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk33, 2);
	// void() ad_golem_walk33 =[ $walk33, ad_golem_walk34 ] {ad_golem_ai_walk();};
	QCPP_STATE(83.0f, G->ad_golem_walk34);
	QCPP_CALL(569413, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:130
void ad_golem_walk34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_walk34, 2);
	// void() ad_golem_walk34 =[ $walk34, ad_golem_walk1 ] {ad_golem_ai_walk();};
	QCPP_STATE(84.0f, G->ad_golem_walk1);
	QCPP_CALL(569416, 0, qct::ad_golem_ai_walk);
}

// ad/ad_mon_golem.qc:133
void ad_golem_ai_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_ai_run, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	// if (self.frame == $run1 || self.frame == $run13)
	if (E(G->self)->frame == 85.0f || E(G->self)->frame == 97.0f)
	{
		// { ad_ai_run(0); ad_monster_footstep(ad_FALSE); }
		qc::ad_ai_run(0.0f);
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.frame == $run2 || self.frame == $run14) ad_ai_run(3);
	}
	else
	{
		if (E(G->self)->frame == 86.0f || E(G->self)->frame == 98.0f)
		{
			qc::ad_ai_run(3.0f);
			// else ad_ai_run(5);
		}
		else
		{
			qc::ad_ai_run(5.0f);
			// self.nextthink = time + 0.05;
		}
	}
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 569443));
	QCPP_STOREP(QI(t1), QI(G->time + 0.0500000007f));
	// if (self.frame == $run7 || self.frame == $run18) ad_monster_idle_sound();
	if (E(G->self)->frame == 91.0f || E(G->self)->frame == 102.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// };
}

// ad/ad_mon_golem.qc:142
void ad_golem_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run1, 2);
	// void() ad_golem_run1 =[ $run1, ad_golem_run2 ] {ad_golem_ai_run();};
	QCPP_STATE(85.0f, G->ad_golem_run2);
	QCPP_CALL(569455, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:143
void ad_golem_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run2, 2);
	// void() ad_golem_run2 =[ $run2, ad_golem_run3 ] {ad_golem_ai_run();};
	QCPP_STATE(86.0f, G->ad_golem_run3);
	QCPP_CALL(569458, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:144
void ad_golem_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run3, 2);
	// void() ad_golem_run3 =[ $run3, ad_golem_run4 ] {ad_golem_ai_run();};
	QCPP_STATE(87.0f, G->ad_golem_run4);
	QCPP_CALL(569461, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:145
void ad_golem_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run4, 2);
	// void() ad_golem_run4 =[ $run4, ad_golem_run5 ] {ad_golem_ai_run();};
	QCPP_STATE(88.0f, G->ad_golem_run5);
	QCPP_CALL(569464, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:146
void ad_golem_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run5, 2);
	// void() ad_golem_run5 =[ $run5, ad_golem_run6 ] {ad_golem_ai_run();};
	QCPP_STATE(89.0f, G->ad_golem_run6);
	QCPP_CALL(569467, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:147
void ad_golem_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run6, 2);
	// void() ad_golem_run6 =[ $run6, ad_golem_run7 ] {ad_golem_ai_run();};
	QCPP_STATE(90.0f, G->ad_golem_run7);
	QCPP_CALL(569470, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:148
void ad_golem_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run7, 2);
	// void() ad_golem_run7 =[ $run7, ad_golem_run8 ] {ad_golem_ai_run();};
	QCPP_STATE(91.0f, G->ad_golem_run8);
	QCPP_CALL(569473, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:149
void ad_golem_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run8, 2);
	// void() ad_golem_run8 =[ $run8, ad_golem_run9 ] {ad_golem_ai_run();};
	QCPP_STATE(92.0f, G->ad_golem_run9);
	QCPP_CALL(569476, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:150
void ad_golem_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run9, 2);
	// void() ad_golem_run9 =[ $run9, ad_golem_run10 ] {ad_golem_ai_run();};
	QCPP_STATE(93.0f, G->ad_golem_run10);
	QCPP_CALL(569479, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:151
void ad_golem_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run10, 2);
	// void() ad_golem_run10 =[ $run10, ad_golem_run11 ] {ad_golem_ai_run();};
	QCPP_STATE(94.0f, G->ad_golem_run11);
	QCPP_CALL(569482, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:152
void ad_golem_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run11, 2);
	// void() ad_golem_run11 =[ $run11, ad_golem_run12 ] {ad_golem_ai_run();};
	QCPP_STATE(95.0f, G->ad_golem_run12);
	QCPP_CALL(569485, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:153
void ad_golem_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run12, 2);
	// void() ad_golem_run12 =[ $run12, ad_golem_run13 ] {ad_golem_ai_run();};
	QCPP_STATE(96.0f, G->ad_golem_run13);
	QCPP_CALL(569488, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:154
void ad_golem_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run13, 2);
	// void() ad_golem_run13 =[ $run13, ad_golem_run14 ] {ad_golem_ai_run();};
	QCPP_STATE(97.0f, G->ad_golem_run14);
	QCPP_CALL(569491, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:155
void ad_golem_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run14, 2);
	// void() ad_golem_run14 =[ $run14, ad_golem_run15 ] {ad_golem_ai_run();};
	QCPP_STATE(98.0f, G->ad_golem_run15);
	QCPP_CALL(569494, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:156
void ad_golem_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run15, 2);
	// void() ad_golem_run15 =[ $run15, ad_golem_run16 ] {ad_golem_ai_run();};
	QCPP_STATE(99.0f, G->ad_golem_run16);
	QCPP_CALL(569497, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:157
void ad_golem_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run16, 2);
	// void() ad_golem_run16 =[ $run16, ad_golem_run17 ] {ad_golem_ai_run();};
	QCPP_STATE(100.0f, G->ad_golem_run17);
	QCPP_CALL(569500, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:158
void ad_golem_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run17, 2);
	// void() ad_golem_run17 =[ $run17, ad_golem_run18 ] {ad_golem_ai_run();};
	QCPP_STATE(101.0f, G->ad_golem_run18);
	QCPP_CALL(569503, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:159
void ad_golem_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run18, 2);
	// void() ad_golem_run18 =[ $run18, ad_golem_run19 ] {ad_golem_ai_run();};
	QCPP_STATE(102.0f, G->ad_golem_run19);
	QCPP_CALL(569506, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:160
void ad_golem_run19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run19, 2);
	// void() ad_golem_run19 =[ $run19, ad_golem_run20 ] {ad_golem_ai_run();};
	QCPP_STATE(103.0f, G->ad_golem_run20);
	QCPP_CALL(569509, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:161
void ad_golem_run20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run20, 2);
	// void() ad_golem_run20 =[ $run20, ad_golem_run21 ] {ad_golem_ai_run();};
	QCPP_STATE(104.0f, G->ad_golem_run21);
	QCPP_CALL(569512, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:162
void ad_golem_run21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run21, 2);
	// void() ad_golem_run21 =[ $run21, ad_golem_run22 ] {ad_golem_ai_run();};
	QCPP_STATE(105.0f, G->ad_golem_run22);
	QCPP_CALL(569515, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:163
void ad_golem_run22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run22, 2);
	// void() ad_golem_run22 =[ $run22, ad_golem_run23 ] {ad_golem_ai_run();};
	QCPP_STATE(106.0f, G->ad_golem_run23);
	QCPP_CALL(569518, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:164
void ad_golem_run23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_run23, 2);
	// void() ad_golem_run23 =[ $run23, ad_golem_run1 ] {ad_golem_ai_run();};
	QCPP_STATE(107.0f, G->ad_golem_run1);
	QCPP_CALL(569521, 0, qct::ad_golem_ai_run);
}

// ad/ad_mon_golem.qc:169
void ad_golem_mcharge (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_mcharge, 2);
	const Ent self = game::self ();
	// void(float ad_dist) ad_golem_mcharge = { ad_ai_charge(ad_dist);self.nextthink = time + 0.05;};
	qc::ad_ai_charge(ad_dist);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:172
void ad_golem_punch1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch1, 3);
	// void() ad_golem_punch1 = [ $punch1, ad_golem_punch2 ] {ad_golem_mcharge(5);};
	QCPP_STATE(109.0f, G->ad_golem_punch2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569531, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:173
void ad_golem_punch2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch2, 3);
	// void() ad_golem_punch2 = [ $punch2, ad_golem_punch3 ] {ad_golem_mcharge(5);};
	QCPP_STATE(110.0f, G->ad_golem_punch3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569535, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:174
void ad_golem_punch3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch3, 3);
	// void() ad_golem_punch3 = [ $punch3, ad_golem_punch4 ] {ad_golem_mcharge(5);};
	QCPP_STATE(111.0f, G->ad_golem_punch4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569539, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:175
void ad_golem_punch4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch4, 3);
	// void() ad_golem_punch4 = [ $punch4, ad_golem_punch5 ] {ad_golem_mcharge(5);};
	QCPP_STATE(112.0f, G->ad_golem_punch5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569543, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:176
void ad_golem_punch5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch5, 3);
	// void() ad_golem_punch5 = [ $punch5, ad_golem_punch6 ] {ad_golem_mcharge(5);};
	QCPP_STATE(113.0f, G->ad_golem_punch6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569547, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:177
void ad_golem_punch6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch6, 3);
	// void() ad_golem_punch6 = [ $punch6, ad_golem_punch7 ] {ad_golem_mcharge(5);};
	QCPP_STATE(114.0f, G->ad_golem_punch7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569551, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:178
void ad_golem_punch7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch7, 3);
	// void() ad_golem_punch7 = [ $punch7, ad_golem_punch8 ] {ad_golem_mcharge(5);};
	QCPP_STATE(115.0f, G->ad_golem_punch8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569555, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:179
void ad_golem_punch8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch8, 3);
	// void() ad_golem_punch8 = [ $punch8, ad_golem_punch9 ] {ad_golem_mcharge(5);};
	QCPP_STATE(116.0f, G->ad_golem_punch9);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569559, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:180
void ad_golem_punch9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch9, 3);
	// void() ad_golem_punch9 = [ $punch9, ad_golem_punch10 ] {ad_golem_mcharge(5);
	QCPP_STATE(117.0f, G->ad_golem_punch10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569563, 1, qct::ad_golem_mcharge);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69201, "golem/melee_swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(569569, 5, qct::sound);
}

// ad/ad_mon_golem.qc:182
void ad_golem_punch10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch10, 3);
	// void() ad_golem_punch10 = [ $punch10, ad_golem_punch11 ] {ad_golem_mcharge(4);};
	QCPP_STATE(118.0f, G->ad_golem_punch11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569573, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:183
void ad_golem_punch11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch11, 3);
	// void() ad_golem_punch11 = [ $punch11, ad_golem_punch12 ] {ad_golem_mcharge(3);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(119.0f, G->ad_golem_punch12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569577, 1, qct::ad_golem_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(569579, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:184
void ad_golem_punch12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch12, 3);
	// void() ad_golem_punch12 = [ $punch12, ad_golem_punch13 ] {ad_golem_mcharge(2);
	QCPP_STATE(120.0f, G->ad_golem_punch13);
	qc::ad_golem_mcharge(2.0f);
	// self.ad_meleehitsound = "golem/melee_pound.wav";
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69202, "golem/melee_pound.wav")));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:189
void ad_golem_punch13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch13, 3);
	// void() ad_golem_punch13 = [ $punch13, ad_golem_punch14 ] {ad_golem_mcharge(1);};
	QCPP_STATE(121.0f, G->ad_golem_punch14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569595, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:190
void ad_golem_punch14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch14, 3);
	// void() ad_golem_punch14 = [ $punch14, ad_golem_punch15 ] {ad_golem_mcharge(1);};
	QCPP_STATE(122.0f, G->ad_golem_punch15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569599, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:191
void ad_golem_punch15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch15, 3);
	// void() ad_golem_punch15 = [ $punch15, ad_golem_punch16 ] {ad_golem_mcharge(1);};
	QCPP_STATE(123.0f, G->ad_golem_punch16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569603, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:192
void ad_golem_punch16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch16, 3);
	// void() ad_golem_punch16 = [ $punch16, ad_golem_punch17 ] {ad_golem_mcharge(1);};
	QCPP_STATE(124.0f, G->ad_golem_punch17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569607, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:193
void ad_golem_punch17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch17, 3);
	// void() ad_golem_punch17 = [ $punch17, ad_golem_punch18 ] {ad_golem_mcharge(2);};
	QCPP_STATE(125.0f, G->ad_golem_punch18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(569611, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:194
void ad_golem_punch18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch18, 3);
	// void() ad_golem_punch18 = [ $punch18, ad_golem_punch19 ] {ad_golem_mcharge(3);};
	QCPP_STATE(126.0f, G->ad_golem_punch19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569615, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:195
void ad_golem_punch19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch19, 3);
	// void() ad_golem_punch19 = [ $punch19, ad_golem_punch20 ] {ad_golem_mcharge(4);};
	QCPP_STATE(127.0f, G->ad_golem_punch20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569619, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:196
void ad_golem_punch20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch20, 3);
	// void() ad_golem_punch20 = [ $punch20, ad_golem_punch21 ] {ad_golem_mcharge(5);};
	QCPP_STATE(128.0f, G->ad_golem_punch21);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569623, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:197
void ad_golem_punch21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch21, 3);
	// void() ad_golem_punch21 = [ $punch21, ad_golem_punch22 ] {ad_golem_mcharge(5);};
	QCPP_STATE(129.0f, G->ad_golem_punch22);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569627, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:198
void ad_golem_punch22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch22, 3);
	// void() ad_golem_punch22 = [ $punch22, ad_golem_punch23 ] {ad_golem_mcharge(5);};
	QCPP_STATE(130.0f, G->ad_golem_punch23);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569631, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:199
void ad_golem_punch23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch23, 3);
	// void() ad_golem_punch23 = [ $punch23, ad_golem_punch24 ] {ad_golem_mcharge(5);};
	QCPP_STATE(131.0f, G->ad_golem_punch24);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569635, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:200
void ad_golem_punch24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_punch24, 3);
	// void() ad_golem_punch24 = [ $punch24, ad_golem_run1 ] {ad_golem_mcharge(5);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(132.0f, G->ad_golem_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569639, 1, qct::ad_golem_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(569641, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:203
void ad_golem_pound1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound1, 3);
	// void() ad_golem_pound1 = [ $pound1, ad_golem_pound2 ] {ad_golem_mcharge(5);};
	QCPP_STATE(133.0f, G->ad_golem_pound2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569645, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:204
void ad_golem_pound2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound2, 3);
	// void() ad_golem_pound2 = [ $pound2, ad_golem_pound3 ] {ad_golem_mcharge(5);};
	QCPP_STATE(134.0f, G->ad_golem_pound3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569649, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:205
void ad_golem_pound3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound3, 3);
	// void() ad_golem_pound3 = [ $pound3, ad_golem_pound4 ] {ad_golem_mcharge(5);};
	QCPP_STATE(135.0f, G->ad_golem_pound4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569653, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:206
void ad_golem_pound4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound4, 3);
	// void() ad_golem_pound4 = [ $pound4, ad_golem_pound5 ] {ad_golem_mcharge(5);};
	QCPP_STATE(136.0f, G->ad_golem_pound5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569657, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:207
void ad_golem_pound5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound5, 3);
	// void() ad_golem_pound5 = [ $pound5, ad_golem_pound6 ] {ad_golem_mcharge(5);};
	QCPP_STATE(137.0f, G->ad_golem_pound6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569661, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:208
void ad_golem_pound6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound6, 3);
	// void() ad_golem_pound6 = [ $pound6, ad_golem_pound7 ] {ad_golem_mcharge(5);};
	QCPP_STATE(138.0f, G->ad_golem_pound7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569665, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:209
void ad_golem_pound7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound7, 3);
	// void() ad_golem_pound7 = [ $pound7, ad_golem_pound8 ] {ad_golem_mcharge(5);};
	QCPP_STATE(139.0f, G->ad_golem_pound8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569669, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:210
void ad_golem_pound8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound8, 3);
	// void() ad_golem_pound8 = [ $pound8, ad_golem_pound9 ] {ad_golem_mcharge(5);};
	QCPP_STATE(140.0f, G->ad_golem_pound9);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569673, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:211
void ad_golem_pound9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound9, 3);
	// void() ad_golem_pound9 = [ $pound9, ad_golem_pound10 ] {ad_golem_mcharge(5);
	QCPP_STATE(141.0f, G->ad_golem_pound10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569677, 1, qct::ad_golem_mcharge);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69201, "golem/melee_swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(569683, 5, qct::sound);
}

// ad/ad_mon_golem.qc:213
void ad_golem_pound10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound10, 3);
	// void() ad_golem_pound10 = [ $pound10, ad_golem_pound11 ] {ad_golem_mcharge(4);};
	QCPP_STATE(142.0f, G->ad_golem_pound11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569687, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:214
void ad_golem_pound11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound11, 3);
	// void() ad_golem_pound11 = [ $pound11, ad_golem_pound12 ] {ad_golem_mcharge(3);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(143.0f, G->ad_golem_pound12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569691, 1, qct::ad_golem_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(569693, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:215
void ad_golem_pound12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound12, 3);
	// void() ad_golem_pound12 = [ $pound12, ad_golem_pound13 ] {ad_golem_mcharge(2);
	QCPP_STATE(144.0f, G->ad_golem_pound13);
	qc::ad_golem_mcharge(2.0f);
	// self.ad_meleehitsound = "golem/melee_pound.wav";
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69202, "golem/melee_pound.wav")));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(40);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(40.0f);
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:220
void ad_golem_pound13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound13, 3);
	// void() ad_golem_pound13 = [ $pound13, ad_golem_pound14 ] {ad_golem_mcharge(1);};
	QCPP_STATE(145.0f, G->ad_golem_pound14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569709, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:221
void ad_golem_pound14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound14, 3);
	// void() ad_golem_pound14 = [ $pound14, ad_golem_pound15 ] {ad_golem_mcharge(1);};
	QCPP_STATE(146.0f, G->ad_golem_pound15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569713, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:222
void ad_golem_pound15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound15, 3);
	// void() ad_golem_pound15 = [ $pound15, ad_golem_pound16 ] {ad_golem_mcharge(1);};
	QCPP_STATE(147.0f, G->ad_golem_pound16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569717, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:223
void ad_golem_pound16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound16, 3);
	// void() ad_golem_pound16 = [ $pound16, ad_golem_pound17 ] {ad_golem_mcharge(1);};
	QCPP_STATE(148.0f, G->ad_golem_pound17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569721, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:224
void ad_golem_pound17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound17, 3);
	// void() ad_golem_pound17 = [ $pound17, ad_golem_pound18 ] {ad_golem_mcharge(2);};
	QCPP_STATE(149.0f, G->ad_golem_pound18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(569725, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:225
void ad_golem_pound18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound18, 3);
	// void() ad_golem_pound18 = [ $pound18, ad_golem_pound19 ] {ad_golem_mcharge(3);};
	QCPP_STATE(150.0f, G->ad_golem_pound19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569729, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:226
void ad_golem_pound19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound19, 3);
	// void() ad_golem_pound19 = [ $pound19, ad_golem_pound20 ] {ad_golem_mcharge(4);};
	QCPP_STATE(151.0f, G->ad_golem_pound20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569733, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:227
void ad_golem_pound20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound20, 3);
	// void() ad_golem_pound20 = [ $pound20, ad_golem_pound21 ] {ad_golem_mcharge(5);};
	QCPP_STATE(152.0f, G->ad_golem_pound21);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569737, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:228
void ad_golem_pound21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound21, 3);
	// void() ad_golem_pound21 = [ $pound21, ad_golem_pound22 ] {ad_golem_mcharge(5);};
	QCPP_STATE(153.0f, G->ad_golem_pound22);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569741, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:229
void ad_golem_pound22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound22, 3);
	// void() ad_golem_pound22 = [ $pound22, ad_golem_pound23 ] {ad_golem_mcharge(5);};
	QCPP_STATE(154.0f, G->ad_golem_pound23);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569745, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:230
void ad_golem_pound23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound23, 3);
	// void() ad_golem_pound23 = [ $pound23, ad_golem_pound24 ] {ad_golem_mcharge(5);};
	QCPP_STATE(155.0f, G->ad_golem_pound24);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569749, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:231
void ad_golem_pound24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pound24, 3);
	// void() ad_golem_pound24 = [ $pound24, ad_golem_run1 ] {ad_golem_mcharge(5);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(156.0f, G->ad_golem_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569753, 1, qct::ad_golem_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(569755, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:234
void ad_golem_knock1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock1, 3);
	// void() ad_golem_knock1 = [ $knock1, ad_golem_knock2 ] {ad_golem_mcharge(5);};
	QCPP_STATE(227.0f, G->ad_golem_knock2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569759, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:235
void ad_golem_knock2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock2, 3);
	// void() ad_golem_knock2 = [ $knock2, ad_golem_knock3 ] {ad_golem_mcharge(6);};
	QCPP_STATE(228.0f, G->ad_golem_knock3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(569763, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:236
void ad_golem_knock3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock3, 3);
	// void() ad_golem_knock3 = [ $knock3, ad_golem_knock4 ] {ad_golem_mcharge(7);};
	QCPP_STATE(229.0f, G->ad_golem_knock4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(569767, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:237
void ad_golem_knock4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock4, 3);
	// void() ad_golem_knock4 = [ $knock4, ad_golem_knock5 ] {ad_golem_mcharge(8);};
	QCPP_STATE(230.0f, G->ad_golem_knock5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(569771, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:238
void ad_golem_knock5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock5, 3);
	// void() ad_golem_knock5 = [ $knock5, ad_golem_knock6 ] {ad_golem_mcharge(9);};
	QCPP_STATE(231.0f, G->ad_golem_knock6);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(569775, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:239
void ad_golem_knock6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock6, 3);
	// void() ad_golem_knock6 = [ $knock7, ad_golem_knock7 ] {ad_golem_mcharge(10);};
	QCPP_STATE(233.0f, G->ad_golem_knock7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(569779, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:240
void ad_golem_knock7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock7, 3);
	// void() ad_golem_knock7 = [ $knock6, ad_golem_knock8 ] {ad_golem_mcharge(9);};
	QCPP_STATE(232.0f, G->ad_golem_knock8);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(569783, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:241
void ad_golem_knock8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock8, 3);
	// void() ad_golem_knock8 = [ $knock8, ad_golem_knock9 ] {ad_golem_mcharge(8);};
	QCPP_STATE(234.0f, G->ad_golem_knock9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(569787, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:242
void ad_golem_knock9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock9, 3);
	// void() ad_golem_knock9 = [ $knock9, ad_golem_knock10 ] {ad_golem_mcharge(7);};
	QCPP_STATE(235.0f, G->ad_golem_knock10);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(569791, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:243
void ad_golem_knock10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock10, 3);
	// void() ad_golem_knock10 = [ $knock10, ad_golem_knock11 ] {ad_golem_mcharge(6);};
	QCPP_STATE(236.0f, G->ad_golem_knock11);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(569795, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:244
void ad_golem_knock11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock11, 3);
	// void() ad_golem_knock11 = [ $knock11, ad_golem_knock12 ] {ad_golem_mcharge(5);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(237.0f, G->ad_golem_knock12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569799, 1, qct::ad_golem_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(569801, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:245
void ad_golem_knock12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock12, 3);
	// void() ad_golem_knock12 = [ $knock12, ad_golem_knock13 ] {ad_golem_mcharge(5);
	QCPP_STATE(238.0f, G->ad_golem_knock13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569805, 1, qct::ad_golem_mcharge);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69201, "golem/melee_swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(569811, 5, qct::sound);
}

// ad/ad_mon_golem.qc:247
void ad_golem_knock13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock13, 3);
	// void() ad_golem_knock13 = [ $knock13, ad_golem_knock14 ] {ad_golem_mcharge(4);};
	QCPP_STATE(239.0f, G->ad_golem_knock14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569815, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:248
void ad_golem_knock14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock14, 3);
	// void() ad_golem_knock14 = [ $knock14, ad_golem_knock15 ] {ad_golem_mcharge(3);};
	QCPP_STATE(240.0f, G->ad_golem_knock15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569819, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:249
void ad_golem_knock15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock15, 3);
	// void() ad_golem_knock15 = [ $knock15, ad_golem_knock16 ] {ad_golem_mcharge(2);};
	QCPP_STATE(241.0f, G->ad_golem_knock16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(569823, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:250
void ad_golem_knock16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock16, 3);
	int t1;
	glm::vec3 v0;
	// void() ad_golem_knock16 = [ $knock16, ad_golem_knock17 ] {ad_golem_mcharge(1);
	QCPP_STATE(242.0f, G->ad_golem_knock17);
	qc::ad_golem_mcharge(1.0f);
	// self.ad_meleehitsound = "golem/melee_punch.wav";
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69203, "golem/melee_punch.wav")));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	// if (self.ad_meleecontact == ad_FALSE) {
	if (E(G->self)->ad_meleecontact == G->cVR_OffHand)
	{
		// self.pos1 = self.enemy.origin - self.origin;
		v0 = E(E(G->self)->enemy)->origin - E(G->self)->origin;
		game::self ().set (&qfields::pos1, v0);
		// self.pos1_z = 0;
		QSETF(G->self, fld::pos1_z, 569843, 0.0f);
		// self.pos1 = normalize(self.pos1);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1));
		QSETV3(G->self, fld::pos1, 569847, QV(OFS_RETURN));
		// self.enemy.velocity = self.enemy.velocity + self.pos1 * 400;
		v0 = E(E(G->self)->enemy)->velocity + (E(G->self)->pos1 * 400.0f);
		Ent (E(G->self)->enemy).set (&qfields::velocity, v0);
		// self.enemy.velocity_z = self.enemy.velocity_z + 250;
		QSETF(E(G->self)->enemy, fld::velocity_z, 569861, E(E(G->self)->enemy)->velocity.z + 250.0f);
		// self.enemy.flags = self.enemy.flags - (self.enemy.flags & ad_FL_ONGROUND);
		t1 = QI(E(E(G->self)->enemy)->flags - (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_ONGROUND_));
		Ent (E(G->self)->enemy).set (&qfields::flags, QF(t1));
	}
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:264
void ad_golem_knock17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock17, 3);
	// void() ad_golem_knock17 = [ $knock17, ad_golem_knock18 ] {ad_golem_mcharge(1);};
	QCPP_STATE(243.0f, G->ad_golem_knock18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(569877, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:265
void ad_golem_knock18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock18, 3);
	// void() ad_golem_knock18 = [ $knock18, ad_golem_knock19 ] {ad_golem_mcharge(2);};
	QCPP_STATE(244.0f, G->ad_golem_knock19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(569881, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:266
void ad_golem_knock19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock19, 3);
	// void() ad_golem_knock19 = [ $knock19, ad_golem_knock20 ] {ad_golem_mcharge(3);};
	QCPP_STATE(245.0f, G->ad_golem_knock20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(569885, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:267
void ad_golem_knock20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock20, 3);
	// void() ad_golem_knock20 = [ $knock20, ad_golem_knock21 ] {ad_golem_mcharge(4);};
	QCPP_STATE(246.0f, G->ad_golem_knock21);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(569889, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:268
void ad_golem_knock21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock21, 3);
	// void() ad_golem_knock21 = [ $knock21, ad_golem_knock22 ] {ad_golem_mcharge(5);};
	QCPP_STATE(247.0f, G->ad_golem_knock22);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569893, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:269
void ad_golem_knock22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock22, 3);
	// void() ad_golem_knock22 = [ $knock22, ad_golem_knock23 ] {ad_golem_mcharge(5);};
	QCPP_STATE(248.0f, G->ad_golem_knock23);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569897, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:270
void ad_golem_knock23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock23, 3);
	// void() ad_golem_knock23 = [ $knock23, ad_golem_knock24 ] {ad_golem_mcharge(5);};
	QCPP_STATE(249.0f, G->ad_golem_knock24);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(569901, 1, qct::ad_golem_mcharge);
}

// ad/ad_mon_golem.qc:271
void ad_golem_knock24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_knock24, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_golem_knock24 = [ $knock24, ad_golem_run1 ] {
	QCPP_STATE(250.0f, G->ad_golem_run1);
	// ad_golem_mcharge(5);
	qc::ad_golem_mcharge(5.0f);
	// if (self.enemy.health > 1 && !(self.spawnflags & ad_MON_GOLEM_MELEEONLY)) {
	t0 = QI(E(self->enemy)->health > 1.0f);
	if (t0)
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF(t0) && t1)
	{
		// if (!ad_visblocked_wide(self.enemy, '0 0 34', '0 0 24')) {
		t0 = QI(qc::ad_visblocked_wide(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 34.0f), glm::vec3(0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished (2 + 2*random());
			t0 = QI(2.0f * qbi::random());
			qc::ad_SUB_AttackFinished(2.0f + QF(t0));
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_golem.qc:284
void ad_golem_footstomp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_footstomp, 4);
	const Ent self = game::self ();
	// void() ad_golem_footstomp = {self.nextthink = time + 0.05;};
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:286
void ad_golem_stomp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp1, 2);
	const Ent self = game::self ();
	// void() ad_golem_stomp1 = [ $stomp1, ad_golem_stomp2 ] {ad_golem_footstomp();
	QCPP_STATE(203.0f, G->ad_golem_stomp2);
	qc::ad_golem_footstomp();
	// self.ad_pain_finished = time + self.ad_pain_timeout;};
	self.set (&qfields::ad_pain_finished, G->time + self->ad_pain_timeout);
}

// ad/ad_mon_golem.qc:288
void ad_golem_stomp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp2, 2);
	const Ent self = game::self ();
	// void() ad_golem_stomp2 = [ $stomp2, ad_golem_stomp3 ] {ad_golem_footstomp();
	QCPP_STATE(204.0f, G->ad_golem_stomp3);
	QCPP_CALL(569941, 0, qct::ad_golem_footstomp);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);};
	F(OFS_PARM2) = self->ad_sight_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(569947, 5, qct::sound);
}

// ad/ad_mon_golem.qc:290
void ad_golem_stomp3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp3, 2);
	// void() ad_golem_stomp3 = [ $stomp3, ad_golem_stomp4 ] {ad_golem_footstomp();};
	QCPP_STATE(205.0f, G->ad_golem_stomp4);
	QCPP_CALL(569950, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:291
void ad_golem_stomp4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp4, 2);
	// void() ad_golem_stomp4 = [ $stomp4, ad_golem_stomp5 ] {ad_golem_footstomp();};
	QCPP_STATE(206.0f, G->ad_golem_stomp5);
	QCPP_CALL(569953, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:292
void ad_golem_stomp5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp5, 2);
	// void() ad_golem_stomp5 = [ $stomp5, ad_golem_stomp6 ] {ad_golem_footstomp();ad_monster_idle_sound();};
	QCPP_STATE(207.0f, G->ad_golem_stomp6);
	QCPP_CALL(569956, 0, qct::ad_golem_footstomp);
	QCPP_CALL(569957, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_golem.qc:293
void ad_golem_stomp6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp6, 2);
	// void() ad_golem_stomp6 = [ $stomp6, ad_golem_stomp7 ] {ad_golem_footstomp();};
	QCPP_STATE(208.0f, G->ad_golem_stomp7);
	QCPP_CALL(569960, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:294
void ad_golem_stomp7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp7, 2);
	// void() ad_golem_stomp7 = [ $stomp7, ad_golem_stomp8 ] {ad_golem_footstomp();};
	QCPP_STATE(209.0f, G->ad_golem_stomp8);
	QCPP_CALL(569963, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:295
void ad_golem_stomp8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp8, 2);
	// void() ad_golem_stomp8 = [ $stomp8, ad_golem_stomp9 ] {ad_golem_footstomp();};
	QCPP_STATE(210.0f, G->ad_golem_stomp9);
	QCPP_CALL(569966, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:296
void ad_golem_stomp9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp9, 2);
	// void() ad_golem_stomp9 = [ $stomp9, ad_golem_stomp10 ] {ad_golem_footstomp();};
	QCPP_STATE(211.0f, G->ad_golem_stomp10);
	QCPP_CALL(569969, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:297
void ad_golem_stomp10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp10, 2);
	// void() ad_golem_stomp10 = [ $stomp10, ad_golem_stomp11 ] {ad_golem_footstomp();};
	QCPP_STATE(212.0f, G->ad_golem_stomp11);
	QCPP_CALL(569972, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:298
void ad_golem_stomp11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp11, 2);
	// void() ad_golem_stomp11 = [ $stomp11, ad_golem_stomp12 ] {ad_golem_footstomp();};
	QCPP_STATE(213.0f, G->ad_golem_stomp12);
	QCPP_CALL(569975, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:299
void ad_golem_stomp12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp12, 2);
	// void() ad_golem_stomp12 = [ $stomp12, ad_golem_stomp13 ] {ad_golem_footstomp();};
	QCPP_STATE(214.0f, G->ad_golem_stomp13);
	QCPP_CALL(569978, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:300
void ad_golem_stomp13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp13, 2);
	// void() ad_golem_stomp13 = [ $stomp13, ad_golem_stomp14 ] {
	QCPP_STATE(215.0f, G->ad_golem_stomp14);
	// ad_golem_footstomp(); self.ad_meleehitsound = "golem/groundslam.wav";
	qc::ad_golem_footstomp();
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69204, "golem/groundslam.wav")));
	// ad_ai_shockwave(ad_MONAI_STOMPIMPACT, ad_MONAI_STOMPDAMAGE, ad_MONAI_STOMPRADIUS, ad_MONAI_STOMPFORWARD, ad_MONAI_STOMPUP);
	qc::ad_ai_shockwave(G->ad_MONAI_STOMPIMPACT, G->IID_LAVA_NAILGUN_, G->FL_ONGROUND_, G->VR_GRENSHOT_KNOCK_MIN_, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_golem.qc:304
void ad_golem_stomp14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp14, 2);
	// void() ad_golem_stomp14 = [ $stomp14, ad_golem_stomp15 ] {ad_golem_footstomp();};
	QCPP_STATE(216.0f, G->ad_golem_stomp15);
	QCPP_CALL(569992, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:305
void ad_golem_stomp15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp15, 2);
	// void() ad_golem_stomp15 = [ $stomp15, ad_golem_stomp16 ] {ad_golem_footstomp();};
	QCPP_STATE(217.0f, G->ad_golem_stomp16);
	QCPP_CALL(569995, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:306
void ad_golem_stomp16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp16, 2);
	// void() ad_golem_stomp16 = [ $stomp16, ad_golem_stomp17 ] {ad_golem_footstomp();ad_monster_idle_sound();};
	QCPP_STATE(218.0f, G->ad_golem_stomp17);
	QCPP_CALL(569998, 0, qct::ad_golem_footstomp);
	QCPP_CALL(569999, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_golem.qc:307
void ad_golem_stomp17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp17, 2);
	// void() ad_golem_stomp17 = [ $stomp17, ad_golem_stomp18 ] {ad_golem_footstomp();};
	QCPP_STATE(219.0f, G->ad_golem_stomp18);
	QCPP_CALL(570002, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:308
void ad_golem_stomp18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp18, 2);
	// void() ad_golem_stomp18 = [ $stomp18, ad_golem_stomp19 ] {ad_golem_footstomp();};
	QCPP_STATE(220.0f, G->ad_golem_stomp19);
	QCPP_CALL(570005, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:309
void ad_golem_stomp19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp19, 2);
	// void() ad_golem_stomp19 = [ $stomp19, ad_golem_stomp20 ] {ad_golem_footstomp();};
	QCPP_STATE(221.0f, G->ad_golem_stomp20);
	QCPP_CALL(570008, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:310
void ad_golem_stomp20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp20, 2);
	// void() ad_golem_stomp20 = [ $stomp20, ad_golem_stomp21 ] {ad_golem_footstomp();};
	QCPP_STATE(222.0f, G->ad_golem_stomp21);
	QCPP_CALL(570011, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:311
void ad_golem_stomp21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp21, 2);
	// void() ad_golem_stomp21 = [ $stomp21, ad_golem_stomp22 ] {ad_golem_footstomp();};
	QCPP_STATE(223.0f, G->ad_golem_stomp22);
	QCPP_CALL(570014, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:312
void ad_golem_stomp22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp22, 2);
	// void() ad_golem_stomp22 = [ $stomp22, ad_golem_stomp23 ] {ad_golem_footstomp();};
	QCPP_STATE(224.0f, G->ad_golem_stomp23);
	QCPP_CALL(570017, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:313
void ad_golem_stomp23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp23, 2);
	// void() ad_golem_stomp23 = [ $stomp23, ad_golem_stomp24 ] {ad_golem_footstomp();};
	QCPP_STATE(225.0f, G->ad_golem_stomp24);
	QCPP_CALL(570020, 0, qct::ad_golem_footstomp);
}

// ad/ad_mon_golem.qc:314
void ad_golem_stomp24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_stomp24, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_golem_stomp24 = [ $stomp24, ad_golem_run1 ] {
	QCPP_STATE(226.0f, G->ad_golem_run1);
	// ad_golem_footstomp(); ad_monster_footstep(ad_FALSE);
	qc::ad_golem_footstomp();
	qc::ad_monster_footstep(G->cVR_OffHand);
	// if (self.enemy.health > 1 && !(self.spawnflags & ad_MON_GOLEM_MELEEONLY)) {
	t0 = QI(E(self->enemy)->health > 1.0f);
	if (t0)
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF(t0) && t1)
	{
		// if (!ad_visblocked_wide(self.enemy, '0 0 34', '0 0 24')) {
		t0 = QI(qc::ad_visblocked_wide(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 34.0f), glm::vec3(0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished (2 + 2*random());
			t0 = QI(2.0f * qbi::random());
			qc::ad_SUB_AttackFinished(2.0f + QF(t0));
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_golem.qc:330
void ad_golem_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_melee, 5);
	const Ent self = game::self ();
	// if (self.enemy.flags & ad_FL_MONSTER) ad_golem_knock1();
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_golem_knock1();
		// }
		return;
	}
	// self.ad_meleeattack = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::ad_meleeattack, F(OFS_RETURN));
	// if (self.ad_meleeattack < 0.2) ad_golem_knock1();
	if (self->ad_meleeattack < 0.200000003f)
	{
		qc::ad_golem_knock1();
		// }
		return;
	}
	// else if (self.ad_meleeattack < 0.6) ad_golem_punch1();
	if (self->ad_meleeattack < 0.600000024f)
	{
		qc::ad_golem_punch1();
		// }
		return;
	}
	// else ad_golem_pound1();
	qc::ad_golem_pound1();
	// }
}

// ad/ad_mon_golem.qc:344
void ad_golem_rockstorm ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_rockstorm, 2);
	const Ent self = game::self ();
	float ad_shotcount, ad_zpart, t1;
	int t0;
	glm::vec3 ad_org, ad_dir, ad_yrand, ad_zrand, v0;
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
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + v_forward*20;
	ad_org = self->origin + (G->v_forward * 20.0f);
	// ad_zpart = 25 + rint(random()*25);
	ad_zpart = 25.0f + qbi::rint(qbi::random() * 25.0f);
	// ad_particle_explode(ad_org, ad_zpart, 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode(ad_org, ad_zpart, 2.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (random() < 0.5) ad_shotcount = 2;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		ad_shotcount = 2.0f;
		// else ad_shotcount = 3;
	}
	else
	{
		ad_shotcount = 3.0f;
		// while (ad_shotcount > 0) {
	}
	for (;;)
	{
		frame.loop (2);
		if (!(ad_shotcount > 0.0f)) break;
		// ad_yrand = (ad_crandom()*30)*v_right;
		t0 = QI(qc::ad_crandom() * 30.0f);
		ad_yrand = QF(t0) * G->v_right;
		// ad_zrand = (ad_crandom()*30)*v_up;
		t0 = QI(qc::ad_crandom() * 30.0f);
		ad_zrand = QF(t0) * G->v_up;
		// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset) + ad_yrand + ad_zrand;
		v0 = self->origin;
		v0 = v0 + qc::ad_attack_vector(self->ad_attack_offset);
		ad_org = (v0 + ad_yrand) + ad_zrand;
		// ad_dir = (self.enemy.origin - ad_org) + (v_right*(ad_crandom()*50));
		v0 = E(self->enemy)->origin - ad_org;
		t0 = QI(qc::ad_crandom() * 50.0f);
		ad_dir = v0 + (G->v_right * QF(t0));
		// ad_dir = normalize (ad_dir);
		ad_dir = qbi::normalize(ad_dir);
		// self.ad_attack_speed = ad_SPEED_GOLEMSPIKE + (ad_skill * ad_SPEED_GOLEMSKILL) + random()*10;
		t0 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t1 = qbi::random() * 10.0f;
		t0 = QI(QF(t0) + t1);
		self.set (&qfields::ad_attack_speed, QF(t0));
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_GROCK, self.ad_attack_speed);
		qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_GROCK, self->ad_attack_speed);
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_golem.qc:382
void ad_golem_magtime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magtime, 4);
	const Ent self = game::self ();
	// void() ad_golem_magtime = {self.nextthink = time + 0.05;};
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:384
void ad_golem_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic1, 2);
	const Ent self = game::self ();
	// void() ad_golem_magic1 = [ $magic1, ad_golem_magic2 ] {ad_golem_magtime();ad_ai_face();
	QCPP_STATE(179.0f, G->ad_golem_magic2);
	qc::ad_golem_magtime();
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// sound (self, ad_CHAN_WEAPON, "golem/rockstorm.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69205, "golem/rockstorm.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_golem.qc:388
void ad_golem_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic2, 2);
	// void() ad_golem_magic2 = [ $magic2, ad_golem_magic3 ] {ad_golem_magtime();};
	QCPP_STATE(180.0f, G->ad_golem_magic3);
	QCPP_CALL(570157, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:389
void ad_golem_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic3, 2);
	// void() ad_golem_magic3 = [ $magic3, ad_golem_magic4 ] {ad_golem_magtime();ad_ai_face();};
	QCPP_STATE(181.0f, G->ad_golem_magic4);
	QCPP_CALL(570160, 0, qct::ad_golem_magtime);
	QCPP_CALL(570161, 0, qct::ad_ai_face);
}

// ad/ad_mon_golem.qc:390
void ad_golem_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic4, 2);
	// void() ad_golem_magic4 = [ $magic4, ad_golem_magic5 ] {ad_golem_magtime();};
	QCPP_STATE(182.0f, G->ad_golem_magic5);
	QCPP_CALL(570164, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:391
void ad_golem_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic5, 2);
	// void() ad_golem_magic5 = [ $magic5, ad_golem_magic6 ] {ad_golem_magtime();ad_ai_face();};
	QCPP_STATE(183.0f, G->ad_golem_magic6);
	QCPP_CALL(570167, 0, qct::ad_golem_magtime);
	QCPP_CALL(570168, 0, qct::ad_ai_face);
}

// ad/ad_mon_golem.qc:392
void ad_golem_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic6, 2);
	// void() ad_golem_magic6 = [ $magic6, ad_golem_magic7 ] {ad_golem_magtime();};
	QCPP_STATE(184.0f, G->ad_golem_magic7);
	QCPP_CALL(570171, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:393
void ad_golem_magic7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic7, 2);
	// void() ad_golem_magic7 = [ $magic7, ad_golem_magic8 ] {ad_golem_magtime();ad_ai_face();};
	QCPP_STATE(185.0f, G->ad_golem_magic8);
	QCPP_CALL(570174, 0, qct::ad_golem_magtime);
	QCPP_CALL(570175, 0, qct::ad_ai_face);
}

// ad/ad_mon_golem.qc:394
void ad_golem_magic8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic8, 2);
	// void() ad_golem_magic8 = [ $magic8, ad_golem_magic9 ] {ad_golem_magtime();};
	QCPP_STATE(186.0f, G->ad_golem_magic9);
	QCPP_CALL(570178, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:395
void ad_golem_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic9, 2);
	// void() ad_golem_magic9 = [ $magic9, ad_golem_magic10 ] {ad_golem_magtime();ad_ai_face();};
	QCPP_STATE(187.0f, G->ad_golem_magic10);
	QCPP_CALL(570181, 0, qct::ad_golem_magtime);
	QCPP_CALL(570182, 0, qct::ad_ai_face);
}

// ad/ad_mon_golem.qc:396
void ad_golem_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic10, 2);
	// void() ad_golem_magic10 = [ $magic10, ad_golem_magic11 ] {ad_golem_magtime();};
	QCPP_STATE(188.0f, G->ad_golem_magic11);
	QCPP_CALL(570185, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:397
void ad_golem_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic11, 2);
	// void() ad_golem_magic11 = [ $magic11, ad_golem_magic12 ] {ad_golem_magtime();ad_ai_face();};
	QCPP_STATE(189.0f, G->ad_golem_magic12);
	QCPP_CALL(570188, 0, qct::ad_golem_magtime);
	QCPP_CALL(570189, 0, qct::ad_ai_face);
}

// ad/ad_mon_golem.qc:398
void ad_golem_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic12, 2);
	// void() ad_golem_magic12 = [ $magic12, ad_golem_magic13 ] {ad_golem_magtime();};
	QCPP_STATE(190.0f, G->ad_golem_magic13);
	QCPP_CALL(570192, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:399
void ad_golem_magic13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic13, 4);
	bool t0;
	// void() ad_golem_magic13 = [ $magic13, ad_golem_magic14 ] {
	QCPP_STATE(191.0f, G->ad_golem_magic14);
	// if (VR_AimCone_Wait(ad_golem_magic13, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_golem_magic13.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_golem_magtime();ad_golem_rockstorm();};
	qc::ad_golem_magtime();
	qc::ad_golem_rockstorm();
}

// ad/ad_mon_golem.qc:402
void ad_golem_magic14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic14, 2);
	// void() ad_golem_magic14 = [ $magic14, ad_golem_magic15 ] {ad_golem_magtime();};
	QCPP_STATE(192.0f, G->ad_golem_magic15);
	QCPP_CALL(570205, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:403
void ad_golem_magic15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic15, 2);
	// void() ad_golem_magic15 = [ $magic15, ad_golem_magic16 ] {ad_golem_magtime();ad_golem_rockstorm();};
	QCPP_STATE(193.0f, G->ad_golem_magic16);
	QCPP_CALL(570208, 0, qct::ad_golem_magtime);
	QCPP_CALL(570209, 0, qct::ad_golem_rockstorm);
}

// ad/ad_mon_golem.qc:404
void ad_golem_magic16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic16, 2);
	// void() ad_golem_magic16 = [ $magic16, ad_golem_magic17 ] {ad_golem_magtime();};
	QCPP_STATE(194.0f, G->ad_golem_magic17);
	QCPP_CALL(570212, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:405
void ad_golem_magic17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic17, 2);
	// void() ad_golem_magic17 = [ $magic17, ad_golem_magic18 ] {ad_golem_magtime();ad_golem_rockstorm();};
	QCPP_STATE(195.0f, G->ad_golem_magic18);
	QCPP_CALL(570215, 0, qct::ad_golem_magtime);
	QCPP_CALL(570216, 0, qct::ad_golem_rockstorm);
}

// ad/ad_mon_golem.qc:406
void ad_golem_magic18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic18, 2);
	// void() ad_golem_magic18 = [ $magic18, ad_golem_magic19 ] {ad_golem_magtime();};
	QCPP_STATE(196.0f, G->ad_golem_magic19);
	QCPP_CALL(570219, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:407
void ad_golem_magic19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic19, 2);
	// void() ad_golem_magic19 = [ $magic19, ad_golem_magic20 ] {ad_golem_magtime();ad_golem_rockstorm();};
	QCPP_STATE(197.0f, G->ad_golem_magic20);
	QCPP_CALL(570222, 0, qct::ad_golem_magtime);
	QCPP_CALL(570223, 0, qct::ad_golem_rockstorm);
}

// ad/ad_mon_golem.qc:408
void ad_golem_magic20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic20, 2);
	// void() ad_golem_magic20 = [ $magic20, ad_golem_magic21 ] {ad_golem_magtime();};
	QCPP_STATE(198.0f, G->ad_golem_magic21);
	QCPP_CALL(570226, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:409
void ad_golem_magic21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic21, 2);
	// void() ad_golem_magic21 = [ $magic21, ad_golem_magic22 ] {ad_golem_magtime();ad_golem_rockstorm();};
	QCPP_STATE(199.0f, G->ad_golem_magic22);
	QCPP_CALL(570229, 0, qct::ad_golem_magtime);
	QCPP_CALL(570230, 0, qct::ad_golem_rockstorm);
}

// ad/ad_mon_golem.qc:410
void ad_golem_magic22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic22, 2);
	// void() ad_golem_magic22 = [ $magic22, ad_golem_magic23 ] {ad_golem_magtime();};
	QCPP_STATE(200.0f, G->ad_golem_magic23);
	QCPP_CALL(570233, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:411
void ad_golem_magic23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic23, 2);
	// void() ad_golem_magic23 = [ $magic23, ad_golem_magic24 ] {ad_golem_magtime();};
	QCPP_STATE(201.0f, G->ad_golem_magic24);
	QCPP_CALL(570236, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:412
void ad_golem_magic24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magic24, 2);
	// void() ad_golem_magic24 = [ $magic24, ad_golem_run1 ] {ad_golem_magtime();};
	QCPP_STATE(202.0f, G->ad_golem_run1);
	QCPP_CALL(570239, 0, qct::ad_golem_magtime);
}

// ad/ad_mon_golem.qc:418
void ad_golem_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painA1, 2);
	// void()  ad_golem_painA1 =[ $birth8, ad_golem_painA2 ] {};
	QCPP_STATE(42.0f, G->ad_golem_painA2);
}

// ad/ad_mon_golem.qc:419
void ad_golem_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painA2, 2);
	// void()  ad_golem_painA2 =[ $birth10, ad_golem_painA3 ] {};
	QCPP_STATE(44.0f, G->ad_golem_painA3);
}

// ad/ad_mon_golem.qc:420
void ad_golem_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painA3, 2);
	// void()  ad_golem_painA3 =[ $birth12, ad_golem_painA4 ] {};
	QCPP_STATE(46.0f, G->ad_golem_painA4);
}

// ad/ad_mon_golem.qc:421
void ad_golem_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painA4, 2);
	// void()  ad_golem_painA4 =[ $birth14, ad_golem_painA5 ] {};
	QCPP_STATE(48.0f, G->ad_golem_painA5);
}

// ad/ad_mon_golem.qc:422
void ad_golem_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painA5, 2);
	// void()  ad_golem_painA5 =[ $birth16, ad_golem_run1 ] {};
	QCPP_STATE(50.0f, G->ad_golem_run1);
}

// ad/ad_mon_golem.qc:425
void ad_golem_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB1, 2);
	// void()  ad_golem_painB1 =[ $birth8, ad_golem_painB2 ] {};
	QCPP_STATE(42.0f, G->ad_golem_painB2);
}

// ad/ad_mon_golem.qc:426
void ad_golem_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB2, 2);
	// void()  ad_golem_painB2 =[ $birth9, ad_golem_painB3 ] {};
	QCPP_STATE(43.0f, G->ad_golem_painB3);
}

// ad/ad_mon_golem.qc:427
void ad_golem_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB3, 2);
	// void()  ad_golem_painB3 =[ $birth10, ad_golem_painB4 ] {};
	QCPP_STATE(44.0f, G->ad_golem_painB4);
}

// ad/ad_mon_golem.qc:428
void ad_golem_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB4, 2);
	// void()  ad_golem_painB4 =[ $birth11, ad_golem_painB5 ] {};
	QCPP_STATE(45.0f, G->ad_golem_painB5);
}

// ad/ad_mon_golem.qc:429
void ad_golem_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB5, 2);
	// void()  ad_golem_painB5 =[ $birth12, ad_golem_painB6 ] {};
	QCPP_STATE(46.0f, G->ad_golem_painB6);
}

// ad/ad_mon_golem.qc:430
void ad_golem_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB6, 2);
	// void()  ad_golem_painB6 =[ $birth13, ad_golem_painB7 ] {};
	QCPP_STATE(47.0f, G->ad_golem_painB7);
}

// ad/ad_mon_golem.qc:431
void ad_golem_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB7, 2);
	// void()  ad_golem_painB7 =[ $birth14, ad_golem_painB8 ] {};
	QCPP_STATE(48.0f, G->ad_golem_painB8);
}

// ad/ad_mon_golem.qc:432
void ad_golem_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB8, 2);
	// void()  ad_golem_painB8 =[ $birth15, ad_golem_painB9 ] {};
	QCPP_STATE(49.0f, G->ad_golem_painB9);
}

// ad/ad_mon_golem.qc:433
void ad_golem_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_painB9, 2);
	// void()  ad_golem_painB9 =[ $birth16, ad_golem_run1 ] {};
	QCPP_STATE(50.0f, G->ad_golem_run1);
}

// ad/ad_mon_golem.qc:437
void ad_golem_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.4) ad_golem_painB1(); // Long
			if (self->lip < 0.400000006f)
			{
				qc::ad_golem_painB1();
				// else ad_golem_painA1();    // Short
				goto s570310;
			}
			qc::ad_golem_painA1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 0.9;
			self.set (&qfields::ad_pain_finished, G->time + 0.899999976f);
			// ad_golem_painB1 ();
			qc::ad_golem_painB1();
		}
		// };
	}
s570310:
}

// ad/ad_mon_golem.qc:459
void ad_golem_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death1, 2);
	// void() ad_golem_death1 = [ $death1, ad_golem_death2 ] {};
	QCPP_STATE(157.0f, G->ad_golem_death2);
}

// ad/ad_mon_golem.qc:460
void ad_golem_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death2, 2);
	// void() ad_golem_death2 = [ $death2, ad_golem_death3 ] {};
	QCPP_STATE(158.0f, G->ad_golem_death3);
}

// ad/ad_mon_golem.qc:461
void ad_golem_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death3, 3);
	const Ent self = game::self ();
	// void() ad_golem_death3 = [ $death3, ad_golem_death4 ] {ad_ai_forward(1);self.solid = ad_SOLID_NOT;};
	QCPP_STATE(159.0f, G->ad_golem_death4);
	qc::ad_ai_forward(1.0f);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_golem.qc:462
void ad_golem_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death4, 3);
	// void() ad_golem_death4 = [ $death4, ad_golem_death5 ] {ad_ai_forward(3);};
	QCPP_STATE(160.0f, G->ad_golem_death5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570323, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:463
void ad_golem_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death5, 3);
	// void() ad_golem_death5 = [ $death5, ad_golem_death6 ] {ad_ai_forward(3);};
	QCPP_STATE(161.0f, G->ad_golem_death6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570327, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:464
void ad_golem_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death6, 3);
	// void() ad_golem_death6 = [ $death6, ad_golem_death7 ] {ad_ai_forward(6);};
	QCPP_STATE(162.0f, G->ad_golem_death7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570331, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:465
void ad_golem_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death7, 3);
	// void() ad_golem_death7 = [ $death7, ad_golem_death8 ] {ad_ai_forward(8);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(163.0f, G->ad_golem_death8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(570335, 1, qct::ad_ai_forward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570337, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:466
void ad_golem_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death8, 3);
	// void() ad_golem_death8 = [ $death8, ad_golem_death9 ] {ad_ai_forward(6);};
	QCPP_STATE(164.0f, G->ad_golem_death9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570341, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:467
void ad_golem_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death9, 2);
	// void() ad_golem_death9 = [ $death9, ad_golem_death10] {};
	QCPP_STATE(165.0f, G->ad_golem_death10);
}

// ad/ad_mon_golem.qc:468
void ad_golem_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death10, 2);
	// void() ad_golem_death10 = [ $death10, ad_golem_death11] {};
	QCPP_STATE(166.0f, G->ad_golem_death11);
}

// ad/ad_mon_golem.qc:469
void ad_golem_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death11, 2);
	// void() ad_golem_death11 = [ $death11, ad_golem_death12] {};
	QCPP_STATE(167.0f, G->ad_golem_death12);
}

// ad/ad_mon_golem.qc:470
void ad_golem_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death12, 2);
	// void() ad_golem_death12 = [ $death12, ad_golem_death13] {};
	QCPP_STATE(168.0f, G->ad_golem_death13);
}

// ad/ad_mon_golem.qc:471
void ad_golem_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death13, 2);
	// void() ad_golem_death13 = [ $death13, ad_golem_death14] {};
	QCPP_STATE(169.0f, G->ad_golem_death14);
}

// ad/ad_mon_golem.qc:472
void ad_golem_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death14, 2);
	// void() ad_golem_death14 = [ $death14, ad_golem_death15] {};
	QCPP_STATE(170.0f, G->ad_golem_death15);
}

// ad/ad_mon_golem.qc:473
void ad_golem_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death15, 3);
	// void() ad_golem_death15 = [ $death15, ad_golem_death16] {ad_ai_forward(2);};
	QCPP_STATE(171.0f, G->ad_golem_death16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570357, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:474
void ad_golem_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death16, 3);
	// void() ad_golem_death16 = [ $death16, ad_golem_death17] {ad_ai_forward(2);};
	QCPP_STATE(172.0f, G->ad_golem_death17);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570361, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:475
void ad_golem_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death17, 3);
	// void() ad_golem_death17 = [ $death17, ad_golem_death18] {ad_ai_forward(2);};
	QCPP_STATE(173.0f, G->ad_golem_death18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570365, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:476
void ad_golem_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death18, 3);
	// void() ad_golem_death18 = [ $death18, ad_golem_death19] {ad_ai_forward(2);};
	QCPP_STATE(174.0f, G->ad_golem_death19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570369, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:477
void ad_golem_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death19, 3);
	// void() ad_golem_death19 = [ $death19, ad_golem_death20] {ad_ai_forward(2);};
	QCPP_STATE(175.0f, G->ad_golem_death20);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570373, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:478
void ad_golem_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death20, 3);
	// void() ad_golem_death20 = [ $death20, ad_golem_death21] {ad_ai_forward(2);};
	QCPP_STATE(176.0f, G->ad_golem_death21);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570377, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:479
void ad_golem_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death21, 3);
	// void() ad_golem_death21 = [ $death21, ad_golem_death22] {ad_ai_forward(2);ad_monster_death_postcheck();};
	QCPP_STATE(177.0f, G->ad_golem_death22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570381, 1, qct::ad_ai_forward);
	QCPP_CALL(570382, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_golem.qc:480
void ad_golem_death22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_death22, 2);
	// void() ad_golem_death22 = [ $death22, ad_golem_death22] {ad_monster_deadbody_check();};
	QCPP_STATE(178.0f, G->ad_golem_death22);
	QCPP_CALL(570385, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_golem.qc:484
void ad_golem_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 300.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "golem/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69206, "golem/death.wav"), 1.0f, G->TRUE_);
		// ad_golem_death1 ();
		qc::ad_golem_death1();
	}
	// };
}

// ad/ad_mon_golem.qc:503
void ad_golem_birth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_birth, 1);
	const Ent self = game::self ();
	float t0;
	// if (random() < 0.8) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random() < 0.800000012f;
	if (QI(t0))
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 50.0f, 250.0f);
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_mon_golem.qc:510
void ad_golem_wakefinished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wakefinished, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & ad_MON_STATUE)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_STATUE;
		self.set (&qfields::spawnflags, self->spawnflags - G->VR_ATT_DAGGER_);
	}
	// self.ad_spawnstatue = ad_FALSE;  // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// self.ad_th_stand = ad_golem_stand1; // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_golem_stand1);
	// self.ad_th_walk = ad_golem_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_golem_walk1);
	// self.ad_th_run = ad_golem_run1;  // Running
	self.set (&qfields::ad_th_run, G->ad_golem_run1);
	// self.ad_th_melee = ad_golem_melee; // Fist attack
	self.set (&qfields::ad_th_melee, G->ad_golem_melee);
	// if (!(self.spawnflags & ad_MON_GOLEM_MELEEONLY))
	if (!QI((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		// self.ad_th_missile = ad_golem_magic1;
		self.set (&qfields::ad_th_missile, G->ad_golem_magic1);
	}
	// self.ad_th_slide = ad_golem_stomp1; // Floor stomp
	self.set (&qfields::ad_th_slide, G->ad_golem_stomp1);
	// self.ad_th_pain = ad_golem_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_golem_pain);
	// self.ad_th_die = ad_golem_die;  // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_golem_die);
	// self.takedamage = ad_DAMAGE_AIM; // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// ad_monster_targets();    // Check for targets
	qc::ad_monster_targets();
	// ad_golem_birth();     // more rubble
	qc::ad_golem_birth();
	// };
}

// ad/ad_mon_golem.qc:532
void ad_golem_wake1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake1, 2);
	// void() ad_golem_wake1 =[ $birth1, ad_golem_wake2 ] {ad_golem_birth();
	QCPP_STATE(35.0f, G->ad_golem_wake2);
	QCPP_CALL(570460, 0, qct::ad_golem_birth);
	// sound (self, ad_CHAN_BODY, "golem/wakestatue.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69207, "golem/wakestatue.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(570466, 5, qct::sound);
}

// ad/ad_mon_golem.qc:534
void ad_golem_wake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake2, 2);
	// void() ad_golem_wake2 =[ $birth2, ad_golem_wake3 ] {ad_golem_birth();ad_ai_forward(2);};
	QCPP_STATE(36.0f, G->ad_golem_wake3);
	QCPP_CALL(570469, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570471, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:535
void ad_golem_wake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake3, 2);
	// void() ad_golem_wake3 =[ $birth3, ad_golem_wake4 ] {ad_golem_birth();ad_ai_forward(3);};
	QCPP_STATE(37.0f, G->ad_golem_wake4);
	QCPP_CALL(570474, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570476, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:536
void ad_golem_wake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake4, 2);
	// void() ad_golem_wake4 =[ $birth4, ad_golem_wake5 ] {ad_golem_birth();ad_ai_forward(4);};
	QCPP_STATE(38.0f, G->ad_golem_wake5);
	QCPP_CALL(570479, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570481, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:537
void ad_golem_wake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake5, 2);
	// void() ad_golem_wake5 =[ $birth5, ad_golem_wake6 ] {ad_golem_birth();ad_ai_forward(3);};
	QCPP_STATE(39.0f, G->ad_golem_wake6);
	QCPP_CALL(570484, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570486, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:538
void ad_golem_wake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake6, 2);
	// void() ad_golem_wake6 =[ $birth6, ad_golem_wake7 ] {ad_golem_birth();ad_ai_forward(3);};
	QCPP_STATE(40.0f, G->ad_golem_wake7);
	QCPP_CALL(570489, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570491, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:539
void ad_golem_wake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake7, 2);
	// void() ad_golem_wake7 =[ $birth7, ad_golem_wake8 ] {ad_golem_birth();ad_ai_forward(1);};
	QCPP_STATE(41.0f, G->ad_golem_wake8);
	QCPP_CALL(570494, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(570496, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:540
void ad_golem_wake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake8, 2);
	// void() ad_golem_wake8 =[ $birth8, ad_golem_wake9 ] {ad_golem_birth();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(42.0f, G->ad_golem_wake9);
	QCPP_CALL(570499, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570501, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:541
void ad_golem_wake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake9, 2);
	// void() ad_golem_wake9 =[ $birth9, ad_golem_wake10 ] {ad_golem_birth();};
	QCPP_STATE(43.0f, G->ad_golem_wake10);
	QCPP_CALL(570504, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:542
void ad_golem_wake10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake10, 2);
	// void() ad_golem_wake10 =[ $birth10, ad_golem_wake11 ] {ad_golem_birth();};
	QCPP_STATE(44.0f, G->ad_golem_wake11);
	QCPP_CALL(570507, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:543
void ad_golem_wake11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake11, 2);
	// void() ad_golem_wake11 =[ $birth11, ad_golem_wake12 ] {ad_golem_birth();ad_monster_idle_sound();};
	QCPP_STATE(45.0f, G->ad_golem_wake12);
	QCPP_CALL(570510, 0, qct::ad_golem_birth);
	QCPP_CALL(570511, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_golem.qc:544
void ad_golem_wake12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake12, 2);
	// void() ad_golem_wake12 =[ $birth12, ad_golem_wake13 ] {ad_golem_birth();};
	QCPP_STATE(46.0f, G->ad_golem_wake13);
	QCPP_CALL(570514, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:545
void ad_golem_wake13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake13, 2);
	// void() ad_golem_wake13 =[ $birth13, ad_golem_wake14 ] {ad_golem_birth();};
	QCPP_STATE(47.0f, G->ad_golem_wake14);
	QCPP_CALL(570517, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:546
void ad_golem_wake14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake14, 2);
	// void() ad_golem_wake14 =[ $birth14, ad_golem_wake15 ] {ad_golem_birth();};
	QCPP_STATE(48.0f, G->ad_golem_wake15);
	QCPP_CALL(570520, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:547
void ad_golem_wake15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake15, 2);
	// void() ad_golem_wake15 =[ $birth15, ad_golem_wake16 ] {ad_golem_birth();};
	QCPP_STATE(49.0f, G->ad_golem_wake16);
	QCPP_CALL(570523, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:548
void ad_golem_wake16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wake16, 2);
	// void() ad_golem_wake16 =[ $birth16, ad_golem_tranB1 ] {ad_golem_birth();};
	QCPP_STATE(50.0f, G->ad_golem_tranB1);
	QCPP_CALL(570526, 0, qct::ad_golem_birth);
}

// ad/ad_mon_golem.qc:550
void ad_golem_tranB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB1, 2);
	// void() ad_golem_tranB1 = [ $tranB1, ad_golem_tranB2 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(22.0f, G->ad_golem_tranB2);
	QCPP_CALL(570529, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570531, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:551
void ad_golem_tranB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB2, 2);
	// void() ad_golem_tranB2 = [ $tranB2, ad_golem_tranB3 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(23.0f, G->ad_golem_tranB3);
	QCPP_CALL(570534, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570536, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:552
void ad_golem_tranB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB3, 2);
	// void() ad_golem_tranB3 = [ $tranB3, ad_golem_tranB4 ] {ad_golem_birth();ad_ai_forward(5);ad_monster_idle_sound();};
	QCPP_STATE(24.0f, G->ad_golem_tranB4);
	QCPP_CALL(570539, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570541, 1, qct::ad_ai_forward);
	QCPP_CALL(570542, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_golem.qc:553
void ad_golem_tranB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB4, 2);
	// void() ad_golem_tranB4 = [ $tranB4, ad_golem_tranB5 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(25.0f, G->ad_golem_tranB5);
	QCPP_CALL(570545, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570547, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:554
void ad_golem_tranB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB5, 2);
	// void() ad_golem_tranB5 = [ $tranB5, ad_golem_tranB6 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(26.0f, G->ad_golem_tranB6);
	QCPP_CALL(570550, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570552, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:555
void ad_golem_tranB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB6, 2);
	// void() ad_golem_tranB6 = [ $tranB6, ad_golem_tranB7 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(27.0f, G->ad_golem_tranB7);
	QCPP_CALL(570555, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570557, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:556
void ad_golem_tranB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB7, 2);
	// void() ad_golem_tranB7 = [ $tranB7, ad_golem_tranB8 ] {ad_golem_birth();ad_ai_forward(5);ad_monster_idle_sound();};
	QCPP_STATE(28.0f, G->ad_golem_tranB8);
	QCPP_CALL(570560, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570562, 1, qct::ad_ai_forward);
	QCPP_CALL(570563, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_golem.qc:557
void ad_golem_tranB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB8, 2);
	// void() ad_golem_tranB8 = [ $tranB8, ad_golem_tranB9 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(29.0f, G->ad_golem_tranB9);
	QCPP_CALL(570566, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570568, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:558
void ad_golem_tranB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB9, 2);
	// void() ad_golem_tranB9 = [ $tranB9, ad_golem_tranB10 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(30.0f, G->ad_golem_tranB10);
	QCPP_CALL(570571, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570573, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:559
void ad_golem_tranB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB10, 2);
	// void() ad_golem_tranB10 = [ $tranB10, ad_golem_tranB11 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(31.0f, G->ad_golem_tranB11);
	QCPP_CALL(570576, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570578, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:560
void ad_golem_tranB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB11, 2);
	// void() ad_golem_tranB11 = [ $tranB11, ad_golem_tranB12 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(32.0f, G->ad_golem_tranB12);
	QCPP_CALL(570581, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570583, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:561
void ad_golem_tranB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB12, 2);
	// void() ad_golem_tranB12 = [ $tranB12, ad_golem_tranB13 ] {ad_golem_birth();ad_ai_forward(5);};
	QCPP_STATE(33.0f, G->ad_golem_tranB13);
	QCPP_CALL(570586, 0, qct::ad_golem_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(570588, 1, qct::ad_ai_forward);
}

// ad/ad_mon_golem.qc:562
void ad_golem_tranB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_tranB13, 2);
	// void() ad_golem_tranB13 = [ $tranB13, ad_golem_run14 ] {ad_golem_wakefinished(); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(34.0f, G->ad_golem_run14);
	QCPP_CALL(570591, 0, qct::ad_golem_wakefinished);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570593, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_golem.qc:566
void ad_golem_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wakeup, 3);
	const Ent self = game::self ();
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// self.skin = 0; // Glowing eyes!
	self.set (&qfields::skin, 0.0f);
	// ad_golem_wake1();
	qc::ad_golem_wake1();
	// };
}

// ad/ad_mon_golem.qc:579
void ad_golem_statue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_statue, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_targ_angle, ad_new_frame, t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// if (random() < ad_MON_IDLE_SOUND && self.pos1_z > 1) {
	F(OFS_RETURN) = qbi::random();
	t0 = F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_;
	if (QI(t0))
	{
		t1 = self->pos1.z > 1.0f;
	}
	if (t0 && t1)
	{
		// ad_new_frame = ad_TRUE;
		ad_new_frame = G->TRUE_;
		// self.ad_oldenemy = checkclient();
		QBUILTIN(qb::checkclient);
		self.set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
		// if (self.ad_oldenemy.flags & ad_FL_CLIENT) {
		if ((float)((int)E(self->ad_oldenemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_targ_angle  = ad_viewangle(self.origin, self.ad_oldenemy.origin, 0, ad_TRUE, self.ad_oldenemy.v_angle_y);
			ad_targ_angle = qc::ad_viewangle(self->origin, E(self->ad_oldenemy)->origin, 0.0f, G->TRUE_, E(self->ad_oldenemy)->v_angle.y);
			// if (ad_targ_angle < 135 || ad_targ_angle > 225) ad_new_frame = ad_FALSE;
			if ((ad_targ_angle < 135.0f) || (ad_targ_angle > 225.0f))
			{
				ad_new_frame = G->cVR_OffHand;
			}
			// self.lip = self.pos1_x + rint(random()*self.pos1_z);
		}
		t0 = self->pos1.x;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + qbi::rint(F(OFS_RETURN) * self->pos1.z);
		self.set (&qfields::lip, t0);
		// if (ad_new_frame) {
		if (ad_new_frame != 0.0f)
		{
			// sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_sound.bits ()), 1.0f, G->TRUE_);
			// self.frame = self.lip;
			self.set (&qfields::frame, self->lip);
		}
		// self.think = ad_golem_statue;
	}
	self.set (&qfields::think, G->ad_golem_statue);
	// self.nextthink = time + 5 + random()*5;
	t0 = G->time + 5.0f;
	t1 = qbi::random() * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_mon_golem.qc:607
void ad_monster_golem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_golem, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_golem.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69208, "progs/mon_golem.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGSHOCK);
	// precache_model (ad_MODEL_PROJ_GROCK1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK1);
	// precache_model (ad_MODEL_PROJ_GROCK2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK2);
	// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
	self.set (&qfields::ad_gibtype, G->TRUE_);
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "golem/idle1a.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69209, "golem/idle1a.wav")));
	// self.ad_idle_sound2 = "golem/idle1b.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69210, "golem/idle1b.wav")));
	// self.ad_idle_soundcom = "golem/idle2a.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69211, "golem/idle2a.wav")));
	// self.ad_idle_soundcom2 = "golem/idle2b.wav";
	self.set (&qfields::ad_idle_soundcom2, game::Str (QSTR(69212, "golem/idle2b.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound (self.ad_idle_soundcom2);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom2.bits ());
	// precache_sound ("golem/wakestatue.wav");
	QBUILTIN(qb::precache_sound, QSTR(69207, "golem/wakestatue.wav"));
	// precache_sound ("golem/melee_swipe.wav");
	QBUILTIN(qb::precache_sound, QSTR(69201, "golem/melee_swipe.wav"));
	// precache_sound ("golem/melee_punch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69203, "golem/melee_punch.wav"));
	// precache_sound ("golem/melee_pound.wav");
	QBUILTIN(qb::precache_sound, QSTR(69202, "golem/melee_pound.wav"));
	// precache_sound ("golem/groundslam.wav");
	QBUILTIN(qb::precache_sound, QSTR(69204, "golem/groundslam.wav"));
	// precache_sound ("golem/rockstorm.wav");
	QBUILTIN(qb::precache_sound, QSTR(69205, "golem/rockstorm.wav"));
	// precache_sound (ad_SOUND_IMP_ROCK1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK1);
	// precache_sound (ad_SOUND_IMP_ROCK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK2);
	// precache_sound (ad_SOUND_IMP_ROCK3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK3);
	// precache_sound (ad_SOUND_IMP_ROCK4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK4);
	// self.ad_pain_sound = "golem/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69213, "golem/pain1.wav")));
	// self.ad_pain_sound2 = "golem/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69214, "golem/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// precache_sound ("golem/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69206, "golem/death.wav"));
	// self.ad_sight_sound = "golem/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69215, "golem/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GOLEM;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->MG3_BASE_HEALTH_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -60;   // Same as shambler
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;   // Demon level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;   // Does not repeat pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_infightextra = 3;   // Triple damage to other monsters
	self.set (&qfields::ad_infightextra, 3.0f);
	// self.ad_steptype = ad_FS_TYPEGIANT; // Giant sound
	self.set (&qfields::ad_steptype, G->AID_PLASMA_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_bleedcolour = 16;   // Brown dust/dirt
	self.set (&qfields::ad_bleedcolour, 16.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEGOLEM;
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_attack_offset = '10 0 30';  // Rock storm
	self.set (&qfields::ad_attack_offset, glm::vec3(10.0f, 0.0f, 30.0f));
	// self.ad_poisonous = ad_FALSE;    // Stone is not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was crushed by a Golem\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69219, " was crushed by a Golem\n")));
	// self.ad_th_checkattack = ad_GolemCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_GolemCheckAttack);
	// self.ad_th_die = ad_golem_die;
	self.set (&qfields::ad_th_die, G->ad_golem_die);
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!self.pos1_x) {
		if (!QI(self->pos1.x))
		{
			// self.pos1_x = $magic1;  // Default pose (wakeup)
			QSETF(G->self, fld::pos1, 570809, 179.0f);
			// self.pos1_y = $magic24;
			QSETF(G->self, fld::pos1_y, 570811, 202.0f);
		}
		// if (self.frame > 0) {
		if (self->frame > 0.0f)
		{
			// self.pos1_x = self.pos1_y = self.frame;
			t0 = self->frame;
			QSETF(G->self, fld::pos1_y, 570817, t0);
			QSETF(G->self, fld::pos1, 570819, t0);
		}
		// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
		F(OFS_RETURN) = qbi::fabs(self->pos1.y - self->pos1.x);
		QSETF(G->self, fld::pos1_z, 570825, F(OFS_RETURN));
		// self.frame = self.pos1_x;  // Setup frame / pose
		self.set (&qfields::frame, self->pos1.x);
		// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		self.set (&qfields::ad_spawnstatue, G->TRUE_);
		// self.ad_th_stand = ad_golem_statue; // Stone idle sound
		self.set (&qfields::ad_th_stand, G->ad_golem_statue);
		// self.ad_think1 = ad_golem_wakeup;  // Wakeup statue angry at player
		self.set (&qfields::ad_think1, G->ad_golem_wakeup);
		// self.skin = 1;     // Statue skin (+grey, no eyes)
		self.set (&qfields::skin, 1.0f);
		// else {
		// self.ad_th_stand = ad_golem_stand1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_golem_stand1);
		// self.ad_th_walk = ad_golem_walk1;
		self.set (&qfields::ad_th_walk, G->ad_golem_walk1);
		// self.ad_th_run = ad_golem_run1;
		self.set (&qfields::ad_th_run, G->ad_golem_run1);
		// self.ad_th_melee = ad_golem_melee;
		self.set (&qfields::ad_th_melee, G->ad_golem_melee);
		// if (!(self.spawnflags & ad_MON_GOLEM_MELEEONLY))
		if (!QI((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// self.ad_th_missile = ad_golem_magic1;
			self.set (&qfields::ad_th_missile, G->ad_golem_magic1);
		}
		// self.ad_th_slide = ad_golem_stomp1;
		self.set (&qfields::ad_th_slide, G->ad_golem_stomp1);
		// self.ad_th_pain = ad_golem_pain;
		self.set (&qfields::ad_th_pain, G->ad_golem_pain);
		// self.ad_classtype = ad_CT_MONGOLEM;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONGOLEM);
	// self.ad_classgroup = ad_CG_STONE;
	self.set (&qfields::ad_classgroup, G->ad_CG_STONE);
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
void ad_golem_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand1 ();
	QCPP_DONEG();
}
void ad_golem_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand2 ();
	QCPP_DONEG();
}
void ad_golem_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand3 ();
	QCPP_DONEG();
}
void ad_golem_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand4 ();
	QCPP_DONEG();
}
void ad_golem_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand5 ();
	QCPP_DONEG();
}
void ad_golem_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand6 ();
	QCPP_DONEG();
}
void ad_golem_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand7 ();
	QCPP_DONEG();
}
void ad_golem_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand8 ();
	QCPP_DONEG();
}
void ad_golem_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand9 ();
	QCPP_DONEG();
}
void ad_golem_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand10 ();
	QCPP_DONEG();
}
void ad_golem_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand11 ();
	QCPP_DONEG();
}
void ad_golem_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand12 ();
	QCPP_DONEG();
}
void ad_golem_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand13 ();
	QCPP_DONEG();
}
void ad_golem_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand14 ();
	QCPP_DONEG();
}
void ad_golem_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand15 ();
	QCPP_DONEG();
}
void ad_golem_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand16 ();
	QCPP_DONEG();
}
void ad_golem_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand17 ();
	QCPP_DONEG();
}
void ad_golem_stand18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand18 ();
	QCPP_DONEG();
}
void ad_golem_stand19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand19 ();
	QCPP_DONEG();
}
void ad_golem_stand20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand20 ();
	QCPP_DONEG();
}
void ad_golem_stand21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stand21 ();
	QCPP_DONEG();
}
void ad_golem_ai_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_ai_walk ();
	QCPP_DONEG();
}
void ad_golem_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk1 ();
	QCPP_DONEG();
}
void ad_golem_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk2 ();
	QCPP_DONEG();
}
void ad_golem_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk3 ();
	QCPP_DONEG();
}
void ad_golem_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk4 ();
	QCPP_DONEG();
}
void ad_golem_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk5 ();
	QCPP_DONEG();
}
void ad_golem_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk6 ();
	QCPP_DONEG();
}
void ad_golem_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk7 ();
	QCPP_DONEG();
}
void ad_golem_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk8 ();
	QCPP_DONEG();
}
void ad_golem_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk9 ();
	QCPP_DONEG();
}
void ad_golem_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk10 ();
	QCPP_DONEG();
}
void ad_golem_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk11 ();
	QCPP_DONEG();
}
void ad_golem_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk12 ();
	QCPP_DONEG();
}
void ad_golem_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk13 ();
	QCPP_DONEG();
}
void ad_golem_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk14 ();
	QCPP_DONEG();
}
void ad_golem_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk15 ();
	QCPP_DONEG();
}
void ad_golem_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk16 ();
	QCPP_DONEG();
}
void ad_golem_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk17 ();
	QCPP_DONEG();
}
void ad_golem_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk18 ();
	QCPP_DONEG();
}
void ad_golem_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk19 ();
	QCPP_DONEG();
}
void ad_golem_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk20 ();
	QCPP_DONEG();
}
void ad_golem_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk21 ();
	QCPP_DONEG();
}
void ad_golem_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk22 ();
	QCPP_DONEG();
}
void ad_golem_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk23 ();
	QCPP_DONEG();
}
void ad_golem_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk24 ();
	QCPP_DONEG();
}
void ad_golem_walk25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk25 ();
	QCPP_DONEG();
}
void ad_golem_walk26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk26 ();
	QCPP_DONEG();
}
void ad_golem_walk27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk27 ();
	QCPP_DONEG();
}
void ad_golem_walk28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk28 ();
	QCPP_DONEG();
}
void ad_golem_walk29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk29 ();
	QCPP_DONEG();
}
void ad_golem_walk30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk30 ();
	QCPP_DONEG();
}
void ad_golem_walk31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk31 ();
	QCPP_DONEG();
}
void ad_golem_walk32 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk32 ();
	QCPP_DONEG();
}
void ad_golem_walk33 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk33 ();
	QCPP_DONEG();
}
void ad_golem_walk34 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_walk34 ();
	QCPP_DONEG();
}
void ad_golem_ai_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_ai_run ();
	QCPP_DONEG();
}
void ad_golem_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run1 ();
	QCPP_DONEG();
}
void ad_golem_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run2 ();
	QCPP_DONEG();
}
void ad_golem_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run3 ();
	QCPP_DONEG();
}
void ad_golem_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run4 ();
	QCPP_DONEG();
}
void ad_golem_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run5 ();
	QCPP_DONEG();
}
void ad_golem_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run6 ();
	QCPP_DONEG();
}
void ad_golem_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run7 ();
	QCPP_DONEG();
}
void ad_golem_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run8 ();
	QCPP_DONEG();
}
void ad_golem_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run9 ();
	QCPP_DONEG();
}
void ad_golem_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run10 ();
	QCPP_DONEG();
}
void ad_golem_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run11 ();
	QCPP_DONEG();
}
void ad_golem_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run12 ();
	QCPP_DONEG();
}
void ad_golem_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run13 ();
	QCPP_DONEG();
}
void ad_golem_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run14 ();
	QCPP_DONEG();
}
void ad_golem_run15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run15 ();
	QCPP_DONEG();
}
void ad_golem_run16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run16 ();
	QCPP_DONEG();
}
void ad_golem_run17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run17 ();
	QCPP_DONEG();
}
void ad_golem_run18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run18 ();
	QCPP_DONEG();
}
void ad_golem_run19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run19 ();
	QCPP_DONEG();
}
void ad_golem_run20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run20 ();
	QCPP_DONEG();
}
void ad_golem_run21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run21 ();
	QCPP_DONEG();
}
void ad_golem_run22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run22 ();
	QCPP_DONEG();
}
void ad_golem_run23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_run23 ();
	QCPP_DONEG();
}
void ad_golem_mcharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_mcharge (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_golem_punch1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch1 ();
	QCPP_DONEG();
}
void ad_golem_punch2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch2 ();
	QCPP_DONEG();
}
void ad_golem_punch3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch3 ();
	QCPP_DONEG();
}
void ad_golem_punch4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch4 ();
	QCPP_DONEG();
}
void ad_golem_punch5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch5 ();
	QCPP_DONEG();
}
void ad_golem_punch6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch6 ();
	QCPP_DONEG();
}
void ad_golem_punch7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch7 ();
	QCPP_DONEG();
}
void ad_golem_punch8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch8 ();
	QCPP_DONEG();
}
void ad_golem_punch9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch9 ();
	QCPP_DONEG();
}
void ad_golem_punch10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch10 ();
	QCPP_DONEG();
}
void ad_golem_punch11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch11 ();
	QCPP_DONEG();
}
void ad_golem_punch12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch12 ();
	QCPP_DONEG();
}
void ad_golem_punch13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch13 ();
	QCPP_DONEG();
}
void ad_golem_punch14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch14 ();
	QCPP_DONEG();
}
void ad_golem_punch15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch15 ();
	QCPP_DONEG();
}
void ad_golem_punch16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch16 ();
	QCPP_DONEG();
}
void ad_golem_punch17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch17 ();
	QCPP_DONEG();
}
void ad_golem_punch18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch18 ();
	QCPP_DONEG();
}
void ad_golem_punch19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch19 ();
	QCPP_DONEG();
}
void ad_golem_punch20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch20 ();
	QCPP_DONEG();
}
void ad_golem_punch21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch21 ();
	QCPP_DONEG();
}
void ad_golem_punch22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch22 ();
	QCPP_DONEG();
}
void ad_golem_punch23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch23 ();
	QCPP_DONEG();
}
void ad_golem_punch24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_punch24 ();
	QCPP_DONEG();
}
void ad_golem_pound1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound1 ();
	QCPP_DONEG();
}
void ad_golem_pound2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound2 ();
	QCPP_DONEG();
}
void ad_golem_pound3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound3 ();
	QCPP_DONEG();
}
void ad_golem_pound4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound4 ();
	QCPP_DONEG();
}
void ad_golem_pound5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound5 ();
	QCPP_DONEG();
}
void ad_golem_pound6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound6 ();
	QCPP_DONEG();
}
void ad_golem_pound7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound7 ();
	QCPP_DONEG();
}
void ad_golem_pound8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound8 ();
	QCPP_DONEG();
}
void ad_golem_pound9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound9 ();
	QCPP_DONEG();
}
void ad_golem_pound10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound10 ();
	QCPP_DONEG();
}
void ad_golem_pound11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound11 ();
	QCPP_DONEG();
}
void ad_golem_pound12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound12 ();
	QCPP_DONEG();
}
void ad_golem_pound13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound13 ();
	QCPP_DONEG();
}
void ad_golem_pound14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound14 ();
	QCPP_DONEG();
}
void ad_golem_pound15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound15 ();
	QCPP_DONEG();
}
void ad_golem_pound16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound16 ();
	QCPP_DONEG();
}
void ad_golem_pound17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound17 ();
	QCPP_DONEG();
}
void ad_golem_pound18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound18 ();
	QCPP_DONEG();
}
void ad_golem_pound19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound19 ();
	QCPP_DONEG();
}
void ad_golem_pound20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound20 ();
	QCPP_DONEG();
}
void ad_golem_pound21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound21 ();
	QCPP_DONEG();
}
void ad_golem_pound22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound22 ();
	QCPP_DONEG();
}
void ad_golem_pound23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound23 ();
	QCPP_DONEG();
}
void ad_golem_pound24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pound24 ();
	QCPP_DONEG();
}
void ad_golem_knock1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock1 ();
	QCPP_DONEG();
}
void ad_golem_knock2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock2 ();
	QCPP_DONEG();
}
void ad_golem_knock3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock3 ();
	QCPP_DONEG();
}
void ad_golem_knock4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock4 ();
	QCPP_DONEG();
}
void ad_golem_knock5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock5 ();
	QCPP_DONEG();
}
void ad_golem_knock6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock6 ();
	QCPP_DONEG();
}
void ad_golem_knock7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock7 ();
	QCPP_DONEG();
}
void ad_golem_knock8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock8 ();
	QCPP_DONEG();
}
void ad_golem_knock9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock9 ();
	QCPP_DONEG();
}
void ad_golem_knock10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock10 ();
	QCPP_DONEG();
}
void ad_golem_knock11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock11 ();
	QCPP_DONEG();
}
void ad_golem_knock12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock12 ();
	QCPP_DONEG();
}
void ad_golem_knock13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock13 ();
	QCPP_DONEG();
}
void ad_golem_knock14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock14 ();
	QCPP_DONEG();
}
void ad_golem_knock15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock15 ();
	QCPP_DONEG();
}
void ad_golem_knock16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock16 ();
	QCPP_DONEG();
}
void ad_golem_knock17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock17 ();
	QCPP_DONEG();
}
void ad_golem_knock18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock18 ();
	QCPP_DONEG();
}
void ad_golem_knock19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock19 ();
	QCPP_DONEG();
}
void ad_golem_knock20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock20 ();
	QCPP_DONEG();
}
void ad_golem_knock21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock21 ();
	QCPP_DONEG();
}
void ad_golem_knock22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock22 ();
	QCPP_DONEG();
}
void ad_golem_knock23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock23 ();
	QCPP_DONEG();
}
void ad_golem_knock24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_knock24 ();
	QCPP_DONEG();
}
void ad_golem_footstomp ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_footstomp ();
	QCPP_DONEG();
}
void ad_golem_stomp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp1 ();
	QCPP_DONEG();
}
void ad_golem_stomp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp2 ();
	QCPP_DONEG();
}
void ad_golem_stomp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp3 ();
	QCPP_DONEG();
}
void ad_golem_stomp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp4 ();
	QCPP_DONEG();
}
void ad_golem_stomp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp5 ();
	QCPP_DONEG();
}
void ad_golem_stomp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp6 ();
	QCPP_DONEG();
}
void ad_golem_stomp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp7 ();
	QCPP_DONEG();
}
void ad_golem_stomp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp8 ();
	QCPP_DONEG();
}
void ad_golem_stomp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp9 ();
	QCPP_DONEG();
}
void ad_golem_stomp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp10 ();
	QCPP_DONEG();
}
void ad_golem_stomp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp11 ();
	QCPP_DONEG();
}
void ad_golem_stomp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp12 ();
	QCPP_DONEG();
}
void ad_golem_stomp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp13 ();
	QCPP_DONEG();
}
void ad_golem_stomp14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp14 ();
	QCPP_DONEG();
}
void ad_golem_stomp15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp15 ();
	QCPP_DONEG();
}
void ad_golem_stomp16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp16 ();
	QCPP_DONEG();
}
void ad_golem_stomp17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp17 ();
	QCPP_DONEG();
}
void ad_golem_stomp18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp18 ();
	QCPP_DONEG();
}
void ad_golem_stomp19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp19 ();
	QCPP_DONEG();
}
void ad_golem_stomp20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp20 ();
	QCPP_DONEG();
}
void ad_golem_stomp21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp21 ();
	QCPP_DONEG();
}
void ad_golem_stomp22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp22 ();
	QCPP_DONEG();
}
void ad_golem_stomp23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp23 ();
	QCPP_DONEG();
}
void ad_golem_stomp24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_stomp24 ();
	QCPP_DONEG();
}
void ad_golem_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_melee ();
	QCPP_DONEG();
}
void ad_golem_rockstorm ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_rockstorm ();
	QCPP_DONEG();
}
void ad_golem_magtime ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magtime ();
	QCPP_DONEG();
}
void ad_golem_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic1 ();
	QCPP_DONEG();
}
void ad_golem_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic2 ();
	QCPP_DONEG();
}
void ad_golem_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic3 ();
	QCPP_DONEG();
}
void ad_golem_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic4 ();
	QCPP_DONEG();
}
void ad_golem_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic5 ();
	QCPP_DONEG();
}
void ad_golem_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic6 ();
	QCPP_DONEG();
}
void ad_golem_magic7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic7 ();
	QCPP_DONEG();
}
void ad_golem_magic8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic8 ();
	QCPP_DONEG();
}
void ad_golem_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic9 ();
	QCPP_DONEG();
}
void ad_golem_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic10 ();
	QCPP_DONEG();
}
void ad_golem_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic11 ();
	QCPP_DONEG();
}
void ad_golem_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic12 ();
	QCPP_DONEG();
}
void ad_golem_magic13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic13 ();
	QCPP_DONEG();
}
void ad_golem_magic14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic14 ();
	QCPP_DONEG();
}
void ad_golem_magic15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic15 ();
	QCPP_DONEG();
}
void ad_golem_magic16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic16 ();
	QCPP_DONEG();
}
void ad_golem_magic17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic17 ();
	QCPP_DONEG();
}
void ad_golem_magic18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic18 ();
	QCPP_DONEG();
}
void ad_golem_magic19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic19 ();
	QCPP_DONEG();
}
void ad_golem_magic20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic20 ();
	QCPP_DONEG();
}
void ad_golem_magic21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic21 ();
	QCPP_DONEG();
}
void ad_golem_magic22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic22 ();
	QCPP_DONEG();
}
void ad_golem_magic23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic23 ();
	QCPP_DONEG();
}
void ad_golem_magic24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_magic24 ();
	QCPP_DONEG();
}
void ad_golem_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painA1 ();
	QCPP_DONEG();
}
void ad_golem_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painA2 ();
	QCPP_DONEG();
}
void ad_golem_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painA3 ();
	QCPP_DONEG();
}
void ad_golem_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painA4 ();
	QCPP_DONEG();
}
void ad_golem_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painA5 ();
	QCPP_DONEG();
}
void ad_golem_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB1 ();
	QCPP_DONEG();
}
void ad_golem_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB2 ();
	QCPP_DONEG();
}
void ad_golem_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB3 ();
	QCPP_DONEG();
}
void ad_golem_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB4 ();
	QCPP_DONEG();
}
void ad_golem_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB5 ();
	QCPP_DONEG();
}
void ad_golem_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB6 ();
	QCPP_DONEG();
}
void ad_golem_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB7 ();
	QCPP_DONEG();
}
void ad_golem_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB8 ();
	QCPP_DONEG();
}
void ad_golem_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_painB9 ();
	QCPP_DONEG();
}
void ad_golem_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_golem_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death1 ();
	QCPP_DONEG();
}
void ad_golem_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death2 ();
	QCPP_DONEG();
}
void ad_golem_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death3 ();
	QCPP_DONEG();
}
void ad_golem_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death4 ();
	QCPP_DONEG();
}
void ad_golem_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death5 ();
	QCPP_DONEG();
}
void ad_golem_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death6 ();
	QCPP_DONEG();
}
void ad_golem_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death7 ();
	QCPP_DONEG();
}
void ad_golem_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death8 ();
	QCPP_DONEG();
}
void ad_golem_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death9 ();
	QCPP_DONEG();
}
void ad_golem_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death10 ();
	QCPP_DONEG();
}
void ad_golem_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death11 ();
	QCPP_DONEG();
}
void ad_golem_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death12 ();
	QCPP_DONEG();
}
void ad_golem_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death13 ();
	QCPP_DONEG();
}
void ad_golem_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death14 ();
	QCPP_DONEG();
}
void ad_golem_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death15 ();
	QCPP_DONEG();
}
void ad_golem_death16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death16 ();
	QCPP_DONEG();
}
void ad_golem_death17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death17 ();
	QCPP_DONEG();
}
void ad_golem_death18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death18 ();
	QCPP_DONEG();
}
void ad_golem_death19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death19 ();
	QCPP_DONEG();
}
void ad_golem_death20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death20 ();
	QCPP_DONEG();
}
void ad_golem_death21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death21 ();
	QCPP_DONEG();
}
void ad_golem_death22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_death22 ();
	QCPP_DONEG();
}
void ad_golem_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_die ();
	QCPP_DONEG();
}
void ad_golem_birth ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_birth ();
	QCPP_DONEG();
}
void ad_golem_wakefinished ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wakefinished ();
	QCPP_DONEG();
}
void ad_golem_wake1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake1 ();
	QCPP_DONEG();
}
void ad_golem_wake2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake2 ();
	QCPP_DONEG();
}
void ad_golem_wake3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake3 ();
	QCPP_DONEG();
}
void ad_golem_wake4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake4 ();
	QCPP_DONEG();
}
void ad_golem_wake5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake5 ();
	QCPP_DONEG();
}
void ad_golem_wake6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake6 ();
	QCPP_DONEG();
}
void ad_golem_wake7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake7 ();
	QCPP_DONEG();
}
void ad_golem_wake8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake8 ();
	QCPP_DONEG();
}
void ad_golem_wake9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake9 ();
	QCPP_DONEG();
}
void ad_golem_wake10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake10 ();
	QCPP_DONEG();
}
void ad_golem_wake11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake11 ();
	QCPP_DONEG();
}
void ad_golem_wake12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake12 ();
	QCPP_DONEG();
}
void ad_golem_wake13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake13 ();
	QCPP_DONEG();
}
void ad_golem_wake14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake14 ();
	QCPP_DONEG();
}
void ad_golem_wake15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake15 ();
	QCPP_DONEG();
}
void ad_golem_wake16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wake16 ();
	QCPP_DONEG();
}
void ad_golem_tranB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB1 ();
	QCPP_DONEG();
}
void ad_golem_tranB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB2 ();
	QCPP_DONEG();
}
void ad_golem_tranB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB3 ();
	QCPP_DONEG();
}
void ad_golem_tranB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB4 ();
	QCPP_DONEG();
}
void ad_golem_tranB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB5 ();
	QCPP_DONEG();
}
void ad_golem_tranB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB6 ();
	QCPP_DONEG();
}
void ad_golem_tranB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB7 ();
	QCPP_DONEG();
}
void ad_golem_tranB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB8 ();
	QCPP_DONEG();
}
void ad_golem_tranB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB9 ();
	QCPP_DONEG();
}
void ad_golem_tranB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB10 ();
	QCPP_DONEG();
}
void ad_golem_tranB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB11 ();
	QCPP_DONEG();
}
void ad_golem_tranB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB12 ();
	QCPP_DONEG();
}
void ad_golem_tranB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_tranB13 ();
	QCPP_DONEG();
}
void ad_golem_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_wakeup ();
	QCPP_DONEG();
}
void ad_golem_statue ()
{
	float *const qg = qcvm->globals;
	qc::ad_golem_statue ();
	QCPP_DONEG();
}
void ad_monster_golem ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_golem ();
	QCPP_DONEG();
}
} // namespace qct
