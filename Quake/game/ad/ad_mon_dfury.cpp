// ad_mon_dfury.cpp -- the game code of QuakeC's ad/ad_mon_dfury.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dfury.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dfury.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dfury_standB1 = 13621;
constexpr int ad_dfury_standB2 = 13622;
constexpr int ad_dfury_standB3 = 13623;
constexpr int ad_dfury_standB4 = 13624;
constexpr int ad_dfury_standB5 = 13625;
constexpr int ad_dfury_standB6 = 13626;
constexpr int ad_dfury_standB7 = 13627;
constexpr int ad_dfury_standB8 = 13628;
constexpr int ad_dfury_standB9 = 13629;
constexpr int ad_dfury_standB10 = 13630;
constexpr int ad_dfury_standB11 = 13631;
constexpr int ad_dfury_standB12 = 13632;
constexpr int ad_dfury_standC1 = 13633;
constexpr int ad_dfury_standC2 = 13634;
constexpr int ad_dfury_standC3 = 13635;
constexpr int ad_dfury_standC4 = 13636;
constexpr int ad_dfury_standC5 = 13637;
constexpr int ad_dfury_standC6 = 13638;
constexpr int ad_dfury_standC7 = 13639;
constexpr int ad_dfury_standC8 = 13640;
constexpr int ad_dfury_standC9 = 13641;
constexpr int ad_dfury_standC10 = 13642;
constexpr int ad_dfury_standC11 = 13643;
constexpr int ad_dfury_standC12 = 13644;
constexpr int ad_dfury_standC13 = 13645;
constexpr int ad_dfury_standC14 = 13646;
constexpr int ad_dfury_standC15 = 13647;
constexpr int ad_dfury_standC16 = 13648;
constexpr int ad_dfury_standC17 = 13649;
constexpr int ad_dfury_standC18 = 13650;
constexpr int ad_dfury_standC19 = 13651;
constexpr int ad_dfury_standC20 = 13652;
constexpr int ad_dfury_standRL1 = 13653;
constexpr int ad_dfury_standRL2 = 13654;
constexpr int ad_dfury_standRL3 = 13655;
constexpr int ad_dfury_standRL4 = 13656;
constexpr int ad_dfury_standRL5 = 13657;
constexpr int ad_dfury_standRL6 = 13658;
constexpr int ad_dfury_standRL7 = 13659;
constexpr int ad_dfury_standR1 = 13660;
constexpr int ad_dfury_standR2 = 13661;
constexpr int ad_dfury_standR3 = 13662;
constexpr int ad_dfury_standR4 = 13663;
constexpr int ad_dfury_standR5 = 13664;
constexpr int ad_dfury_standR6 = 13665;
constexpr int ad_dfury_standR7 = 13666;
constexpr int ad_dfury_standR8 = 13667;
constexpr int ad_dfury_standR9 = 13668;
constexpr int ad_dfury_standR10 = 13669;
constexpr int ad_dfury_standR11 = 13670;
constexpr int ad_dfury_standR12 = 13671;
constexpr int ad_dfury_standLR1 = 13672;
constexpr int ad_dfury_standLR2 = 13673;
constexpr int ad_dfury_standLR3 = 13674;
constexpr int ad_dfury_standLR4 = 13675;
constexpr int ad_dfury_standLR5 = 13676;
constexpr int ad_dfury_standLR6 = 13677;
constexpr int ad_dfury_standLR7 = 13678;
constexpr int ad_dfury_standL1 = 13679;
constexpr int ad_dfury_standL2 = 13680;
constexpr int ad_dfury_standL3 = 13681;
constexpr int ad_dfury_standL4 = 13682;
constexpr int ad_dfury_standL5 = 13683;
constexpr int ad_dfury_standL6 = 13684;
constexpr int ad_dfury_standL7 = 13685;
constexpr int ad_dfury_standL8 = 13686;
constexpr int ad_dfury_standL9 = 13687;
constexpr int ad_dfury_standL10 = 13688;
constexpr int ad_dfury_standL11 = 13689;
constexpr int ad_dfury_standL12 = 13690;
constexpr int ad_dfury_walk1 = 13691;
constexpr int ad_dfury_walk2 = 13692;
constexpr int ad_dfury_walk3 = 13693;
constexpr int ad_dfury_walk4 = 13694;
constexpr int ad_dfury_walk5 = 13695;
constexpr int ad_dfury_walk6 = 13696;
constexpr int ad_dfury_walk7 = 13697;
constexpr int ad_dfury_walk8 = 13698;
constexpr int ad_dfury_walk9 = 13699;
constexpr int ad_dfury_walk10 = 13700;
constexpr int ad_dfury_walk11 = 13701;
constexpr int ad_dfury_walk12 = 13702;
constexpr int ad_dfury_walk13 = 13703;
constexpr int ad_dfury_walk14 = 13704;
constexpr int ad_dfury_run1 = 13705;
constexpr int ad_dfury_run2 = 13706;
constexpr int ad_dfury_run3 = 13707;
constexpr int ad_dfury_run4 = 13708;
constexpr int ad_dfury_run5 = 13709;
constexpr int ad_dfury_run6 = 13710;
constexpr int ad_dfury_slice1 = 13711;
constexpr int ad_dfury_slice2 = 13712;
constexpr int ad_dfury_slice3 = 13713;
constexpr int ad_dfury_slice4 = 13714;
constexpr int ad_dfury_slice5 = 13715;
constexpr int ad_dfury_slice6 = 13716;
constexpr int ad_dfury_slice7 = 13717;
constexpr int ad_dfury_slice8 = 13718;
constexpr int ad_dfury_slice9 = 13719;
constexpr int ad_dfury_slice10 = 13720;
constexpr int ad_dfury_slice11 = 13721;
constexpr int ad_dfury_smash1 = 13722;
constexpr int ad_dfury_smash2 = 13723;
constexpr int ad_dfury_smash3 = 13724;
constexpr int ad_dfury_smash4 = 13725;
constexpr int ad_dfury_smash5 = 13726;
constexpr int ad_dfury_smash6 = 13727;
constexpr int ad_dfury_smash7 = 13728;
constexpr int ad_dfury_smash8 = 13729;
constexpr int ad_dfury_smash9 = 13730;
constexpr int ad_dfury_smash10 = 13731;
constexpr int ad_dfury_smash11 = 13732;
constexpr int ad_dfury_rswing1 = 13733;
constexpr int ad_dfury_rswing3 = 13734;
constexpr int ad_dfury_rswing4 = 13735;
constexpr int ad_dfury_rswing5 = 13736;
constexpr int ad_dfury_rswing6 = 13737;
constexpr int ad_dfury_rswing7 = 13738;
constexpr int ad_dfury_rswing8 = 13739;
constexpr int ad_dfury_lswing1 = 13740;
constexpr int ad_dfury_lswing3 = 13741;
constexpr int ad_dfury_lswing4 = 13742;
constexpr int ad_dfury_lswing5 = 13743;
constexpr int ad_dfury_lswing6 = 13744;
constexpr int ad_dfury_lswing7 = 13745;
constexpr int ad_dfury_lswing8 = 13746;
constexpr int ad_dfury_JumpTouch = 13747;
constexpr int ad_dfury_lunge1 = 13748;
constexpr int ad_dfury_lunge2 = 13749;
constexpr int ad_dfury_lunge3 = 13750;
constexpr int ad_dfury_lunge4 = 13751;
constexpr int ad_dfury_lunge5 = 13752;
constexpr int ad_dfury_lunge6 = 13753;
constexpr int ad_dfury_lunge7 = 13754;
constexpr int ad_dfury_lunge8 = 13755;
constexpr int ad_dfury_lunge9 = 13756;
constexpr int ad_dfury_lunge10 = 13757;
constexpr int ad_dfury_lunge11 = 13758;
constexpr int ad_dfury_lunge12 = 13759;
constexpr int ad_dfury_lunge13 = 13760;
constexpr int ad_dfury_lunge14 = 13761;
constexpr int ad_dfury_lunge15 = 13762;
constexpr int ad_dfury_watk1 = 13763;
constexpr int ad_dfury_watk3 = 13764;
constexpr int ad_dfury_watk4 = 13765;
constexpr int ad_dfury_watk5 = 13766;
constexpr int ad_dfury_watk6 = 13767;
constexpr int ad_dfury_watk7 = 13768;
constexpr int ad_dfury_watk8 = 13769;
constexpr int ad_dfury_watk9 = 13770;
constexpr int ad_dfury_watk10 = 13771;
constexpr int ad_dfury_watk11 = 13772;
constexpr int ad_dfury_watk12 = 13773;
constexpr int ad_dfury_watk13 = 13774;
constexpr int ad_dfury_watk14 = 13775;
constexpr int ad_dfury_watk15 = 13776;
constexpr int ad_dfury_watk16 = 13777;
constexpr int ad_dfury_watk17 = 13778;
constexpr int ad_dfury_watk18 = 13779;
constexpr int ad_dfury_watk19 = 13780;
constexpr int ad_dfury_watk20 = 13781;
constexpr int ad_dfury_watk21 = 13782;
constexpr int ad_dfury_watk22 = 13783;
constexpr int ad_dfury_melee = 13784;
constexpr int ad_dfury_magica_shot = 13785;
constexpr int ad_dfury_magicb_shot = 13786;
constexpr int ad_dfury_attachment_finish = 13787;
constexpr int ad_dfury_attachment_setup = 13788;
constexpr int ad_dfury_attachment_update = 13789;
constexpr int ad_dfury_magica1 = 13790;
constexpr int ad_dfury_magica2 = 13791;
constexpr int ad_dfury_magica3 = 13792;
constexpr int ad_dfury_magica4 = 13793;
constexpr int ad_dfury_magica5 = 13794;
constexpr int ad_dfury_magica6 = 13795;
constexpr int ad_dfury_magica7 = 13796;
constexpr int ad_dfury_magica8 = 13797;
constexpr int ad_dfury_magica9 = 13798;
constexpr int ad_dfury_magica10 = 13799;
constexpr int ad_dfury_magica11 = 13800;
constexpr int ad_dfury_magica12 = 13801;
constexpr int ad_dfury_magica13 = 13802;
constexpr int ad_dfury_magica14 = 13803;
constexpr int ad_dfury_magica15 = 13804;
constexpr int ad_dfury_magicb1 = 13805;
constexpr int ad_dfury_magicb2 = 13806;
constexpr int ad_dfury_magicb3 = 13807;
constexpr int ad_dfury_magicb4 = 13808;
constexpr int ad_dfury_magicb5 = 13809;
constexpr int ad_dfury_magicb6 = 13810;
constexpr int ad_dfury_magicb7 = 13811;
constexpr int ad_dfury_magicb8 = 13812;
constexpr int ad_dfury_magicb9 = 13813;
constexpr int ad_dfury_magicb10 = 13814;
constexpr int ad_dfury_magicb11 = 13815;
constexpr int ad_dfury_magicb12 = 13816;
constexpr int ad_dfury_magicb13 = 13817;
constexpr int ad_dfury_magic = 13818;
constexpr int ad_dfury_painA1 = 13819;
constexpr int ad_dfury_painA2 = 13820;
constexpr int ad_dfury_painA3 = 13821;
constexpr int ad_dfury_painA4 = 13822;
constexpr int ad_dfury_painA5 = 13823;
constexpr int ad_dfury_painD1 = 13824;
constexpr int ad_dfury_painD2 = 13825;
constexpr int ad_dfury_painD3 = 13826;
constexpr int ad_dfury_painD4 = 13827;
constexpr int ad_dfury_painD5 = 13828;
constexpr int ad_dfury_painD6 = 13829;
constexpr int ad_dfury_painD7 = 13830;
constexpr int ad_dfury_painD8 = 13831;
constexpr int ad_dfury_painD9 = 13832;
constexpr int ad_dfury_painD10 = 13833;
constexpr int ad_dfury_painD11 = 13834;
constexpr int ad_dfury_pain = 13835;
constexpr int ad_dfury_die1 = 13836;
constexpr int ad_dfury_die2 = 13837;
constexpr int ad_dfury_die3 = 13838;
constexpr int ad_dfury_die4 = 13839;
constexpr int ad_dfury_die5 = 13840;
constexpr int ad_dfury_die6 = 13841;
constexpr int ad_dfury_die7 = 13842;
constexpr int ad_dfury_die8 = 13843;
constexpr int ad_dfury_die9 = 13844;
constexpr int ad_dfury_die10 = 13845;
constexpr int ad_dfury_die11 = 13846;
constexpr int ad_dfury_die12 = 13847;
constexpr int ad_dfury_die13 = 13848;
constexpr int ad_dfury_die14 = 13849;
constexpr int ad_dfury_die15 = 13850;
constexpr int ad_dfury_die16 = 13851;
constexpr int ad_dfury_dieb1 = 13852;
constexpr int ad_dfury_dieb2 = 13853;
constexpr int ad_dfury_dieb3 = 13854;
constexpr int ad_dfury_dieb4 = 13855;
constexpr int ad_dfury_dieb5 = 13856;
constexpr int ad_dfury_dieb6 = 13857;
constexpr int ad_dfury_dieb7 = 13858;
constexpr int ad_dfury_dieb8 = 13859;
constexpr int ad_dfury_dieb9 = 13860;
constexpr int ad_dfury_dieb10 = 13861;
constexpr int ad_dfury_dieb11 = 13862;
constexpr int ad_dfury_dieb12 = 13863;
constexpr int ad_dfury_dieb13 = 13864;
constexpr int ad_dfury_dieb14 = 13865;
constexpr int ad_dfury_die = 13866;
constexpr int ad_dfury_sword_sound = 13867;
constexpr int ad_dfury_grunt_sound = 13868;
constexpr int ad_monster_dfury = 13869;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_dfury.qc:103
void ad_dfury_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB1, 2);
	// void() ad_dfury_standB1 =[ $standB1, ad_dfury_standB2 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_dfury_standB2);
	QCPP_CALL(554576, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:104
void ad_dfury_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB2, 2);
	// void() ad_dfury_standB2 =[ $standB2, ad_dfury_standB3 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_dfury_standB3);
	QCPP_CALL(554579, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:105
void ad_dfury_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB3, 2);
	// void() ad_dfury_standB3 =[ $standB3, ad_dfury_standB4 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_dfury_standB4);
	QCPP_CALL(554582, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:106
void ad_dfury_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB4, 2);
	// void() ad_dfury_standB4 =[ $standB4, ad_dfury_standB5 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_dfury_standB5);
	QCPP_CALL(554585, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:107
void ad_dfury_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB5, 2);
	// void() ad_dfury_standB5 =[ $standB5, ad_dfury_standB6 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_dfury_standB6);
	QCPP_CALL(554588, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:108
void ad_dfury_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB6, 2);
	// void() ad_dfury_standB6 =[ $standB6, ad_dfury_standB7 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_dfury_standB7);
	QCPP_CALL(554591, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:109
void ad_dfury_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB7, 2);
	// void() ad_dfury_standB7 =[ $standB7, ad_dfury_standB8 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_dfury_standB8);
	QCPP_CALL(554594, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:110
void ad_dfury_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB8, 2);
	float t0, t1;
	// void() ad_dfury_standB8 =[ $standB8, ad_dfury_standB9 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	QCPP_STATE(45.0f, G->ad_dfury_standB9);
	qc::ad_ai_stand();
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:111
void ad_dfury_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB9, 2);
	float t0, t1;
	// void() ad_dfury_standB9 =[ $standB9, ad_dfury_standB10 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	QCPP_STATE(46.0f, G->ad_dfury_standB10);
	qc::ad_ai_stand();
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:112
void ad_dfury_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB10, 2);
	float t0, t1;
	// void() ad_dfury_standB10 =[ $standB10, ad_dfury_standB11 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	QCPP_STATE(47.0f, G->ad_dfury_standB11);
	qc::ad_ai_stand();
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:113
void ad_dfury_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB11, 2);
	// void() ad_dfury_standB11 =[ $standB11, ad_dfury_standB12 ] {ad_ai_stand();};
	QCPP_STATE(48.0f, G->ad_dfury_standB12);
	QCPP_CALL(554624, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:114
void ad_dfury_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standB12, 2);
	// void() ad_dfury_standB12 =[ $standB12, ad_dfury_standL1 ] {ad_ai_stand();};
	QCPP_STATE(49.0f, G->ad_dfury_standL1);
	QCPP_CALL(554627, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:117
void ad_dfury_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC1, 2);
	// void() ad_dfury_standC1 =[ $standC1, ad_dfury_standC2 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_dfury_standC2);
	QCPP_CALL(554630, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:118
void ad_dfury_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC2, 2);
	// void() ad_dfury_standC2 =[ $standC2, ad_dfury_standC3 ] {ad_ai_stand();};
	QCPP_STATE(51.0f, G->ad_dfury_standC3);
	QCPP_CALL(554633, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:119
void ad_dfury_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC3, 2);
	// void() ad_dfury_standC3 =[ $standC3, ad_dfury_standC4 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_dfury_standC4);
	QCPP_CALL(554636, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:120
void ad_dfury_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC4, 2);
	// void() ad_dfury_standC4 =[ $standC4, ad_dfury_standC5 ] {ad_ai_stand();};
	QCPP_STATE(53.0f, G->ad_dfury_standC5);
	QCPP_CALL(554639, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:121
void ad_dfury_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC5, 2);
	// void() ad_dfury_standC5 =[ $standC5, ad_dfury_standC6 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_dfury_standC6);
	QCPP_CALL(554642, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:122
void ad_dfury_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC6, 2);
	// void() ad_dfury_standC6 =[ $standC6, ad_dfury_standC7 ] {ad_ai_stand();};
	QCPP_STATE(55.0f, G->ad_dfury_standC7);
	QCPP_CALL(554645, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:123
void ad_dfury_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC7, 2);
	// void() ad_dfury_standC7 =[ $standC7, ad_dfury_standC8 ] {ad_ai_stand();};
	QCPP_STATE(56.0f, G->ad_dfury_standC8);
	QCPP_CALL(554648, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:124
void ad_dfury_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC8, 2);
	// void() ad_dfury_standC8 =[ $standC8, ad_dfury_standC9 ] {ad_ai_stand();};
	QCPP_STATE(57.0f, G->ad_dfury_standC9);
	QCPP_CALL(554651, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:125
void ad_dfury_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC9, 2);
	// void() ad_dfury_standC9 =[ $standC9, ad_dfury_standC10 ] {ad_ai_stand();};
	QCPP_STATE(58.0f, G->ad_dfury_standC10);
	QCPP_CALL(554654, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:126
void ad_dfury_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC10, 2);
	// void() ad_dfury_standC10 =[ $standC10, ad_dfury_standC11 ] {ad_ai_stand();};
	QCPP_STATE(59.0f, G->ad_dfury_standC11);
	QCPP_CALL(554657, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:127
void ad_dfury_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC11, 2);
	// void() ad_dfury_standC11 =[ $standC11, ad_dfury_standC12 ] {ad_ai_stand();};
	QCPP_STATE(60.0f, G->ad_dfury_standC12);
	QCPP_CALL(554660, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:128
void ad_dfury_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC12, 2);
	// void() ad_dfury_standC12 =[ $standC12, ad_dfury_standC13 ] {ad_ai_stand();};
	QCPP_STATE(61.0f, G->ad_dfury_standC13);
	QCPP_CALL(554663, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:129
void ad_dfury_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC13, 2);
	// void() ad_dfury_standC13 =[ $standC13, ad_dfury_standC14 ] {ad_ai_stand();};
	QCPP_STATE(62.0f, G->ad_dfury_standC14);
	QCPP_CALL(554666, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:130
void ad_dfury_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC14, 2);
	// void() ad_dfury_standC14 =[ $standC14, ad_dfury_standC15 ] {ad_ai_stand();};
	QCPP_STATE(63.0f, G->ad_dfury_standC15);
	QCPP_CALL(554669, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:131
void ad_dfury_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC15, 2);
	// void() ad_dfury_standC15 =[ $standC15, ad_dfury_standC16 ] {ad_ai_stand();};
	QCPP_STATE(64.0f, G->ad_dfury_standC16);
	QCPP_CALL(554672, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:132
void ad_dfury_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC16, 2);
	// void() ad_dfury_standC16 =[ $standC16, ad_dfury_standC17 ] {ad_ai_stand();};
	QCPP_STATE(65.0f, G->ad_dfury_standC17);
	QCPP_CALL(554675, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:133
void ad_dfury_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC17, 2);
	// void() ad_dfury_standC17 =[ $standC17, ad_dfury_standC18 ] {ad_ai_stand();};
	QCPP_STATE(66.0f, G->ad_dfury_standC18);
	QCPP_CALL(554678, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:134
void ad_dfury_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC18, 2);
	// void() ad_dfury_standC18 =[ $standC18, ad_dfury_standC19 ] {ad_ai_stand();};
	QCPP_STATE(67.0f, G->ad_dfury_standC19);
	QCPP_CALL(554681, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:135
void ad_dfury_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC19, 2);
	// void() ad_dfury_standC19 =[ $standC19, ad_dfury_standC20 ] {ad_ai_stand();};
	QCPP_STATE(68.0f, G->ad_dfury_standC20);
	QCPP_CALL(554684, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:136
void ad_dfury_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standC20, 2);
	// void() ad_dfury_standC20 =[ $standC20, ad_dfury_standL1 ] {ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dfury_standL1);
	QCPP_CALL(554687, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:139
void ad_dfury_standRL1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL1, 2);
	// void() ad_dfury_standRL1 =[ $standRL1, ad_dfury_standRL2 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_dfury_standRL2);
	QCPP_CALL(554690, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:140
void ad_dfury_standRL2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL2, 2);
	// void() ad_dfury_standRL2 =[ $standRL2, ad_dfury_standRL3 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_dfury_standRL3);
	QCPP_CALL(554693, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:141
void ad_dfury_standRL3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL3, 2);
	// void() ad_dfury_standRL3 =[ $standRL3, ad_dfury_standRL4 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_dfury_standRL4);
	QCPP_CALL(554696, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:142
void ad_dfury_standRL4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL4, 2);
	// void() ad_dfury_standRL4 =[ $standRL4, ad_dfury_standRL5 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_dfury_standRL5);
	QCPP_CALL(554699, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:143
void ad_dfury_standRL5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL5, 2);
	// void() ad_dfury_standRL5 =[ $standRL5, ad_dfury_standRL6 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_dfury_standRL6);
	QCPP_CALL(554702, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:144
void ad_dfury_standRL6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL6, 2);
	// void() ad_dfury_standRL6 =[ $standRL6, ad_dfury_standRL7 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_dfury_standRL7);
	QCPP_CALL(554705, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:145
void ad_dfury_standRL7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standRL7, 2);
	// void() ad_dfury_standRL7 =[ $standRL7, ad_dfury_standL1 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_dfury_standL1);
	QCPP_CALL(554708, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:148
void ad_dfury_standR1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR1, 2);
	// void() ad_dfury_standR1 =[ $standR1, ad_dfury_standR2 ] {ad_monster_idle_sound();
	QCPP_STATE(19.0f, G->ad_dfury_standR2);
	qc::ad_monster_idle_sound();
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time)
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_ && E(G->self)->ad_weaponswitch < G->time)
	{
		// self.think = ad_dfury_standRL1; // Switch weapon stance
		game::self ().set (&qfields::think, G->ad_dfury_standRL1);
	}
	// ad_ai_stand();
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_dfury.qc:153
void ad_dfury_standR2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR2, 2);
	// void() ad_dfury_standR2 =[ $standR2, ad_dfury_standR3 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_dfury_standR3);
	QCPP_CALL(554724, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:154
void ad_dfury_standR3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR3, 2);
	// void() ad_dfury_standR3 =[ $standR3, ad_dfury_standR4 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_dfury_standR4);
	QCPP_CALL(554727, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:155
void ad_dfury_standR4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR4, 2);
	// void() ad_dfury_standR4 =[ $standR4, ad_dfury_standR5 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_dfury_standR5);
	QCPP_CALL(554730, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:156
void ad_dfury_standR5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR5, 2);
	// void() ad_dfury_standR5 =[ $standR5, ad_dfury_standR6 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_dfury_standR6);
	QCPP_CALL(554733, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:157
void ad_dfury_standR6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR6, 2);
	// void() ad_dfury_standR6 =[ $standR6, ad_dfury_standR7 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_dfury_standR7);
	QCPP_CALL(554736, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(554737, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:158
void ad_dfury_standR7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR7, 2);
	// void() ad_dfury_standR7 =[ $standR7, ad_dfury_standR8 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_dfury_standR8);
	QCPP_CALL(554740, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:159
void ad_dfury_standR8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR8, 2);
	// void() ad_dfury_standR8 =[ $standR8, ad_dfury_standR9 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_dfury_standR9);
	QCPP_CALL(554743, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:160
void ad_dfury_standR9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR9, 2);
	// void() ad_dfury_standR9 =[ $standR9, ad_dfury_standR10 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_dfury_standR10);
	QCPP_CALL(554746, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:161
void ad_dfury_standR10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR10, 2);
	// void() ad_dfury_standR10=[ $standR10, ad_dfury_standR11 ] {ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_dfury_standR11);
	QCPP_CALL(554749, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:162
void ad_dfury_standR11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR11, 2);
	// void() ad_dfury_standR11=[ $standR11, ad_dfury_standR12 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_dfury_standR12);
	QCPP_CALL(554752, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:163
void ad_dfury_standR12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standR12, 2);
	// void() ad_dfury_standR12=[ $standR12, ad_dfury_standR1 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_dfury_standR1);
	QCPP_CALL(554755, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:166
void ad_dfury_standLR1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR1, 2);
	// void() ad_dfury_standLR1 =[ $standLR1, ad_dfury_standLR2 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_dfury_standLR2);
	QCPP_CALL(554758, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:167
void ad_dfury_standLR2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR2, 2);
	// void() ad_dfury_standLR2 =[ $standLR2, ad_dfury_standLR3 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_dfury_standLR3);
	QCPP_CALL(554761, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:168
void ad_dfury_standLR3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR3, 2);
	// void() ad_dfury_standLR3 =[ $standLR3, ad_dfury_standLR4 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_dfury_standLR4);
	QCPP_CALL(554764, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:169
void ad_dfury_standLR4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR4, 2);
	// void() ad_dfury_standLR4 =[ $standLR4, ad_dfury_standLR5 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_dfury_standLR5);
	QCPP_CALL(554767, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:170
void ad_dfury_standLR5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR5, 2);
	// void() ad_dfury_standLR5 =[ $standLR5, ad_dfury_standLR6 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_dfury_standLR6);
	QCPP_CALL(554770, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:171
void ad_dfury_standLR6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR6, 2);
	// void() ad_dfury_standLR6 =[ $standLR6, ad_dfury_standLR7 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_dfury_standLR7);
	QCPP_CALL(554773, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:172
void ad_dfury_standLR7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standLR7, 2);
	// void() ad_dfury_standLR7 =[ $standLR7, ad_dfury_standR1 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_dfury_standR1);
	QCPP_CALL(554776, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:175
void ad_dfury_standL1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL1, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_dfury_standL1 =[ $standL1, ad_dfury_standL2 ] {ad_monster_idle_sound();
	QCPP_STATE(0.0f, G->ad_dfury_standL2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time) {
	F(OFS_RETURN) = qbi::random();
	t0 = QI(F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = E(G->self)->ad_weaponswitch < G->time;
	}
	if (QF(t0) && t1)
	{
		// self.ad_weaponswitch = time + 1 + random()*3;
		t0 = QI(G->time + 1.0f);
		t1 = qbi::random() * 3.0f;
		t0 = QI(QF(t0) + t1);
		game::self ().set (&qfields::ad_weaponswitch, QF(t0));
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		game::self ().set (&qfields::lefty, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			frame.loop (4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			game::self ().set (&qfields::lefty, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E(G->self)->lefty);
		// if (self.lip < 2) self.think = ad_dfury_standC1;  // Look at weapon
		if (E(G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dfury_standC1);
			// else if (self.lip == 2) self.think = ad_dfury_standB1; // Look around
		}
		else if (E(G->self)->lip == 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dfury_standB1);
			// else self.think = ad_dfury_standLR1;     // Switch weapon stance
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dfury_standLR1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_dfury.qc:193
void ad_dfury_standL2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL2, 2);
	// void() ad_dfury_standL2 =[ $standL2, ad_dfury_standL3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_dfury_standL3);
	QCPP_CALL(554830, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:194
void ad_dfury_standL3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL3, 2);
	// void() ad_dfury_standL3 =[ $standL3, ad_dfury_standL4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_dfury_standL4);
	QCPP_CALL(554833, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:195
void ad_dfury_standL4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL4, 2);
	// void() ad_dfury_standL4 =[ $standL4, ad_dfury_standL5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_dfury_standL5);
	QCPP_CALL(554836, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:196
void ad_dfury_standL5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL5, 2);
	// void() ad_dfury_standL5 =[ $standL5, ad_dfury_standL6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_dfury_standL6);
	QCPP_CALL(554839, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:197
void ad_dfury_standL6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL6, 2);
	// void() ad_dfury_standL6 =[ $standL6, ad_dfury_standL7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_dfury_standL7);
	QCPP_CALL(554842, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:198
void ad_dfury_standL7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL7, 2);
	// void() ad_dfury_standL7 =[ $standL7, ad_dfury_standL8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_dfury_standL8);
	QCPP_CALL(554845, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:199
void ad_dfury_standL8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL8, 2);
	// void() ad_dfury_standL8 =[ $standL8, ad_dfury_standL9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_dfury_standL9);
	QCPP_CALL(554848, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:200
void ad_dfury_standL9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL9, 2);
	// void() ad_dfury_standL9 =[ $standL9, ad_dfury_standL10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_dfury_standL10);
	QCPP_CALL(554851, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:201
void ad_dfury_standL10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL10, 2);
	// void() ad_dfury_standL10=[ $standL10, ad_dfury_standL11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_dfury_standL11);
	QCPP_CALL(554854, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:202
void ad_dfury_standL11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL11, 2);
	// void() ad_dfury_standL11=[ $standL11, ad_dfury_standL12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_dfury_standL12);
	QCPP_CALL(554857, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:203
void ad_dfury_standL12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_standL12, 2);
	// void() ad_dfury_standL12=[ $standL12, ad_dfury_standL1 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_dfury_standL1);
	QCPP_CALL(554860, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dfury.qc:206
void ad_dfury_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk1, 2);
	// void() ad_dfury_walk1 =[ $walk1,  ad_dfury_walk2 ] { ad_monster_idle_sound();
	QCPP_STATE(70.0f, G->ad_dfury_walk2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk(2.0f);
}

// ad/ad_mon_dfury.qc:208
void ad_dfury_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk2, 3);
	// void() ad_dfury_walk2 =[ $walk2,  ad_dfury_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(71.0f, G->ad_dfury_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554871, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(554873, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:209
void ad_dfury_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk3, 3);
	// void() ad_dfury_walk3 =[ $walk3,  ad_dfury_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(72.0f, G->ad_dfury_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(554877, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:210
void ad_dfury_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk4, 3);
	// void() ad_dfury_walk4 =[ $walk4,  ad_dfury_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(73.0f, G->ad_dfury_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(554881, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:211
void ad_dfury_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk5, 3);
	// void() ad_dfury_walk5 =[ $walk5,  ad_dfury_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(74.0f, G->ad_dfury_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(554885, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:212
void ad_dfury_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk6, 3);
	// void() ad_dfury_walk6 =[ $walk6,  ad_dfury_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(75.0f, G->ad_dfury_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(554889, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:213
void ad_dfury_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk7, 3);
	// void() ad_dfury_walk7 =[ $walk7,  ad_dfury_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(76.0f, G->ad_dfury_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(554893, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:214
void ad_dfury_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk8, 3);
	// void() ad_dfury_walk8 =[ $walk8,  ad_dfury_walk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(77.0f, G->ad_dfury_walk9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554897, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(554899, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:215
void ad_dfury_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk9, 3);
	// void() ad_dfury_walk9 =[ $walk9,  ad_dfury_walk10] {ad_ai_walk(3);};
	QCPP_STATE(78.0f, G->ad_dfury_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(554903, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:216
void ad_dfury_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk10, 3);
	// void() ad_dfury_walk10=[ $walk10, ad_dfury_walk11] {ad_ai_walk(4);};
	QCPP_STATE(79.0f, G->ad_dfury_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(554907, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:217
void ad_dfury_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk11, 3);
	// void() ad_dfury_walk11=[ $walk11, ad_dfury_walk12] {ad_ai_walk(3);};
	QCPP_STATE(80.0f, G->ad_dfury_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(554911, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:218
void ad_dfury_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk12, 3);
	// void() ad_dfury_walk12=[ $walk12, ad_dfury_walk13] {ad_ai_walk(4);};
	QCPP_STATE(81.0f, G->ad_dfury_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(554915, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:219
void ad_dfury_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk13, 3);
	// void() ad_dfury_walk13=[ $walk13, ad_dfury_walk14] {ad_ai_walk(6);};
	QCPP_STATE(82.0f, G->ad_dfury_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(554919, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:220
void ad_dfury_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_walk14, 3);
	// void() ad_dfury_walk14=[ $walk14, ad_dfury_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(83.0f, G->ad_dfury_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(554923, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dfury.qc:224
void ad_dfury_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run1, 2);
	// void() ad_dfury_run1 =[ $run1, ad_dfury_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(84.0f, G->ad_dfury_run2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE;ad_ai_run (22); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run(22.0f);
}

// ad/ad_mon_dfury.qc:226
void ad_dfury_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run2, 3);
	// void() ad_dfury_run2 =[ $run2, ad_dfury_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(27);};
	QCPP_STATE(85.0f, G->ad_dfury_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554934, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(554936, 1, qct::ad_ai_run);
}

// ad/ad_mon_dfury.qc:227
void ad_dfury_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run3, 3);
	// void() ad_dfury_run3 =[ $run3, ad_dfury_run4 ] {ad_ai_run(18);};
	QCPP_STATE(86.0f, G->ad_dfury_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(554940, 1, qct::ad_ai_run);
}

// ad/ad_mon_dfury.qc:228
void ad_dfury_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run4, 3);
	// void() ad_dfury_run4 =[ $run4, ad_dfury_run5 ] {ad_ai_run(16);};
	QCPP_STATE(87.0f, G->ad_dfury_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(554944, 1, qct::ad_ai_run);
}

// ad/ad_mon_dfury.qc:229
void ad_dfury_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run5, 3);
	// void() ad_dfury_run5 =[ $run5, ad_dfury_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(27);};
	QCPP_STATE(88.0f, G->ad_dfury_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554948, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(554950, 1, qct::ad_ai_run);
}

// ad/ad_mon_dfury.qc:230
void ad_dfury_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_run6, 3);
	// void() ad_dfury_run6 =[ $run6, ad_dfury_run1 ] {ad_ai_run(15);};
	QCPP_STATE(89.0f, G->ad_dfury_run1);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(554954, 1, qct::ad_ai_run);
}

// ad/ad_mon_dfury.qc:234
void ad_dfury_slice1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice1, 3);
	// void() ad_dfury_slice1 =[ $slice2, ad_dfury_slice2 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_PULLAPART);ad_ai_charge(9);};
	QCPP_STATE(112.0f, G->ad_dfury_slice2);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(554958, 1, qct::ad_dfury_grunt_sound);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(554960, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:235
void ad_dfury_slice2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice2, 3);
	// void() ad_dfury_slice2 =[ $slice3, ad_dfury_slice3 ] {ad_ai_charge(10); ad_dfury_sword_sound();};
	QCPP_STATE(113.0f, G->ad_dfury_slice3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(554964, 1, qct::ad_ai_charge);
	QCPP_CALL(554965, 0, qct::ad_dfury_sword_sound);
}

// ad/ad_mon_dfury.qc:236
void ad_dfury_slice3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice3, 3);
	// void() ad_dfury_slice3 =[ $slice4, ad_dfury_slice4 ] {ad_ai_charge(17);};
	QCPP_STATE(114.0f, G->ad_dfury_slice4);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(554969, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:237
void ad_dfury_slice4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice4, 3);
	// void() ad_dfury_slice4 =[ $slice5, ad_dfury_slice5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4);};
	QCPP_STATE(115.0f, G->ad_dfury_slice5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554973, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(554975, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:238
void ad_dfury_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice5, 3);
	// void() ad_dfury_slice5 =[ $slice6, ad_dfury_slice6 ] {ad_ai_charge(11); ad_dfury_sword_sound(); ad_ai_melee();};
	QCPP_STATE(116.0f, G->ad_dfury_slice6);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(554979, 1, qct::ad_ai_charge);
	QCPP_CALL(554980, 0, qct::ad_dfury_sword_sound);
	QCPP_CALL(554981, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:239
void ad_dfury_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice6, 3);
	// void() ad_dfury_slice6 =[ $slice7, ad_dfury_slice7 ] {ad_ai_charge(19); ad_ai_melee();};
	QCPP_STATE(117.0f, G->ad_dfury_slice7);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(554985, 1, qct::ad_ai_charge);
	QCPP_CALL(554986, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:240
void ad_dfury_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice7, 3);
	// void() ad_dfury_slice7 =[ $slice8, ad_dfury_slice8 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(118.0f, G->ad_dfury_slice8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(554990, 1, qct::ad_ai_charge);
	QCPP_CALL(554991, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:241
void ad_dfury_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice8, 3);
	// void() ad_dfury_slice8 =[ $slice9, ad_dfury_slice9 ] {ad_ai_charge(6); ad_ai_melee();};
	QCPP_STATE(119.0f, G->ad_dfury_slice9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(554995, 1, qct::ad_ai_charge);
	QCPP_CALL(554996, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:242
void ad_dfury_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice9, 3);
	// void() ad_dfury_slice9 =[ $slice11, ad_dfury_slice10 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee();};
	QCPP_STATE(121.0f, G->ad_dfury_slice10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555000, 1, qct::ad_monster_footstep);
	QCPP_CALL(555001, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:243
void ad_dfury_slice10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice10, 3);
	// void() ad_dfury_slice10 =[ $slice13, ad_dfury_slice11 ] {ad_ai_charge(0);};
	QCPP_STATE(123.0f, G->ad_dfury_slice11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(555005, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:244
void ad_dfury_slice11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_slice11, 3);
	// void() ad_dfury_slice11 =[ $slice14, ad_dfury_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7);};
	QCPP_STATE(124.0f, G->ad_dfury_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555009, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(555011, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:248
void ad_dfury_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash1, 3);
	// void() ad_dfury_smash1 =[ $smash2, ad_dfury_smash2 ] {ad_ai_charge(1);};
	QCPP_STATE(181.0f, G->ad_dfury_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555015, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:249
void ad_dfury_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash2, 3);
	// void() ad_dfury_smash2 =[ $smash3, ad_dfury_smash3 ] {ad_ai_charge(13);};
	QCPP_STATE(182.0f, G->ad_dfury_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(555019, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:250
void ad_dfury_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash3, 3);
	// void() ad_dfury_smash3 =[ $smash4, ad_dfury_smash4 ] {ad_ai_charge(9); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(183.0f, G->ad_dfury_smash4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(555023, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555025, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:251
void ad_dfury_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash4, 3);
	// void() ad_dfury_smash4 =[ $smash5, ad_dfury_smash5 ] {ad_ai_charge(11);};
	QCPP_STATE(184.0f, G->ad_dfury_smash5);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(555029, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:252
void ad_dfury_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash5, 3);
	// void() ad_dfury_smash5 =[ $smash6, ad_dfury_smash6 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_OVERSMASH);ad_ai_charge(10);};
	QCPP_STATE(185.0f, G->ad_dfury_smash6);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(555033, 1, qct::ad_dfury_grunt_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(555035, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:253
void ad_dfury_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash6, 3);
	// void() ad_dfury_smash6 =[ $smash7, ad_dfury_smash7 ] {ad_ai_charge(7); ad_dfury_sword_sound();};
	QCPP_STATE(186.0f, G->ad_dfury_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(555039, 1, qct::ad_ai_charge);
	QCPP_CALL(555040, 0, qct::ad_dfury_sword_sound);
}

// ad/ad_mon_dfury.qc:254
void ad_dfury_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash7, 3);
	// void() ad_dfury_smash7 =[ $smash8, ad_dfury_smash8 ] {ad_ai_charge(12); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(187.0f, G->ad_dfury_smash8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(555044, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555046, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:255
void ad_dfury_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash8, 3);
	// void() ad_dfury_smash8 =[ $smash9, ad_dfury_smash9 ] {ad_ai_charge(2);self.ad_meleecontact = ad_TRUE; ad_ai_meleesmash(40);};
	QCPP_STATE(188.0f, G->ad_dfury_smash9);
	qc::ad_ai_charge(2.0f);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(40.0f);
}

// ad/ad_mon_dfury.qc:256
void ad_dfury_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash9, 3);
	// void() ad_dfury_smash9 =[ $smash10, ad_dfury_smash10 ] {ad_ai_charge(3); ad_ai_melee();self.ad_meleecontact = ad_FALSE;};
	QCPP_STATE(189.0f, G->ad_dfury_smash10);
	qc::ad_ai_charge(3.0f);
	qc::ad_ai_melee();
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_dfury.qc:257
void ad_dfury_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash10, 3);
	// void() ad_dfury_smash10 =[ $smash12, ad_dfury_smash11 ] {ad_ai_charge(0);};
	QCPP_STATE(191.0f, G->ad_dfury_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(555065, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:258
void ad_dfury_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_smash11, 3);
	// void() ad_dfury_smash11 =[ $smash13, ad_dfury_run1 ] {ad_ai_charge(0);};
	QCPP_STATE(192.0f, G->ad_dfury_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(555069, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:263
void ad_dfury_rswing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing1, 3);
	// void() ad_dfury_rswing1 =[ $rswing2, ad_dfury_rswing3 ] {ad_ai_charge(2);};
	QCPP_STATE(165.0f, G->ad_dfury_rswing3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555073, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:264
void ad_dfury_rswing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing3, 3);
	// void() ad_dfury_rswing3 =[ $rswing3, ad_dfury_rswing4 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_LRFURY);ad_ai_charge(5);};
	QCPP_STATE(166.0f, G->ad_dfury_rswing4);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL(555077, 1, qct::ad_dfury_grunt_sound);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(555079, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:265
void ad_dfury_rswing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing4, 3);
	// void() ad_dfury_rswing4 =[ $rswing4, ad_dfury_rswing5 ] {ad_ai_charge(8);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(167.0f, G->ad_dfury_rswing5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(555083, 1, qct::ad_ai_charge);
	QCPP_CALL(555084, 0, qct::ad_ai_melee);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555086, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:266
void ad_dfury_rswing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing5, 3);
	// void() ad_dfury_rswing5 =[ $rswing5, ad_dfury_rswing6 ] {ad_ai_charge(7);ad_ai_melee();};
	QCPP_STATE(168.0f, G->ad_dfury_rswing6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(555090, 1, qct::ad_ai_charge);
	QCPP_CALL(555091, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:267
void ad_dfury_rswing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing6, 3);
	// void() ad_dfury_rswing6 =[ $rswing6, ad_dfury_rswing7 ] {ad_ai_charge(5);ad_ai_melee(); ad_dfury_sword_sound();};
	QCPP_STATE(169.0f, G->ad_dfury_rswing7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(555095, 1, qct::ad_ai_charge);
	QCPP_CALL(555096, 0, qct::ad_ai_melee);
	QCPP_CALL(555097, 0, qct::ad_dfury_sword_sound);
}

// ad/ad_mon_dfury.qc:268
void ad_dfury_rswing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing7, 3);
	// void() ad_dfury_rswing7 =[ $rswing7, ad_dfury_rswing8 ] {ad_ai_charge(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(170.0f, G->ad_dfury_rswing8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555101, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555103, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:269
void ad_dfury_rswing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_rswing8, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_dfury_rswing8 =[ $rswing8, ad_dfury_run1 ] {ad_ai_charge(1);
	QCPP_STATE(171.0f, G->ad_dfury_run1);
	qc::ad_ai_charge(1.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_lswing3;
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_lswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:275
void ad_dfury_lswing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing1, 3);
	// void() ad_dfury_lswing1 =[ $lswing2, ad_dfury_lswing3 ] {ad_ai_charge(2);};
	QCPP_STATE(173.0f, G->ad_dfury_lswing3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555124, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:276
void ad_dfury_lswing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing3, 3);
	// void() ad_dfury_lswing3 =[ $lswing3, ad_dfury_lswing4 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_OPTIONAL);ad_ai_charge(5);};
	QCPP_STATE(174.0f, G->ad_dfury_lswing4);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	QCPP_CALL(555128, 1, qct::ad_dfury_grunt_sound);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(555130, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:277
void ad_dfury_lswing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing4, 3);
	// void() ad_dfury_lswing4 =[ $lswing4, ad_dfury_lswing5 ] {ad_ai_charge(8);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(175.0f, G->ad_dfury_lswing5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(555134, 1, qct::ad_ai_charge);
	QCPP_CALL(555135, 0, qct::ad_ai_melee);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555137, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:278
void ad_dfury_lswing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing5, 3);
	// void() ad_dfury_lswing5 =[ $lswing5, ad_dfury_lswing6 ] {ad_ai_charge(7);ad_ai_melee();};
	QCPP_STATE(176.0f, G->ad_dfury_lswing6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(555141, 1, qct::ad_ai_charge);
	QCPP_CALL(555142, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:279
void ad_dfury_lswing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing6, 3);
	// void() ad_dfury_lswing6 =[ $lswing6, ad_dfury_lswing7 ] {ad_ai_charge(5);ad_ai_melee(); ad_dfury_sword_sound();};
	QCPP_STATE(177.0f, G->ad_dfury_lswing7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(555146, 1, qct::ad_ai_charge);
	QCPP_CALL(555147, 0, qct::ad_ai_melee);
	QCPP_CALL(555148, 0, qct::ad_dfury_sword_sound);
}

// ad/ad_mon_dfury.qc:280
void ad_dfury_lswing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing7, 3);
	// void() ad_dfury_lswing7 =[ $lswing7, ad_dfury_lswing8 ] {ad_ai_charge(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(178.0f, G->ad_dfury_lswing8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555152, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555154, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:281
void ad_dfury_lswing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lswing8, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_dfury_lswing8 =[ $lswing8, ad_dfury_run1 ] {ad_ai_charge(1);
	QCPP_STATE(179.0f, G->ad_dfury_run1);
	qc::ad_ai_charge(1.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_rswing3;
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_rswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:288
void ad_dfury_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_JumpTouch, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable(30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage(G->other.ofs (), G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 20.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_dfury.qc:320
void ad_dfury_lunge1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge1, 2);
	const Ent self = game::self ();
	// void() ad_dfury_lunge1 =[ $lunge1, ad_dfury_lunge2 ] {ad_ai_face();
	QCPP_STATE(125.0f, G->ad_dfury_lunge2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPFURYTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_dfury_grunt_sound(ad_DFURY_SOUND_JUMP);
	qc::ad_dfury_grunt_sound(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_mon_dfury.qc:324
void ad_dfury_lunge2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge2, 2);
	// void() ad_dfury_lunge2 =[ $lunge2, ad_dfury_lunge3 ] {ad_ai_face();};
	QCPP_STATE(126.0f, G->ad_dfury_lunge3);
	QCPP_CALL(555240, 0, qct::ad_ai_face);
}

// ad/ad_mon_dfury.qc:325
void ad_dfury_lunge3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge3, 2);
	// void() ad_dfury_lunge3 =[ $lunge3, ad_dfury_lunge4 ] {ad_ai_face();};
	QCPP_STATE(127.0f, G->ad_dfury_lunge4);
	QCPP_CALL(555243, 0, qct::ad_ai_face);
}

// ad/ad_mon_dfury.qc:326
void ad_dfury_lunge4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge4, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_dfury_lunge4 =[ $lunge4, ad_dfury_lunge5 ] {
	QCPP_STATE(128.0f, G->ad_dfury_lunge5);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPFURYTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_dfury_JumpTouch;
	self.set (&qfields::touch, G->ad_dfury_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dfury.qc:336
void ad_dfury_lunge5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge5, 2);
	// void() ad_dfury_lunge5 =[ $lunge5, ad_dfury_lunge6 ] {};
	QCPP_STATE(129.0f, G->ad_dfury_lunge6);
}

// ad/ad_mon_dfury.qc:337
void ad_dfury_lunge6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge6, 2);
	// void() ad_dfury_lunge6 =[ $lunge6, ad_dfury_lunge7 ] {};
	QCPP_STATE(130.0f, G->ad_dfury_lunge7);
}

// ad/ad_mon_dfury.qc:338
void ad_dfury_lunge7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge7, 2);
	// void() ad_dfury_lunge7 =[ $lunge7, ad_dfury_lunge8 ] {};
	QCPP_STATE(131.0f, G->ad_dfury_lunge8);
}

// ad/ad_mon_dfury.qc:339
void ad_dfury_lunge8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge8, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_dfury_lunge8 =[ $lunge8, ad_dfury_lunge8 ] {
	QCPP_STATE(132.0f, G->ad_dfury_lunge8);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(self->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random() * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_dfury_lunge4;   // Keep jumping
		self.set (&qfields::think, G->ad_dfury_lunge4);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dfury.qc:350
void ad_dfury_lunge9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge9, 2);
	// void() ad_dfury_lunge9 =[ $lunge9, ad_dfury_lunge10 ] {ad_ai_melee();};
	QCPP_STATE(133.0f, G->ad_dfury_lunge10);
	QCPP_CALL(555299, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:351
void ad_dfury_lunge10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge10, 3);
	// void() ad_dfury_lunge10 =[ $lunge10, ad_dfury_lunge11 ] {ad_ai_charge(5);ad_ai_melee();};
	QCPP_STATE(134.0f, G->ad_dfury_lunge11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(555303, 1, qct::ad_ai_charge);
	QCPP_CALL(555304, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:352
void ad_dfury_lunge11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge11, 3);
	// void() ad_dfury_lunge11 =[ $lunge11, ad_dfury_lunge12 ] {ad_ai_charge(4);ad_ai_melee();ad_dfury_sword_sound();};
	QCPP_STATE(135.0f, G->ad_dfury_lunge12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(555308, 1, qct::ad_ai_charge);
	QCPP_CALL(555309, 0, qct::ad_ai_melee);
	QCPP_CALL(555310, 0, qct::ad_dfury_sword_sound);
}

// ad/ad_mon_dfury.qc:353
void ad_dfury_lunge12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge12, 3);
	// void() ad_dfury_lunge12 =[ $lunge12, ad_dfury_lunge13 ] {ad_ai_charge(1);ad_ai_melee();};
	QCPP_STATE(136.0f, G->ad_dfury_lunge13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555314, 1, qct::ad_ai_charge);
	QCPP_CALL(555315, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:354
void ad_dfury_lunge13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge13, 3);
	// void() ad_dfury_lunge13 =[ $lunge13, ad_dfury_lunge14 ] {ad_ai_charge(1);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(137.0f, G->ad_dfury_lunge14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555319, 1, qct::ad_ai_charge);
	QCPP_CALL(555320, 0, qct::ad_ai_melee);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555322, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:355
void ad_dfury_lunge14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge14, 3);
	// void() ad_dfury_lunge14 =[ $lunge14, ad_dfury_lunge15 ] {ad_ai_charge(1);};
	QCPP_STATE(138.0f, G->ad_dfury_lunge15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555326, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:356
void ad_dfury_lunge15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_lunge15, 2);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_dfury_lunge15 =[ $lunge15, ad_dfury_run1 ] {ad_ai_resetangles();
	QCPP_STATE(139.0f, G->ad_dfury_run1);
	qc::ad_ai_resetangles();
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_rswing3;
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_rswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:366
void ad_dfury_watk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk1, 3);
	// void() ad_dfury_watk1 =[ $w_attack2, ad_dfury_watk3 ] {ad_ai_charge(18);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(141.0f, G->ad_dfury_watk3);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555346, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555348, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:367
void ad_dfury_watk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk3, 3);
	// void() ad_dfury_watk3 =[ $w_attack3, ad_dfury_watk4 ] {ad_ai_charge(18);};
	QCPP_STATE(142.0f, G->ad_dfury_watk4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555352, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:368
void ad_dfury_watk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk4, 3);
	// void() ad_dfury_watk4 =[ $w_attack4, ad_dfury_watk5 ] {ad_ai_charge(18);};
	QCPP_STATE(143.0f, G->ad_dfury_watk5);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555356, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:369
void ad_dfury_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk5, 3);
	// void() ad_dfury_watk5 =[ $w_attack5, ad_dfury_watk6 ] {ad_ai_charge(18);ad_dfury_grunt_sound(ad_DFURY_SOUND_RUNSWING);};
	QCPP_STATE(144.0f, G->ad_dfury_watk6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555360, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->AID_LAVA_NAILS_;
	QCPP_CALL(555362, 1, qct::ad_dfury_grunt_sound);
}

// ad/ad_mon_dfury.qc:370
void ad_dfury_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk6, 3);
	// void() ad_dfury_watk6 =[ $w_attack6, ad_dfury_watk7 ] {ad_ai_charge(18);};
	QCPP_STATE(145.0f, G->ad_dfury_watk7);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555366, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:371
void ad_dfury_watk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk7, 3);
	// void() ad_dfury_watk7 =[ $w_attack7, ad_dfury_watk8 ] {ad_ai_charge(19);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(146.0f, G->ad_dfury_watk8);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(555370, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555372, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:372
void ad_dfury_watk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk8, 3);
	// void() ad_dfury_watk8 =[ $w_attack8, ad_dfury_watk9 ] {ad_ai_charge(22);ad_dfury_sword_sound();ad_ai_melee();};
	QCPP_STATE(147.0f, G->ad_dfury_watk9);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(555376, 1, qct::ad_ai_charge);
	QCPP_CALL(555377, 0, qct::ad_dfury_sword_sound);
	QCPP_CALL(555378, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:373
void ad_dfury_watk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk9, 3);
	// void() ad_dfury_watk9 =[ $w_attack9, ad_dfury_watk10] {ad_ai_charge(23);ad_ai_melee(); };
	QCPP_STATE(148.0f, G->ad_dfury_watk10);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(555382, 1, qct::ad_ai_charge);
	QCPP_CALL(555383, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:374
void ad_dfury_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk10, 3);
	// void() ad_dfury_watk10=[ $w_attack10,ad_dfury_watk11] {ad_ai_charge(21); ad_ai_melee();};
	QCPP_STATE(149.0f, G->ad_dfury_watk11);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(555387, 1, qct::ad_ai_charge);
	QCPP_CALL(555388, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:375
void ad_dfury_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk11, 3);
	// void() ad_dfury_watk11=[ $w_attack11,ad_dfury_watk12] {ad_ai_charge(19);};
	QCPP_STATE(150.0f, G->ad_dfury_watk12);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(555392, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:376
void ad_dfury_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk12, 3);
	// void() ad_dfury_watk12=[ $w_attack12,ad_dfury_watk13] {ad_ai_charge(19);};
	QCPP_STATE(151.0f, G->ad_dfury_watk13);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(555396, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:377
void ad_dfury_watk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk13, 3);
	// void() ad_dfury_watk13=[ $w_attack13,ad_dfury_watk14] {ad_ai_charge(18);};
	QCPP_STATE(152.0f, G->ad_dfury_watk14);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555400, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:378
void ad_dfury_watk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk14, 3);
	// void() ad_dfury_watk14=[ $w_attack14,ad_dfury_watk15] {ad_ai_charge(18);ad_dfury_grunt_sound(ad_DFURY_SOUND_OPTIONAL);};
	QCPP_STATE(153.0f, G->ad_dfury_watk15);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555404, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	QCPP_CALL(555406, 1, qct::ad_dfury_grunt_sound);
}

// ad/ad_mon_dfury.qc:379
void ad_dfury_watk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk15, 3);
	// void() ad_dfury_watk15=[ $w_attack15,ad_dfury_watk16] {ad_ai_charge(18);};
	QCPP_STATE(154.0f, G->ad_dfury_watk16);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(555410, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:380
void ad_dfury_watk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk16, 3);
	// void() ad_dfury_watk16=[ $w_attack16,ad_dfury_watk17] {ad_ai_charge(19);ad_dfury_sword_sound();ad_ai_melee();};
	QCPP_STATE(155.0f, G->ad_dfury_watk17);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(555414, 1, qct::ad_ai_charge);
	QCPP_CALL(555415, 0, qct::ad_dfury_sword_sound);
	QCPP_CALL(555416, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:381
void ad_dfury_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk17, 3);
	// void() ad_dfury_watk17=[ $w_attack17,ad_dfury_watk18] {ad_ai_charge(19); ad_monster_footstep(ad_FALSE); ad_ai_melee();};
	QCPP_STATE(156.0f, G->ad_dfury_watk18);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(555420, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555422, 1, qct::ad_monster_footstep);
	QCPP_CALL(555423, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:382
void ad_dfury_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk18, 3);
	// void() ad_dfury_watk18=[ $w_attack18,ad_dfury_watk19] {ad_ai_charge(21); ad_ai_melee();};
	QCPP_STATE(157.0f, G->ad_dfury_watk19);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(555427, 1, qct::ad_ai_charge);
	QCPP_CALL(555428, 0, qct::ad_ai_melee);
}

// ad/ad_mon_dfury.qc:383
void ad_dfury_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk19, 3);
	// void() ad_dfury_watk19=[ $w_attack19,ad_dfury_watk20] {ad_ai_charge(22);};
	QCPP_STATE(158.0f, G->ad_dfury_watk20);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(555432, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:384
void ad_dfury_watk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk20, 3);
	// void() ad_dfury_watk20=[ $w_attack20,ad_dfury_watk21] {ad_ai_charge(24);};
	QCPP_STATE(159.0f, G->ad_dfury_watk21);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(555436, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:385
void ad_dfury_watk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk21, 3);
	// void() ad_dfury_watk21=[ $w_attack21,ad_dfury_watk22] {ad_ai_charge(25);};
	QCPP_STATE(160.0f, G->ad_dfury_watk22);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(555440, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dfury.qc:386
void ad_dfury_watk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_watk22, 3);
	const Ent self = game::self ();
	int t0;
	// void() ad_dfury_watk22=[ $w_attack22,ad_dfury_run1 ] {ad_ai_charge(21);
	QCPP_STATE(161.0f, G->ad_dfury_run1);
	qc::ad_ai_charge(21.0f);
	// if (self.enemy.health > 0) {
	if (E(self->enemy)->health > 0.0f)
	{
		// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) self.think = ad_dfury_rswing3;
		t0 = QI(qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_rswing3);
			// };
			return;
		}
		// else if (ad_ai_checkmelee(ad_MONAI_JUMPFURYNEAR,ad_FALSE)) self.think = ad_dfury_slice1;
		t0 = QI(qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_slice1);
			// };
			return;
		}
		// else if (random() < 0.3) self.think = ad_dfury_magic;
		t0 = QI(qbi::random() < 0.300000012f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_magic);
		}
		// };
	}
}

// ad/ad_mon_dfury.qc:398
void ad_dfury_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_melee, 5);
	const Ent self = game::self ();
	// if (self.enemy.flags & ad_FL_MONSTER) ad_dfury_smash1();
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_dfury_smash1();
		// };
		return;
	}
	// self.lip = self.ad_meleeattack;
	self.set (&qfields::lip, self->ad_meleeattack);
	// while (self.lip == self.ad_meleeattack) { self.lip = rint(random()*2); }
	for (;;)
	{
		frame.loop (4);
		if (!(self->lip == self->ad_meleeattack)) break;
		F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
		self.set (&qfields::lip, F(OFS_RETURN));
	}
	// self.ad_meleeattack = self.lip;
	self.set (&qfields::ad_meleeattack, self->lip);
	// if (self.ad_meleeattack == 0) ad_dfury_lswing1();   // Quick left
	if (self->ad_meleeattack == 0.0f)
	{
		qc::ad_dfury_lswing1();
		// };
		return;
	}
	// else if (self.ad_meleeattack == 1) ad_dfury_rswing1(); // Quick right
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_dfury_rswing1();
		// };
		return;
	}
	// else ad_dfury_smash1();        // Overhead smash
	qc::ad_dfury_smash1();
	// };
}

// ad/ad_mon_dfury.qc:418
void ad_dfury_magica_shot (float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica_shot, 2);
	const Ent self = game::self ();
	float ad_shotcount, t3;
	int t2;
	glm::vec3 ad_soffset, ad_dir, ad_offang, v0;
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
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// if (random() < 0.5) ad_shotcount = 2;
	t2 = QI(qbi::random() < 0.5f);
	if (t2)
	{
		ad_shotcount = 2.0f;
		// else ad_shotcount = 3;
	}
	else
	{
		ad_shotcount = 3.0f;
		// ad_offang = vectoangles (self.enemy.origin - self.origin);
	}
	ad_offang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - self->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;  // Arc offset
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_shotcount > 0.0f)) break;
		// ad_soffset = v_forward * 20 + v_up * random() * 20;
		v0 = G->v_forward * 20.0f;
		F(OFS_RETURN) = qbi::random();
		ad_soffset = v0 + ((G->v_up * F(OFS_RETURN)) * 20.0f);
		// if (!ad_visxray(self.enemy, ad_soffset, '0 0 0', ad_TRUE)) ad_soffset = ad_soffset + '0 0 24';
		t2 = QI(qc::ad_visxray(QI(self->enemy.bits ()), ad_soffset, glm::vec3(0.0f, 0.0f, 0.0f), G->TRUE_));
		if (!t2)
		{
			ad_soffset = ad_soffset + glm::vec3(0.0f, 0.0f, 24.0f);
		}
		// ad_soffset = self.origin + ad_soffset;
		ad_soffset = self->origin + ad_soffset;
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize(G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI(0.0f - ad_dir.z);
		t3 = qbi::random() - 0.5f;
		ad_dir.z = QF(t2) + (t3 * 0.100000001f);
		// self.ad_attack_speed = ad_SPEED_DFURYSPIKE + (ad_skill * ad_SPEED_DFURYSKILL) + random()*10;
		t2 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t3 = qbi::random() * 10.0f;
		t2 = QI(QF(t2) + t3);
		self.set (&qfields::ad_attack_speed, QF(t2));
		// ad_launch_projectile (ad_soffset, ad_dir, ad_CT_PROJ_FURY2, self.ad_attack_speed);
		qc::ad_launch_projectile(ad_soffset, ad_dir, G->ad_CT_PROJ_FURY2, self->ad_attack_speed);
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_dfury.qc:460
void ad_dfury_magicb_shot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb_shot, 2);
	const Ent self = game::self ();
	float ad_offset, ad_shotcount, t3;
	int t2;
	glm::vec3 ad_soffset, ad_dir, ad_offang, ad_avel, v0;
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
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// ad_offset = -4; ad_shotcount = 3;
	ad_offset = -4.0f;
	ad_shotcount = 3.0f;
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_shotcount > 0.0f)) break;
		// ad_offang = vectoangles (self.enemy.origin - self.origin);
		ad_offang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - self->origin);
		// ad_offang_y = ad_offang_y + ad_offset;
		ad_offang.y = ad_offang.y + ad_offset;
		// makevectors (ad_offang);
		QBUILTIN(qb::makevectors, ad_offang);
		// ad_soffset = v_forward * 20 + v_up * (5 + random() * 10);
		v0 = G->v_forward * 20.0f;
		t2 = QI(qbi::random() * 10.0f);
		ad_soffset = v0 + (G->v_up * (5.0f + QF(t2)));
		// if (!ad_visxray(self.enemy, ad_soffset, '0 0 0', ad_TRUE)) ad_soffset = ad_soffset + '0 0 24';
		t2 = QI(qc::ad_visxray(QI(self->enemy.bits ()), ad_soffset, glm::vec3(0.0f, 0.0f, 0.0f), G->TRUE_));
		if (!t2)
		{
			ad_soffset = ad_soffset + glm::vec3(0.0f, 0.0f, 24.0f);
		}
		// ad_soffset = self.origin + ad_soffset;
		ad_soffset = self->origin + ad_soffset;
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize(G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI(0.0f - ad_dir.z);
		t3 = qbi::random() - 0.5f;
		ad_dir.z = QF(t2) + (t3 * 0.100000001f);
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
		// self.ad_attack_speed = ad_SPEED_DFURYSPIKE + (ad_skill * ad_SPEED_DFURYSKILL) + random()*10;
		t2 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t3 = qbi::random() * 10.0f;
		t2 = QI(QF(t2) + t3);
		self.set (&qfields::ad_attack_speed, QF(t2));
		// ad_Launch_Missile (ad_soffset, ad_dir, ad_avel, ad_CT_PROJ_FURY1, self.ad_attack_speed );
		qc::ad_Launch_Missile(ad_soffset, ad_dir, ad_avel, G->ad_CT_PROJ_FURY1, self->ad_attack_speed);
		// ad_offset = ad_offset + 4;
		ad_offset = ad_offset + 4.0f;
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_dfury.qc:500
void ad_dfury_attachment_finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_finish, 3);
	const Ent self = game::self ();
	// if (self.state) {
	if (self->state != 0.0f)
	{
		// self.state = ad_FALSE;
		self.set (&qfields::state, 0.0f);
		// self.alpha = 0.1;
		self.set (&qfields::alpha, 0.100000001f);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	}
	// };
}

// ad/ad_mon_dfury.qc:510
void ad_dfury_attachment_setup (float ad_skincolor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_setup, 2);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_attachment && !self.ad_attachment.state) {
	t0 = self->ad_attachment.ofs ();
	if (t0)
	{
		t1 = QI(!E(self->ad_attachment)->state);
	}
	if (QF(t0) && QF(t1))
	{
		// self.ad_attachment.state = ad_TRUE;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// setmodel(self.ad_attachment, self.ad_weaponglow);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), self->ad_weaponglow.bits ());
		// self.ad_attachment.alpha = 0.1;
		Ent (self->ad_attachment).set (&qfields::alpha, 0.100000001f);
		// self.ad_attachment.skin = ad_skincolor;
		Ent (self->ad_attachment).set (&qfields::skin, ad_skincolor);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// self.ad_attachment.angles = self.angles;
		Ent (self->ad_attachment).set (&qfields::angles, self->angles);
		// self.ad_attachment.nextthink = time + 0.15;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.150000006f);
		// self.ad_attachment.think = ad_dfury_attachment_finish;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_dfury_attachment_finish);
	}
	// };
}

// ad/ad_mon_dfury.qc:525
void ad_dfury_attachment_update ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_update, 2);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_attachment && self.ad_attachment.state) {
	t0 = self->ad_attachment.ofs ();
	if (t0)
	{
		t1 = QI(E(self->ad_attachment)->state);
	}
	if (QF(t0) && QF(t1))
	{
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// self.ad_attachment.angles = self.angles;
		Ent (self->ad_attachment).set (&qfields::angles, self->angles);
		// self.ad_attachment.frame = self.frame;
		Ent (self->ad_attachment).set (&qfields::frame, self->frame);
		// self.ad_attachment.alpha = 0.3 + random()*0.7;
		t0 = self->ad_attachment.ofs ();
		t1 = QI(qbi::random() * 0.699999988f);
		Ent (t0).set (&qfields::alpha, 0.300000012f + QF(t1));
		// self.ad_attachment.nextthink = time + 0.15;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.150000006f);
		// self.ad_attachment.think = ad_dfury_attachment_finish;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_dfury_attachment_finish);
	}
	// };
}

// ad/ad_mon_dfury.qc:539
void ad_dfury_magica1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica1, 2);
	const Ent self = game::self ();
	// void() ad_dfury_magica1 =[ $magica2, ad_dfury_magica2 ] {ad_ai_face();self.ad_pain_finished = time + 2;};
	QCPP_STATE(196.0f, G->ad_dfury_magica2);
	qc::ad_ai_face();
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_dfury.qc:540
void ad_dfury_magica2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica2, 2);
	// void() ad_dfury_magica2 =[ $magica3, ad_dfury_magica3 ] {ad_ai_face();};
	QCPP_STATE(197.0f, G->ad_dfury_magica3);
	QCPP_CALL(555730, 0, qct::ad_ai_face);
}

// ad/ad_mon_dfury.qc:541
void ad_dfury_magica3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica3, 2);
	// void() ad_dfury_magica3 =[ $magica4, ad_dfury_magica4 ] {ad_ai_face();};
	QCPP_STATE(198.0f, G->ad_dfury_magica4);
	QCPP_CALL(555733, 0, qct::ad_ai_face);
}

// ad/ad_mon_dfury.qc:542
void ad_dfury_magica4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica4, 2);
	// void() ad_dfury_magica4 =[ $magica5, ad_dfury_magica5 ] {ad_ai_face();};
	QCPP_STATE(199.0f, G->ad_dfury_magica5);
	QCPP_CALL(555736, 0, qct::ad_ai_face);
}

// ad/ad_mon_dfury.qc:543
void ad_dfury_magica5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica5, 3);
	// void() ad_dfury_magica5 =[ $magica6, ad_dfury_magica6 ] {ad_ai_charge(2);ad_dfury_attachment_setup(0);};
	QCPP_STATE(200.0f, G->ad_dfury_magica6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555740, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(555742, 1, qct::ad_dfury_attachment_setup);
}

// ad/ad_mon_dfury.qc:544
void ad_dfury_magica6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica6, 3);
	// void() ad_dfury_magica6 =[ $magica7, ad_dfury_magica7 ] {ad_ai_charge(2);ad_dfury_attachment_update();};
	QCPP_STATE(201.0f, G->ad_dfury_magica7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555746, 1, qct::ad_ai_charge);
	QCPP_CALL(555747, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:545
void ad_dfury_magica7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica7, 3);
	// void() ad_dfury_magica7 =[ $magica8, ad_dfury_magica8 ] {ad_ai_charge(2);ad_dfury_attachment_update();};
	QCPP_STATE(202.0f, G->ad_dfury_magica8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555751, 1, qct::ad_ai_charge);
	QCPP_CALL(555752, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:546
void ad_dfury_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica8, 3);
	// void() ad_dfury_magica8 =[ $magica9, ad_dfury_magica9 ] {ad_ai_charge(2);ad_dfury_attachment_update();};
	QCPP_STATE(203.0f, G->ad_dfury_magica9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555756, 1, qct::ad_ai_charge);
	QCPP_CALL(555757, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:547
void ad_dfury_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica9, 3);
	// void() ad_dfury_magica9 =[ $magica10, ad_dfury_magica10] {ad_ai_charge(2);ad_dfury_attachment_update();};
	QCPP_STATE(204.0f, G->ad_dfury_magica10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555761, 1, qct::ad_ai_charge);
	QCPP_CALL(555762, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:548
void ad_dfury_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica10, 2);
	// void() ad_dfury_magica10 =[ $magica11, ad_dfury_magica11] {ad_dfury_attachment_update();ad_dfury_magica_shot(-3);};
	QCPP_STATE(205.0f, G->ad_dfury_magica11);
	QCPP_CALL(555765, 0, qct::ad_dfury_attachment_update);
	F(OFS_PARM0) = -3.0f;
	QCPP_CALL(555767, 1, qct::ad_dfury_magica_shot);
}

// ad/ad_mon_dfury.qc:549
void ad_dfury_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica11, 2);
	// void() ad_dfury_magica11 =[ $magica12, ad_dfury_magica12] {ad_dfury_attachment_update();ad_dfury_magica_shot(-1);};
	QCPP_STATE(206.0f, G->ad_dfury_magica12);
	QCPP_CALL(555770, 0, qct::ad_dfury_attachment_update);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(555772, 1, qct::ad_dfury_magica_shot);
}

// ad/ad_mon_dfury.qc:550
void ad_dfury_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica12, 2);
	// void() ad_dfury_magica12 =[ $magica13, ad_dfury_magica13] {ad_dfury_attachment_update();ad_dfury_magica_shot(0);};
	QCPP_STATE(207.0f, G->ad_dfury_magica13);
	QCPP_CALL(555775, 0, qct::ad_dfury_attachment_update);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(555777, 1, qct::ad_dfury_magica_shot);
}

// ad/ad_mon_dfury.qc:551
void ad_dfury_magica13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica13, 2);
	// void() ad_dfury_magica13 =[ $magica14, ad_dfury_magica14] {ad_dfury_attachment_update();ad_dfury_magica_shot(1);};
	QCPP_STATE(208.0f, G->ad_dfury_magica14);
	QCPP_CALL(555780, 0, qct::ad_dfury_attachment_update);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555782, 1, qct::ad_dfury_magica_shot);
}

// ad/ad_mon_dfury.qc:552
void ad_dfury_magica14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica14, 2);
	// void() ad_dfury_magica14 =[ $magica15, ad_dfury_magica15] {ad_dfury_attachment_update();ad_dfury_magica_shot(2);};
	QCPP_STATE(209.0f, G->ad_dfury_magica15);
	QCPP_CALL(555785, 0, qct::ad_dfury_attachment_update);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(555787, 1, qct::ad_dfury_magica_shot);
}

// ad/ad_mon_dfury.qc:553
void ad_dfury_magica15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica15, 2);
	// void() ad_dfury_magica15 =[ $magica16, ad_dfury_run1] {};
	QCPP_STATE(210.0f, G->ad_dfury_run1);
}

// ad/ad_mon_dfury.qc:558
void ad_dfury_magicb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb1, 5);
	const Ent self = game::self ();
	// void() ad_dfury_magicb1 =[ $magicb1, ad_dfury_magicb2 ] {self.ad_pain_finished = time + 2;};
	QCPP_STATE(211.0f, G->ad_dfury_magicb2);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_dfury.qc:559
void ad_dfury_magicb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb2, 2);
	// void() ad_dfury_magicb2 =[ $magicb2, ad_dfury_magicb3 ] {ad_ai_face();ad_dfury_attachment_setup(1);};
	QCPP_STATE(212.0f, G->ad_dfury_magicb3);
	QCPP_CALL(555797, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(555799, 1, qct::ad_dfury_attachment_setup);
}

// ad/ad_mon_dfury.qc:560
void ad_dfury_magicb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb3, 2);
	// void() ad_dfury_magicb3 =[ $magicb3, ad_dfury_magicb4 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(213.0f, G->ad_dfury_magicb4);
	QCPP_CALL(555802, 0, qct::ad_ai_face);
	QCPP_CALL(555803, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:561
void ad_dfury_magicb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb4, 2);
	// void() ad_dfury_magicb4 =[ $magicb4, ad_dfury_magicb5 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(214.0f, G->ad_dfury_magicb5);
	QCPP_CALL(555806, 0, qct::ad_ai_face);
	QCPP_CALL(555807, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:562
void ad_dfury_magicb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb5, 2);
	// void() ad_dfury_magicb5 =[ $magicb5, ad_dfury_magicb6 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(215.0f, G->ad_dfury_magicb6);
	QCPP_CALL(555810, 0, qct::ad_ai_face);
	QCPP_CALL(555811, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:563
void ad_dfury_magicb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb6, 2);
	// void() ad_dfury_magicb6 =[ $magicb6, ad_dfury_magicb7 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(216.0f, G->ad_dfury_magicb7);
	QCPP_CALL(555814, 0, qct::ad_ai_face);
	QCPP_CALL(555815, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:564
void ad_dfury_magicb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb7, 2);
	// void() ad_dfury_magicb7 =[ $magicb7, ad_dfury_magicb8 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(217.0f, G->ad_dfury_magicb8);
	QCPP_CALL(555818, 0, qct::ad_ai_face);
	QCPP_CALL(555819, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:565
void ad_dfury_magicb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb8, 2);
	// void() ad_dfury_magicb8 =[ $magicb8, ad_dfury_magicb9 ] {ad_ai_face();ad_dfury_attachment_update();};
	QCPP_STATE(218.0f, G->ad_dfury_magicb9);
	QCPP_CALL(555822, 0, qct::ad_ai_face);
	QCPP_CALL(555823, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:566
void ad_dfury_magicb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb9, 2);
	// void() ad_dfury_magicb9 =[ $magicb9, ad_dfury_magicb10] {ad_ai_face();ad_dfury_attachment_update();ad_dfury_magicb_shot();};
	QCPP_STATE(219.0f, G->ad_dfury_magicb10);
	QCPP_CALL(555826, 0, qct::ad_ai_face);
	QCPP_CALL(555827, 0, qct::ad_dfury_attachment_update);
	QCPP_CALL(555828, 0, qct::ad_dfury_magicb_shot);
}

// ad/ad_mon_dfury.qc:567
void ad_dfury_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb10, 2);
	// void() ad_dfury_magicb10 =[ $magicb10, ad_dfury_magicb11] {ad_dfury_attachment_update();};
	QCPP_STATE(220.0f, G->ad_dfury_magicb11);
	QCPP_CALL(555831, 0, qct::ad_dfury_attachment_update);
}

// ad/ad_mon_dfury.qc:568
void ad_dfury_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb11, 2);
	// void() ad_dfury_magicb11 =[ $magicb11, ad_dfury_magicb12] {};
	QCPP_STATE(221.0f, G->ad_dfury_magicb12);
}

// ad/ad_mon_dfury.qc:569
void ad_dfury_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb12, 2);
	// void() ad_dfury_magicb12 =[ $magicb12, ad_dfury_magicb13] {};
	QCPP_STATE(222.0f, G->ad_dfury_magicb13);
}

// ad/ad_mon_dfury.qc:570
void ad_dfury_magicb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb13, 2);
	// void() ad_dfury_magicb13 =[ $magica13, ad_dfury_run1] {};
	QCPP_STATE(207.0f, G->ad_dfury_run1);
}

// ad/ad_mon_dfury.qc:577
void ad_dfury_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magic, 1);
	const Ent self = game::self ();
	int t0;
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->cVR_OffHand);
	self.set (&qfields::ad_enemydist, F(OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_JUMPFURYNEAR) ad_dfury_magica1();
	if (self->ad_enemydist < G->MIN_CHARMER_DISTANCE_)
	{
		qc::ad_dfury_magica1();
		// };
		return;
	}
	// if (random() < 0.2) ad_dfury_magica1();
	t0 = QI(qbi::random() < 0.200000003f);
	if (t0)
	{
		qc::ad_dfury_magica1();
		// };
		return;
	}
	// else ad_dfury_magicb1();
	qc::ad_dfury_magicb1();
	// };
}

// ad/ad_mon_dfury.qc:588
void ad_dfury_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painA1, 2);
	// void() ad_dfury_painA1 =[ $painA1,  ad_dfury_painA2 ] {};
	QCPP_STATE(90.0f, G->ad_dfury_painA2);
}

// ad/ad_mon_dfury.qc:589
void ad_dfury_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painA2, 2);
	// void() ad_dfury_painA2 =[ $painA2,  ad_dfury_painA3 ] {};
	QCPP_STATE(91.0f, G->ad_dfury_painA3);
}

// ad/ad_mon_dfury.qc:590
void ad_dfury_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painA3, 2);
	// void() ad_dfury_painA3 =[ $painA3,  ad_dfury_painA4 ] {};
	QCPP_STATE(92.0f, G->ad_dfury_painA4);
}

// ad/ad_mon_dfury.qc:591
void ad_dfury_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painA4, 2);
	// void() ad_dfury_painA4 =[ $painA4,  ad_dfury_painA5 ] {};
	QCPP_STATE(93.0f, G->ad_dfury_painA5);
}

// ad/ad_mon_dfury.qc:592
void ad_dfury_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painA5, 2);
	// void() ad_dfury_painA5 =[ $painA5,  ad_dfury_run1 ] {};
	QCPP_STATE(94.0f, G->ad_dfury_run1);
}

// ad/ad_mon_dfury.qc:595
void ad_dfury_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD1, 2);
	// void() ad_dfury_painD1 =[ $painD1,  ad_dfury_painD2 ] {};
	QCPP_STATE(95.0f, G->ad_dfury_painD2);
}

// ad/ad_mon_dfury.qc:596
void ad_dfury_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD2, 2);
	// void() ad_dfury_painD2 =[ $painD2,  ad_dfury_painD3 ] {};
	QCPP_STATE(96.0f, G->ad_dfury_painD3);
}

// ad/ad_mon_dfury.qc:597
void ad_dfury_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD3, 2);
	// void() ad_dfury_painD3 =[ $painD3,  ad_dfury_painD4 ] {};
	QCPP_STATE(97.0f, G->ad_dfury_painD4);
}

// ad/ad_mon_dfury.qc:598
void ad_dfury_painD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD4, 3);
	// void() ad_dfury_painD4 =[ $painD4,  ad_dfury_painD5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(98.0f, G->ad_dfury_painD5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555877, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:599
void ad_dfury_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD5, 2);
	// void() ad_dfury_painD5 =[ $painD5,  ad_dfury_painD6 ] {};
	QCPP_STATE(99.0f, G->ad_dfury_painD6);
}

// ad/ad_mon_dfury.qc:600
void ad_dfury_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD6, 2);
	// void() ad_dfury_painD6 =[ $painD6,  ad_dfury_painD7 ] {};
	QCPP_STATE(100.0f, G->ad_dfury_painD7);
}

// ad/ad_mon_dfury.qc:601
void ad_dfury_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD7, 2);
	// void() ad_dfury_painD7 =[ $painD7,  ad_dfury_painD8 ] {};
	QCPP_STATE(101.0f, G->ad_dfury_painD8);
}

// ad/ad_mon_dfury.qc:602
void ad_dfury_painD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD8, 3);
	// void() ad_dfury_painD8 =[ $painD8,  ad_dfury_painD9 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(102.0f, G->ad_dfury_painD9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(555887, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dfury.qc:603
void ad_dfury_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD9, 2);
	// void() ad_dfury_painD9 =[ $painD9,  ad_dfury_painD10 ] {};
	QCPP_STATE(103.0f, G->ad_dfury_painD10);
}

// ad/ad_mon_dfury.qc:604
void ad_dfury_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD10, 2);
	// void() ad_dfury_painD10 =[ $painD10,  ad_dfury_painD11 ] {};
	QCPP_STATE(104.0f, G->ad_dfury_painD11);
}

// ad/ad_mon_dfury.qc:605
void ad_dfury_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_painD11, 2);
	// void() ad_dfury_painD11 =[ $painD11,  ad_dfury_run1 ] {};
	QCPP_STATE(105.0f, G->ad_dfury_run1);
}

// ad/ad_mon_dfury.qc:609
void ad_dfury_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.9) ad_dfury_painA1 ();  // classic, body recoil
			t0 = qbi::random() < 0.899999976f;
			if (QI(t0))
			{
				qc::ad_dfury_painA1();
				// else {
				goto s555929;
			}
			// ad_dfury_painD1 ();      // Cool stumble
			qc::ad_dfury_painD1();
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
			// ad_dfury_painD1 ();
			qc::ad_dfury_painD1();
		}
		// };
	}
s555929:
}

// ad/ad_mon_dfury.qc:634
void ad_dfury_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die1, 3);
	// void() ad_dfury_die1 =[ $death2, ad_dfury_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(225.0f, G->ad_dfury_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(555932, 1, qct::ad_ai_forward);
}

// ad/ad_mon_dfury.qc:635
void ad_dfury_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die2, 2);
	// void() ad_dfury_die2 =[ $death3, ad_dfury_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(226.0f, G->ad_dfury_die3);
	QCPP_CALL(555935, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(555937, 1, qct::ad_ai_forward);
}

// ad/ad_mon_dfury.qc:636
void ad_dfury_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die3, 2);
	// void() ad_dfury_die3 =[ $death4, ad_dfury_die4 ] {ad_monster_check_gib();
	QCPP_STATE(227.0f, G->ad_dfury_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward(7.0f);
}

// ad/ad_mon_dfury.qc:638
void ad_dfury_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die4, 2);
	// void() ad_dfury_die4 =[ $death5, ad_dfury_die5 ] {};
	QCPP_STATE(228.0f, G->ad_dfury_die5);
}

// ad/ad_mon_dfury.qc:639
void ad_dfury_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die5, 2);
	// void() ad_dfury_die5 =[ $death6, ad_dfury_die6 ] {};
	QCPP_STATE(229.0f, G->ad_dfury_die6);
}

// ad/ad_mon_dfury.qc:640
void ad_dfury_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die6, 7);
	// void() ad_dfury_die6 =[ $death7, ad_dfury_die7 ] {
	QCPP_STATE(230.0f, G->ad_dfury_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(555956, 5, qct::sound);
}

// ad/ad_mon_dfury.qc:642
void ad_dfury_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die7, 2);
	// void() ad_dfury_die7 =[ $death8, ad_dfury_die8 ] {};
	QCPP_STATE(231.0f, G->ad_dfury_die8);
}

// ad/ad_mon_dfury.qc:643
void ad_dfury_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die8, 3);
	// void() ad_dfury_die8 =[ $death9, ad_dfury_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(232.0f, G->ad_dfury_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(555962, 1, qct::ad_ai_forward);
}

// ad/ad_mon_dfury.qc:644
void ad_dfury_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die9, 3);
	// void() ad_dfury_die9 =[ $death10, ad_dfury_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(233.0f, G->ad_dfury_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(555966, 1, qct::ad_ai_forward);
}

// ad/ad_mon_dfury.qc:645
void ad_dfury_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die10, 2);
	// void() ad_dfury_die10 =[ $death11, ad_dfury_die11 ] {};
	QCPP_STATE(234.0f, G->ad_dfury_die11);
}

// ad/ad_mon_dfury.qc:646
void ad_dfury_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die11, 2);
	// void() ad_dfury_die11 =[ $death12, ad_dfury_die12 ] {};
	QCPP_STATE(235.0f, G->ad_dfury_die12);
}

// ad/ad_mon_dfury.qc:647
void ad_dfury_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die12, 2);
	// void() ad_dfury_die12 =[ $death13, ad_dfury_die13 ] {};
	QCPP_STATE(236.0f, G->ad_dfury_die13);
}

// ad/ad_mon_dfury.qc:648
void ad_dfury_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die13, 2);
	// void() ad_dfury_die13 =[ $death14, ad_dfury_die14 ] {};
	QCPP_STATE(237.0f, G->ad_dfury_die14);
}

// ad/ad_mon_dfury.qc:649
void ad_dfury_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die14, 7);
	// void() ad_dfury_die14 =[ $death15, ad_dfury_die15 ] {
	QCPP_STATE(238.0f, G->ad_dfury_die15);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(555982, 5, qct::sound);
}

// ad/ad_mon_dfury.qc:651
void ad_dfury_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die15, 2);
	// void() ad_dfury_die15 =[ $death16, ad_dfury_die16 ] {ad_monster_death_postcheck();};
	QCPP_STATE(239.0f, G->ad_dfury_die16);
	QCPP_CALL(555985, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_dfury.qc:652
void ad_dfury_die16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die16, 2);
	// void() ad_dfury_die16 =[ $death17, ad_dfury_die16 ] {ad_monster_deadbody_check();};
	QCPP_STATE(240.0f, G->ad_dfury_die16);
	QCPP_CALL(555988, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_dfury.qc:655
void ad_dfury_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb1, 2);
	// void() ad_dfury_dieb1 =[ $deathb1, ad_dfury_dieb2 ] {};
	QCPP_STATE(241.0f, G->ad_dfury_dieb2);
}

// ad/ad_mon_dfury.qc:656
void ad_dfury_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb2, 2);
	// void() ad_dfury_dieb2 =[ $deathb2, ad_dfury_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(242.0f, G->ad_dfury_dieb3);
	QCPP_CALL(555993, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_dfury.qc:657
void ad_dfury_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb3, 2);
	// void() ad_dfury_dieb3 =[ $deathb3, ad_dfury_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(243.0f, G->ad_dfury_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dfury.qc:659
void ad_dfury_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb4, 2);
	// void() ad_dfury_dieb4 =[ $deathb4, ad_dfury_dieb5 ] {};
	QCPP_STATE(244.0f, G->ad_dfury_dieb5);
}

// ad/ad_mon_dfury.qc:660
void ad_dfury_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb5, 2);
	// void() ad_dfury_dieb5 =[ $deathb5, ad_dfury_dieb6 ] {};
	QCPP_STATE(245.0f, G->ad_dfury_dieb6);
}

// ad/ad_mon_dfury.qc:661
void ad_dfury_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb6, 7);
	// void() ad_dfury_dieb6 =[ $deathb6, ad_dfury_dieb7 ] {
	QCPP_STATE(246.0f, G->ad_dfury_dieb7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(556010, 5, qct::sound);
}

// ad/ad_mon_dfury.qc:663
void ad_dfury_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb7, 2);
	// void() ad_dfury_dieb7 =[ $deathb7, ad_dfury_dieb8 ] {};
	QCPP_STATE(247.0f, G->ad_dfury_dieb8);
}

// ad/ad_mon_dfury.qc:664
void ad_dfury_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb8, 2);
	// void() ad_dfury_dieb8 =[ $deathb8, ad_dfury_dieb9 ] {};
	QCPP_STATE(248.0f, G->ad_dfury_dieb9);
}

// ad/ad_mon_dfury.qc:665
void ad_dfury_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb9, 2);
	// void() ad_dfury_dieb9 =[ $deathb9, ad_dfury_dieb10] {};
	QCPP_STATE(249.0f, G->ad_dfury_dieb10);
}

// ad/ad_mon_dfury.qc:666
void ad_dfury_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb10, 2);
	// void() ad_dfury_dieb10=[ $deathb10, ad_dfury_dieb11] {};
	QCPP_STATE(250.0f, G->ad_dfury_dieb11);
}

// ad/ad_mon_dfury.qc:667
void ad_dfury_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb11, 2);
	// void() ad_dfury_dieb11=[ $deathb11, ad_dfury_dieb12] {};
	QCPP_STATE(251.0f, G->ad_dfury_dieb12);
}

// ad/ad_mon_dfury.qc:668
void ad_dfury_dieb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb12, 2);
	// void() ad_dfury_dieb12=[ $deathb12, ad_dfury_dieb13] {};
	QCPP_STATE(252.0f, G->ad_dfury_dieb13);
}

// ad/ad_mon_dfury.qc:669
void ad_dfury_dieb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb13, 2);
	// void() ad_dfury_dieb13=[ $deathb13, ad_dfury_dieb14] {ad_monster_death_postcheck();};
	QCPP_STATE(253.0f, G->ad_dfury_dieb14);
	QCPP_CALL(556025, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_dfury.qc:670
void ad_dfury_dieb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_dieb14, 2);
	// void() ad_dfury_dieb14=[ $deathb14, ad_dfury_dieb14] {ad_monster_deadbody_check();};
	QCPP_STATE(254.0f, G->ad_dfury_dieb14);
	QCPP_CALL(556028, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_dfury.qc:674
void ad_dfury_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "hknight/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dfury_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dfury_die1();
			// };
			return;
		}
		// else ad_dfury_dieb1 ();
		qc::ad_dfury_dieb1();
	}
	// };
}

// ad/ad_mon_dfury.qc:688
void ad_dfury_sword_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_sword_sound, 1);
	const Ent self = game::self ();
	// self.ad_weaponstate = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::ad_weaponstate, F(OFS_RETURN));
	// if (self.ad_weaponstate < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.25f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.5f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.75f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dfury.qc:698
void ad_dfury_grunt_sound (float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_grunt_sound, 2);
	const Ent self = game::self ();
	float t0;
	// if (ad_soundtype == ad_DFURY_SOUND_PULLAPART)
	if (ad_soundtype == G->TRUE_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68930, "dknight/dfury_grunt3.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DFURY_SOUND_OVERSMASH)
	if (ad_soundtype == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68931, "dknight/dfury_grunt4.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DFURY_SOUND_JUMP)
	if (ad_soundtype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_leap.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68932, "dknight/dfury_leap.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (ad_soundtype == ad_DFURY_SOUND_OPTIONAL && random() < 0.8) return;
	if (ad_soundtype == G->QVR_HS_RIGHT_HIP_HOLSTER_ && qbi::random() < 0.800000012f)
	{
		return;
	}
	// self.ad_weaponstate = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::ad_weaponstate, F(OFS_RETURN));
	// self.ad_weaponswitch = 0.6 + random()*0.4;
	t0 = qbi::random() * 0.400000006f;
	self.set (&qfields::ad_weaponswitch, 0.600000024f + t0);
	// if (self.ad_weaponstate < 0.25) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt1.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.25f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68933, "dknight/dfury_grunt1.wav"), self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.5) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt2.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.5f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68934, "dknight/dfury_grunt2.wav"), self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.75) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.75f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68930, "dknight/dfury_grunt3.wav"), self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68931, "dknight/dfury_grunt4.wav"), self->ad_weaponswitch, G->TRUE_);
	// };
}

// ad/ad_mon_dfury.qc:720
void ad_monster_dfury ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dfury, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dfury.mdl";    // New death knight model
	self.set (&qfields::mdl, game::Str (QSTR(68935, "progs/mon_dfury.mdl")));
	// self.ad_headmdl = "progs/h_dfury.mdl";    // Matching head
	self.set (&qfields::ad_headmdl, game::Str (QSTR(68936, "progs/h_dfury.mdl")));
	// self.ad_weaponglow = "progs/mon_dfury_glow.mdl"; // Weapon glow effect
	self.set (&qfields::ad_weaponglow, game::Str (QSTR(68937, "progs/mon_dfury_glow.mdl")));
	// self.ad_gib1mdl = "progs/w_dfurysword1.mdl";  // Unique sword L
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68938, "progs/w_dfurysword1.mdl")));
	// self.ad_gib2mdl = "progs/w_dfurysword2.mdl";  // Unique sword R
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(68939, "progs/w_dfurysword2.mdl")));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(68456, "progs/gib_knfoot_r.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_weaponglow);  // Glowing magical swords
	QBUILTIN(qb::precache_model, self->ad_weaponglow.bits ());
	// precache_model (ad_MODEL_PROJ_FURY1); // Vore spike ball with smoke trail
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FURY1);
	// precache_model (ad_MODEL_PROJ_FURY2); // Wizard spit with smoke trail
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FURY2);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// self.ad_gib3skin = 2;
	self.set (&qfields::ad_gib3skin, 2.0f);
	// self.ad_gib1sound = self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, G->IID_ANTIGRAV_);
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(55566, "hknight/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound ("hknight/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55562, "hknight/death1.wav"));
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(55563, "hknight/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound ("hknight/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// self.ad_sight_sound = "dknight/dfury_sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(68940, "dknight/dfury_sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY2;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY2));
	// precache_sound (self.ad_meleehitsound);
	QBUILTIN(qb::precache_sound, self->ad_meleehitsound.bits ());
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// precache_sound ("dknight/dfury_grunt1.wav");
	QBUILTIN(qb::precache_sound, QSTR(68933, "dknight/dfury_grunt1.wav"));
	// precache_sound ("dknight/dfury_grunt2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68934, "dknight/dfury_grunt2.wav"));
	// precache_sound ("dknight/dfury_grunt3.wav");
	QBUILTIN(qb::precache_sound, QSTR(68930, "dknight/dfury_grunt3.wav"));
	// precache_sound ("dknight/dfury_grunt4.wav");
	QBUILTIN(qb::precache_sound, QSTR(68931, "dknight/dfury_grunt4.wav"));
	// precache_sound ("dknight/dfury_leap.wav");
	QBUILTIN(qb::precache_sound, QSTR(68932, "dknight/dfury_leap.wav"));
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHALGRN);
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
	// if (self.health < 1) self.health = 400;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -50;
	self.set (&qfields::ad_gibhealth, -50.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 80;
	self.set (&qfields::ad_pain_flinch, 80.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // 2x infighting dmg
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_meleeoffset = '24 0 16';  // Jump attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3(24.0f, 0.0f, 16.0f));
	// self.ad_attack_offset = '20 0 10';  // Average of both attacks
	self.set (&qfields::ad_attack_offset, glm::vec3(20.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was sliced by a Fury Knight\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(68947, " was sliced by a Fury Knight\n")));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 250';
	t0 = qc::ad_CheckZeroVector(self->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3(500.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPFURYNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 556301, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPFURYFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 556307, G->VR_BUZZ_FLING_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DFuryCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DFuryCheckAttack);
	// self.ad_th_stand = ad_dfury_standL1;
	self.set (&qfields::ad_th_stand, G->ad_dfury_standL1);
	// self.ad_th_walk = ad_dfury_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dfury_walk1);
	// self.ad_th_run = ad_dfury_run1;
	self.set (&qfields::ad_th_run, G->ad_dfury_run1);
	// self.ad_th_melee = ad_dfury_melee;
	self.set (&qfields::ad_th_melee, G->ad_dfury_melee);
	// self.ad_th_missile = ad_dfury_magic;
	self.set (&qfields::ad_th_missile, G->ad_dfury_magic);
	// self.ad_th_pain = ad_dfury_pain;
	self.set (&qfields::ad_th_pain, G->ad_dfury_pain);
	// self.ad_th_die = ad_dfury_die;
	self.set (&qfields::ad_th_die, G->ad_dfury_die);
	// self.ad_th_jump = ad_dfury_lunge1;
	self.set (&qfields::ad_th_jump, G->ad_dfury_lunge1);
	// self.ad_th_jumpexit = ad_dfury_lunge9;
	self.set (&qfields::ad_th_jumpexit, G->ad_dfury_lunge9);
	// self.ad_th_charge = ad_dfury_watk1;
	self.set (&qfields::ad_th_charge, G->ad_dfury_watk1);
	// self.ad_th_slide = ad_dfury_slice1;
	self.set (&qfields::ad_th_slide, G->ad_dfury_slice1);
	// self.ad_meleeattack = rint(random()*5);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 5.0f);
	self.set (&qfields::ad_meleeattack, F(OFS_RETURN));
	// self.ad_weaponswitch = time + 5;
	self.set (&qfields::ad_weaponswitch, G->time + 5.0f);
	// self.ad_classtype = ad_CT_MONDFURY;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDFURY);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_attachment = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
	// self.ad_attachment.owner = self;
	Ent (self->ad_attachment).set (&qfields::owner, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
	Ent (self->ad_attachment).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dfury_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB1 ();
	QCPP_DONEG();
}
void ad_dfury_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB2 ();
	QCPP_DONEG();
}
void ad_dfury_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB3 ();
	QCPP_DONEG();
}
void ad_dfury_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB4 ();
	QCPP_DONEG();
}
void ad_dfury_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB5 ();
	QCPP_DONEG();
}
void ad_dfury_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB6 ();
	QCPP_DONEG();
}
void ad_dfury_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB7 ();
	QCPP_DONEG();
}
void ad_dfury_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB8 ();
	QCPP_DONEG();
}
void ad_dfury_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB9 ();
	QCPP_DONEG();
}
void ad_dfury_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB10 ();
	QCPP_DONEG();
}
void ad_dfury_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB11 ();
	QCPP_DONEG();
}
void ad_dfury_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standB12 ();
	QCPP_DONEG();
}
void ad_dfury_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC1 ();
	QCPP_DONEG();
}
void ad_dfury_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC2 ();
	QCPP_DONEG();
}
void ad_dfury_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC3 ();
	QCPP_DONEG();
}
void ad_dfury_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC4 ();
	QCPP_DONEG();
}
void ad_dfury_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC5 ();
	QCPP_DONEG();
}
void ad_dfury_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC6 ();
	QCPP_DONEG();
}
void ad_dfury_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC7 ();
	QCPP_DONEG();
}
void ad_dfury_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC8 ();
	QCPP_DONEG();
}
void ad_dfury_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC9 ();
	QCPP_DONEG();
}
void ad_dfury_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC10 ();
	QCPP_DONEG();
}
void ad_dfury_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC11 ();
	QCPP_DONEG();
}
void ad_dfury_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC12 ();
	QCPP_DONEG();
}
void ad_dfury_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC13 ();
	QCPP_DONEG();
}
void ad_dfury_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC14 ();
	QCPP_DONEG();
}
void ad_dfury_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC15 ();
	QCPP_DONEG();
}
void ad_dfury_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC16 ();
	QCPP_DONEG();
}
void ad_dfury_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC17 ();
	QCPP_DONEG();
}
void ad_dfury_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC18 ();
	QCPP_DONEG();
}
void ad_dfury_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC19 ();
	QCPP_DONEG();
}
void ad_dfury_standC20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standC20 ();
	QCPP_DONEG();
}
void ad_dfury_standRL1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL1 ();
	QCPP_DONEG();
}
void ad_dfury_standRL2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL2 ();
	QCPP_DONEG();
}
void ad_dfury_standRL3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL3 ();
	QCPP_DONEG();
}
void ad_dfury_standRL4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL4 ();
	QCPP_DONEG();
}
void ad_dfury_standRL5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL5 ();
	QCPP_DONEG();
}
void ad_dfury_standRL6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL6 ();
	QCPP_DONEG();
}
void ad_dfury_standRL7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standRL7 ();
	QCPP_DONEG();
}
void ad_dfury_standR1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR1 ();
	QCPP_DONEG();
}
void ad_dfury_standR2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR2 ();
	QCPP_DONEG();
}
void ad_dfury_standR3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR3 ();
	QCPP_DONEG();
}
void ad_dfury_standR4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR4 ();
	QCPP_DONEG();
}
void ad_dfury_standR5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR5 ();
	QCPP_DONEG();
}
void ad_dfury_standR6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR6 ();
	QCPP_DONEG();
}
void ad_dfury_standR7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR7 ();
	QCPP_DONEG();
}
void ad_dfury_standR8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR8 ();
	QCPP_DONEG();
}
void ad_dfury_standR9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR9 ();
	QCPP_DONEG();
}
void ad_dfury_standR10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR10 ();
	QCPP_DONEG();
}
void ad_dfury_standR11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR11 ();
	QCPP_DONEG();
}
void ad_dfury_standR12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standR12 ();
	QCPP_DONEG();
}
void ad_dfury_standLR1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR1 ();
	QCPP_DONEG();
}
void ad_dfury_standLR2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR2 ();
	QCPP_DONEG();
}
void ad_dfury_standLR3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR3 ();
	QCPP_DONEG();
}
void ad_dfury_standLR4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR4 ();
	QCPP_DONEG();
}
void ad_dfury_standLR5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR5 ();
	QCPP_DONEG();
}
void ad_dfury_standLR6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR6 ();
	QCPP_DONEG();
}
void ad_dfury_standLR7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standLR7 ();
	QCPP_DONEG();
}
void ad_dfury_standL1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL1 ();
	QCPP_DONEG();
}
void ad_dfury_standL2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL2 ();
	QCPP_DONEG();
}
void ad_dfury_standL3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL3 ();
	QCPP_DONEG();
}
void ad_dfury_standL4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL4 ();
	QCPP_DONEG();
}
void ad_dfury_standL5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL5 ();
	QCPP_DONEG();
}
void ad_dfury_standL6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL6 ();
	QCPP_DONEG();
}
void ad_dfury_standL7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL7 ();
	QCPP_DONEG();
}
void ad_dfury_standL8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL8 ();
	QCPP_DONEG();
}
void ad_dfury_standL9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL9 ();
	QCPP_DONEG();
}
void ad_dfury_standL10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL10 ();
	QCPP_DONEG();
}
void ad_dfury_standL11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL11 ();
	QCPP_DONEG();
}
void ad_dfury_standL12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_standL12 ();
	QCPP_DONEG();
}
void ad_dfury_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk1 ();
	QCPP_DONEG();
}
void ad_dfury_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk2 ();
	QCPP_DONEG();
}
void ad_dfury_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk3 ();
	QCPP_DONEG();
}
void ad_dfury_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk4 ();
	QCPP_DONEG();
}
void ad_dfury_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk5 ();
	QCPP_DONEG();
}
void ad_dfury_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk6 ();
	QCPP_DONEG();
}
void ad_dfury_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk7 ();
	QCPP_DONEG();
}
void ad_dfury_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk8 ();
	QCPP_DONEG();
}
void ad_dfury_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk9 ();
	QCPP_DONEG();
}
void ad_dfury_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk10 ();
	QCPP_DONEG();
}
void ad_dfury_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk11 ();
	QCPP_DONEG();
}
void ad_dfury_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk12 ();
	QCPP_DONEG();
}
void ad_dfury_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk13 ();
	QCPP_DONEG();
}
void ad_dfury_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_walk14 ();
	QCPP_DONEG();
}
void ad_dfury_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run1 ();
	QCPP_DONEG();
}
void ad_dfury_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run2 ();
	QCPP_DONEG();
}
void ad_dfury_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run3 ();
	QCPP_DONEG();
}
void ad_dfury_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run4 ();
	QCPP_DONEG();
}
void ad_dfury_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run5 ();
	QCPP_DONEG();
}
void ad_dfury_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_run6 ();
	QCPP_DONEG();
}
void ad_dfury_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice1 ();
	QCPP_DONEG();
}
void ad_dfury_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice2 ();
	QCPP_DONEG();
}
void ad_dfury_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice3 ();
	QCPP_DONEG();
}
void ad_dfury_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice4 ();
	QCPP_DONEG();
}
void ad_dfury_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice5 ();
	QCPP_DONEG();
}
void ad_dfury_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice6 ();
	QCPP_DONEG();
}
void ad_dfury_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice7 ();
	QCPP_DONEG();
}
void ad_dfury_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice8 ();
	QCPP_DONEG();
}
void ad_dfury_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice9 ();
	QCPP_DONEG();
}
void ad_dfury_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice10 ();
	QCPP_DONEG();
}
void ad_dfury_slice11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_slice11 ();
	QCPP_DONEG();
}
void ad_dfury_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash1 ();
	QCPP_DONEG();
}
void ad_dfury_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash2 ();
	QCPP_DONEG();
}
void ad_dfury_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash3 ();
	QCPP_DONEG();
}
void ad_dfury_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash4 ();
	QCPP_DONEG();
}
void ad_dfury_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash5 ();
	QCPP_DONEG();
}
void ad_dfury_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash6 ();
	QCPP_DONEG();
}
void ad_dfury_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash7 ();
	QCPP_DONEG();
}
void ad_dfury_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash8 ();
	QCPP_DONEG();
}
void ad_dfury_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash9 ();
	QCPP_DONEG();
}
void ad_dfury_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash10 ();
	QCPP_DONEG();
}
void ad_dfury_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_smash11 ();
	QCPP_DONEG();
}
void ad_dfury_rswing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing1 ();
	QCPP_DONEG();
}
void ad_dfury_rswing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing3 ();
	QCPP_DONEG();
}
void ad_dfury_rswing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing4 ();
	QCPP_DONEG();
}
void ad_dfury_rswing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing5 ();
	QCPP_DONEG();
}
void ad_dfury_rswing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing6 ();
	QCPP_DONEG();
}
void ad_dfury_rswing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing7 ();
	QCPP_DONEG();
}
void ad_dfury_rswing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_rswing8 ();
	QCPP_DONEG();
}
void ad_dfury_lswing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing1 ();
	QCPP_DONEG();
}
void ad_dfury_lswing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing3 ();
	QCPP_DONEG();
}
void ad_dfury_lswing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing4 ();
	QCPP_DONEG();
}
void ad_dfury_lswing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing5 ();
	QCPP_DONEG();
}
void ad_dfury_lswing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing6 ();
	QCPP_DONEG();
}
void ad_dfury_lswing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing7 ();
	QCPP_DONEG();
}
void ad_dfury_lswing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lswing8 ();
	QCPP_DONEG();
}
void ad_dfury_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_JumpTouch ();
	QCPP_DONEG();
}
void ad_dfury_lunge1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge1 ();
	QCPP_DONEG();
}
void ad_dfury_lunge2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge2 ();
	QCPP_DONEG();
}
void ad_dfury_lunge3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge3 ();
	QCPP_DONEG();
}
void ad_dfury_lunge4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge4 ();
	QCPP_DONEG();
}
void ad_dfury_lunge5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge5 ();
	QCPP_DONEG();
}
void ad_dfury_lunge6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge6 ();
	QCPP_DONEG();
}
void ad_dfury_lunge7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge7 ();
	QCPP_DONEG();
}
void ad_dfury_lunge8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge8 ();
	QCPP_DONEG();
}
void ad_dfury_lunge9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge9 ();
	QCPP_DONEG();
}
void ad_dfury_lunge10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge10 ();
	QCPP_DONEG();
}
void ad_dfury_lunge11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge11 ();
	QCPP_DONEG();
}
void ad_dfury_lunge12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge12 ();
	QCPP_DONEG();
}
void ad_dfury_lunge13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge13 ();
	QCPP_DONEG();
}
void ad_dfury_lunge14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge14 ();
	QCPP_DONEG();
}
void ad_dfury_lunge15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_lunge15 ();
	QCPP_DONEG();
}
void ad_dfury_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk1 ();
	QCPP_DONEG();
}
void ad_dfury_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk3 ();
	QCPP_DONEG();
}
void ad_dfury_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk4 ();
	QCPP_DONEG();
}
void ad_dfury_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk5 ();
	QCPP_DONEG();
}
void ad_dfury_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk6 ();
	QCPP_DONEG();
}
void ad_dfury_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk7 ();
	QCPP_DONEG();
}
void ad_dfury_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk8 ();
	QCPP_DONEG();
}
void ad_dfury_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk9 ();
	QCPP_DONEG();
}
void ad_dfury_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk10 ();
	QCPP_DONEG();
}
void ad_dfury_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk11 ();
	QCPP_DONEG();
}
void ad_dfury_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk12 ();
	QCPP_DONEG();
}
void ad_dfury_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk13 ();
	QCPP_DONEG();
}
void ad_dfury_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk14 ();
	QCPP_DONEG();
}
void ad_dfury_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk15 ();
	QCPP_DONEG();
}
void ad_dfury_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk16 ();
	QCPP_DONEG();
}
void ad_dfury_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk17 ();
	QCPP_DONEG();
}
void ad_dfury_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk18 ();
	QCPP_DONEG();
}
void ad_dfury_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk19 ();
	QCPP_DONEG();
}
void ad_dfury_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk20 ();
	QCPP_DONEG();
}
void ad_dfury_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk21 ();
	QCPP_DONEG();
}
void ad_dfury_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_watk22 ();
	QCPP_DONEG();
}
void ad_dfury_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_melee ();
	QCPP_DONEG();
}
void ad_dfury_magica_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica_shot (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_dfury_magicb_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb_shot ();
	QCPP_DONEG();
}
void ad_dfury_attachment_finish ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_attachment_finish ();
	QCPP_DONEG();
}
void ad_dfury_attachment_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_attachment_setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_dfury_attachment_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_attachment_update ();
	QCPP_DONEG();
}
void ad_dfury_magica1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica1 ();
	QCPP_DONEG();
}
void ad_dfury_magica2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica2 ();
	QCPP_DONEG();
}
void ad_dfury_magica3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica3 ();
	QCPP_DONEG();
}
void ad_dfury_magica4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica4 ();
	QCPP_DONEG();
}
void ad_dfury_magica5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica5 ();
	QCPP_DONEG();
}
void ad_dfury_magica6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica6 ();
	QCPP_DONEG();
}
void ad_dfury_magica7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica7 ();
	QCPP_DONEG();
}
void ad_dfury_magica8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica8 ();
	QCPP_DONEG();
}
void ad_dfury_magica9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica9 ();
	QCPP_DONEG();
}
void ad_dfury_magica10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica10 ();
	QCPP_DONEG();
}
void ad_dfury_magica11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica11 ();
	QCPP_DONEG();
}
void ad_dfury_magica12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica12 ();
	QCPP_DONEG();
}
void ad_dfury_magica13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica13 ();
	QCPP_DONEG();
}
void ad_dfury_magica14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica14 ();
	QCPP_DONEG();
}
void ad_dfury_magica15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magica15 ();
	QCPP_DONEG();
}
void ad_dfury_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb1 ();
	QCPP_DONEG();
}
void ad_dfury_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb2 ();
	QCPP_DONEG();
}
void ad_dfury_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb3 ();
	QCPP_DONEG();
}
void ad_dfury_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb4 ();
	QCPP_DONEG();
}
void ad_dfury_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb5 ();
	QCPP_DONEG();
}
void ad_dfury_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb6 ();
	QCPP_DONEG();
}
void ad_dfury_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb7 ();
	QCPP_DONEG();
}
void ad_dfury_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb8 ();
	QCPP_DONEG();
}
void ad_dfury_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb9 ();
	QCPP_DONEG();
}
void ad_dfury_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb10 ();
	QCPP_DONEG();
}
void ad_dfury_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb11 ();
	QCPP_DONEG();
}
void ad_dfury_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb12 ();
	QCPP_DONEG();
}
void ad_dfury_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magicb13 ();
	QCPP_DONEG();
}
void ad_dfury_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_magic ();
	QCPP_DONEG();
}
void ad_dfury_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painA1 ();
	QCPP_DONEG();
}
void ad_dfury_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painA2 ();
	QCPP_DONEG();
}
void ad_dfury_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painA3 ();
	QCPP_DONEG();
}
void ad_dfury_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painA4 ();
	QCPP_DONEG();
}
void ad_dfury_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painA5 ();
	QCPP_DONEG();
}
void ad_dfury_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD1 ();
	QCPP_DONEG();
}
void ad_dfury_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD2 ();
	QCPP_DONEG();
}
void ad_dfury_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD3 ();
	QCPP_DONEG();
}
void ad_dfury_painD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD4 ();
	QCPP_DONEG();
}
void ad_dfury_painD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD5 ();
	QCPP_DONEG();
}
void ad_dfury_painD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD6 ();
	QCPP_DONEG();
}
void ad_dfury_painD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD7 ();
	QCPP_DONEG();
}
void ad_dfury_painD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD8 ();
	QCPP_DONEG();
}
void ad_dfury_painD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD9 ();
	QCPP_DONEG();
}
void ad_dfury_painD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD10 ();
	QCPP_DONEG();
}
void ad_dfury_painD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_painD11 ();
	QCPP_DONEG();
}
void ad_dfury_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dfury_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die1 ();
	QCPP_DONEG();
}
void ad_dfury_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die2 ();
	QCPP_DONEG();
}
void ad_dfury_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die3 ();
	QCPP_DONEG();
}
void ad_dfury_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die4 ();
	QCPP_DONEG();
}
void ad_dfury_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die5 ();
	QCPP_DONEG();
}
void ad_dfury_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die6 ();
	QCPP_DONEG();
}
void ad_dfury_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die7 ();
	QCPP_DONEG();
}
void ad_dfury_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die8 ();
	QCPP_DONEG();
}
void ad_dfury_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die9 ();
	QCPP_DONEG();
}
void ad_dfury_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die10 ();
	QCPP_DONEG();
}
void ad_dfury_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die11 ();
	QCPP_DONEG();
}
void ad_dfury_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die12 ();
	QCPP_DONEG();
}
void ad_dfury_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die13 ();
	QCPP_DONEG();
}
void ad_dfury_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die14 ();
	QCPP_DONEG();
}
void ad_dfury_die15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die15 ();
	QCPP_DONEG();
}
void ad_dfury_die16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die16 ();
	QCPP_DONEG();
}
void ad_dfury_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb1 ();
	QCPP_DONEG();
}
void ad_dfury_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb2 ();
	QCPP_DONEG();
}
void ad_dfury_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb3 ();
	QCPP_DONEG();
}
void ad_dfury_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb4 ();
	QCPP_DONEG();
}
void ad_dfury_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb5 ();
	QCPP_DONEG();
}
void ad_dfury_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb6 ();
	QCPP_DONEG();
}
void ad_dfury_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb7 ();
	QCPP_DONEG();
}
void ad_dfury_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb8 ();
	QCPP_DONEG();
}
void ad_dfury_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb9 ();
	QCPP_DONEG();
}
void ad_dfury_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb10 ();
	QCPP_DONEG();
}
void ad_dfury_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb11 ();
	QCPP_DONEG();
}
void ad_dfury_dieb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb12 ();
	QCPP_DONEG();
}
void ad_dfury_dieb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb13 ();
	QCPP_DONEG();
}
void ad_dfury_dieb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_dieb14 ();
	QCPP_DONEG();
}
void ad_dfury_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_die ();
	QCPP_DONEG();
}
void ad_dfury_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_sword_sound ();
	QCPP_DONEG();
}
void ad_dfury_grunt_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dfury_grunt_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_monster_dfury ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dfury ();
	QCPP_DONEG();
}
} // namespace qct
