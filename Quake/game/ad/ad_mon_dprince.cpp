// ad_mon_dprince.cpp -- the game code of QuakeC's ad/ad_mon_dprince.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dprince.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dprince.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dprince_standA1 = 14593;
constexpr int ad_dprince_standA2 = 14594;
constexpr int ad_dprince_standA3 = 14595;
constexpr int ad_dprince_standA4 = 14596;
constexpr int ad_dprince_standA5 = 14597;
constexpr int ad_dprince_standA6 = 14598;
constexpr int ad_dprince_standA7 = 14599;
constexpr int ad_dprince_standA8 = 14600;
constexpr int ad_dprince_standA9 = 14601;
constexpr int ad_dprince_standA10 = 14602;
constexpr int ad_dprince_standA11 = 14603;
constexpr int ad_dprince_standA12 = 14604;
constexpr int ad_dprince_standB1 = 14605;
constexpr int ad_dprince_standB2 = 14606;
constexpr int ad_dprince_standB3 = 14607;
constexpr int ad_dprince_standB4 = 14608;
constexpr int ad_dprince_standB5 = 14609;
constexpr int ad_dprince_standB6 = 14610;
constexpr int ad_dprince_standB7 = 14611;
constexpr int ad_dprince_standB8 = 14612;
constexpr int ad_dprince_standB9 = 14613;
constexpr int ad_dprince_standB10 = 14614;
constexpr int ad_dprince_standB11 = 14615;
constexpr int ad_dprince_standB12 = 14616;
constexpr int ad_dprince_standB13 = 14617;
constexpr int ad_dprince_standB14 = 14618;
constexpr int ad_dprince_standB15 = 14619;
constexpr int ad_dprince_standB16 = 14620;
constexpr int ad_dprince_standB17 = 14621;
constexpr int ad_dprince_standB18 = 14622;
constexpr int ad_dprince_standB19 = 14623;
constexpr int ad_dprince_standB20 = 14624;
constexpr int ad_dprince_standB21 = 14625;
constexpr int ad_dprince_standB22 = 14626;
constexpr int ad_dprince_standB23 = 14627;
constexpr int ad_dprince_standB24 = 14628;
constexpr int ad_dprince_standC1 = 14629;
constexpr int ad_dprince_standC2 = 14630;
constexpr int ad_dprince_standC3 = 14631;
constexpr int ad_dprince_standC4 = 14632;
constexpr int ad_dprince_standC5 = 14633;
constexpr int ad_dprince_standC6 = 14634;
constexpr int ad_dprince_standC7 = 14635;
constexpr int ad_dprince_standC8 = 14636;
constexpr int ad_dprince_standC9 = 14637;
constexpr int ad_dprince_standC10 = 14638;
constexpr int ad_dprince_standC11 = 14639;
constexpr int ad_dprince_standC12 = 14640;
constexpr int ad_dprince_standC13 = 14641;
constexpr int ad_dprince_standC14 = 14642;
constexpr int ad_dprince_standC15 = 14643;
constexpr int ad_dprince_standC16 = 14644;
constexpr int ad_dprince_standC17 = 14645;
constexpr int ad_dprince_standC18 = 14646;
constexpr int ad_dprince_standC19 = 14647;
constexpr int ad_dprince_standC20 = 14648;
constexpr int ad_dprince_standC21 = 14649;
constexpr int ad_dprince_standC22 = 14650;
constexpr int ad_dprince_standC23 = 14651;
constexpr int ad_dprince_standC24 = 14652;
constexpr int ad_dprince_standD1 = 14653;
constexpr int ad_dprince_standD2 = 14654;
constexpr int ad_dprince_standD3 = 14655;
constexpr int ad_dprince_standD4 = 14656;
constexpr int ad_dprince_standD5 = 14657;
constexpr int ad_dprince_standD6 = 14658;
constexpr int ad_dprince_standD7 = 14659;
constexpr int ad_dprince_standD8 = 14660;
constexpr int ad_dprince_standD9 = 14661;
constexpr int ad_dprince_standD10 = 14662;
constexpr int ad_dprince_standD11 = 14663;
constexpr int ad_dprince_standD12 = 14664;
constexpr int ad_dprince_standD13 = 14665;
constexpr int ad_dprince_standD14 = 14666;
constexpr int ad_dprince_standD15 = 14667;
constexpr int ad_dprince_standD16 = 14668;
constexpr int ad_dprince_standD17 = 14669;
constexpr int ad_dprince_standD18 = 14670;
constexpr int ad_dprince_standD19 = 14671;
constexpr int ad_dprince_standD20 = 14672;
constexpr int ad_dprince_stand1 = 14673;
constexpr int ad_dprince_stand2 = 14674;
constexpr int ad_dprince_stand3 = 14675;
constexpr int ad_dprince_stand4 = 14676;
constexpr int ad_dprince_stand5 = 14677;
constexpr int ad_dprince_stand6 = 14678;
constexpr int ad_dprince_stand7 = 14679;
constexpr int ad_dprince_stand8 = 14680;
constexpr int ad_dprince_stand9 = 14681;
constexpr int ad_dprince_stand10 = 14682;
constexpr int ad_dprince_stand11 = 14683;
constexpr int ad_dprince_stand12 = 14684;
constexpr int ad_dprince_walk1 = 14685;
constexpr int ad_dprince_walk2 = 14686;
constexpr int ad_dprince_walk3 = 14687;
constexpr int ad_dprince_walk4 = 14688;
constexpr int ad_dprince_walk5 = 14689;
constexpr int ad_dprince_walk6 = 14690;
constexpr int ad_dprince_walk7 = 14691;
constexpr int ad_dprince_walk8 = 14692;
constexpr int ad_dprince_walk9 = 14693;
constexpr int ad_dprince_walk10 = 14694;
constexpr int ad_dprince_walk11 = 14695;
constexpr int ad_dprince_walk12 = 14696;
constexpr int ad_dprince_walk13 = 14697;
constexpr int ad_dprince_walk14 = 14698;
constexpr int ad_dprince_run1 = 14699;
constexpr int ad_dprince_run2 = 14700;
constexpr int ad_dprince_run3 = 14701;
constexpr int ad_dprince_run4 = 14702;
constexpr int ad_dprince_run5 = 14703;
constexpr int ad_dprince_run6 = 14704;
constexpr int ad_dprince_char_a1 = 14705;
constexpr int ad_dprince_char_a2 = 14706;
constexpr int ad_dprince_char_a3 = 14707;
constexpr int ad_dprince_char_a4 = 14708;
constexpr int ad_dprince_char_a5 = 14709;
constexpr int ad_dprince_char_a6 = 14710;
constexpr int ad_dprince_char_a7 = 14711;
constexpr int ad_dprince_char_a8 = 14712;
constexpr int ad_dprince_char_a9 = 14713;
constexpr int ad_dprince_char_a10 = 14714;
constexpr int ad_dprince_char_a11 = 14715;
constexpr int ad_dprince_char_a12 = 14716;
constexpr int ad_dprince_char_b1 = 14717;
constexpr int ad_dprince_char_b2 = 14718;
constexpr int ad_dprince_char_b3 = 14719;
constexpr int ad_dprince_char_b4 = 14720;
constexpr int ad_dprince_char_b5 = 14721;
constexpr int ad_dprince_char_b6 = 14722;
constexpr int ad_dprince_slice1 = 14723;
constexpr int ad_dprince_slice2 = 14724;
constexpr int ad_dprince_slice3 = 14725;
constexpr int ad_dprince_slice4 = 14726;
constexpr int ad_dprince_slice5 = 14727;
constexpr int ad_dprince_slice6 = 14728;
constexpr int ad_dprince_slice7 = 14729;
constexpr int ad_dprince_slice8 = 14730;
constexpr int ad_dprince_slice9 = 14731;
constexpr int ad_dprince_slice10 = 14732;
constexpr int ad_dprince_slice11 = 14733;
constexpr int ad_dprince_smash1 = 14734;
constexpr int ad_dprince_smash2 = 14735;
constexpr int ad_dprince_smash3 = 14736;
constexpr int ad_dprince_smash4 = 14737;
constexpr int ad_dprince_smash5 = 14738;
constexpr int ad_dprince_smash6 = 14739;
constexpr int ad_dprince_smash7 = 14740;
constexpr int ad_dprince_smash8 = 14741;
constexpr int ad_dprince_smash9 = 14742;
constexpr int ad_dprince_smash10 = 14743;
constexpr int ad_dprince_smash11 = 14744;
constexpr int ad_dprince_watk1 = 14745;
constexpr int ad_dprince_watk2 = 14746;
constexpr int ad_dprince_watk3 = 14747;
constexpr int ad_dprince_watk4 = 14748;
constexpr int ad_dprince_watk5 = 14749;
constexpr int ad_dprince_watk6 = 14750;
constexpr int ad_dprince_watk7 = 14751;
constexpr int ad_dprince_watk8 = 14752;
constexpr int ad_dprince_watk9 = 14753;
constexpr int ad_dprince_watk10 = 14754;
constexpr int ad_dprince_watk11 = 14755;
constexpr int ad_dprince_watk12 = 14756;
constexpr int ad_dprince_watk13 = 14757;
constexpr int ad_dprince_watk14 = 14758;
constexpr int ad_dprince_watk15 = 14759;
constexpr int ad_dprince_watk16 = 14760;
constexpr int ad_dprince_watk17 = 14761;
constexpr int ad_dprince_watk18 = 14762;
constexpr int ad_dprince_watk19 = 14763;
constexpr int ad_dprince_watk20 = 14764;
constexpr int ad_dprince_watk21 = 14765;
constexpr int ad_dprince_watk22 = 14766;
constexpr int ad_dprince_melee = 14767;
constexpr int ad_dprince_rocket = 14768;
constexpr int ad_dprince_hazard = 14769;
constexpr int ad_dprince_magicframe = 14770;
constexpr int ad_dprince_range = 14771;
constexpr int ad_dprince_painA1 = 14772;
constexpr int ad_dprince_painA2 = 14773;
constexpr int ad_dprince_painA3 = 14774;
constexpr int ad_dprince_painA4 = 14775;
constexpr int ad_dprince_painA5 = 14776;
constexpr int ad_dprince_painD1 = 14777;
constexpr int ad_dprince_painD2 = 14778;
constexpr int ad_dprince_painD3 = 14779;
constexpr int ad_dprince_painD4 = 14780;
constexpr int ad_dprince_painD5 = 14781;
constexpr int ad_dprince_painD6 = 14782;
constexpr int ad_dprince_painD7 = 14783;
constexpr int ad_dprince_painD8 = 14784;
constexpr int ad_dprince_painD9 = 14785;
constexpr int ad_dprince_painD10 = 14786;
constexpr int ad_dprince_painD11 = 14787;
constexpr int ad_dprince_pain = 14788;
constexpr int ad_dprince_die1 = 14789;
constexpr int ad_dprince_die2 = 14790;
constexpr int ad_dprince_die3 = 14791;
constexpr int ad_dprince_die4 = 14792;
constexpr int ad_dprince_die5 = 14793;
constexpr int ad_dprince_die6 = 14794;
constexpr int ad_dprince_die7 = 14795;
constexpr int ad_dprince_die8 = 14796;
constexpr int ad_dprince_die9 = 14797;
constexpr int ad_dprince_die10 = 14798;
constexpr int ad_dprince_die11 = 14799;
constexpr int ad_dprince_die12 = 14800;
constexpr int ad_dprince_dieb1 = 14801;
constexpr int ad_dprince_dieb2 = 14802;
constexpr int ad_dprince_dieb3 = 14803;
constexpr int ad_dprince_dieb4 = 14804;
constexpr int ad_dprince_dieb5 = 14805;
constexpr int ad_dprince_dieb6 = 14806;
constexpr int ad_dprince_dieb7 = 14807;
constexpr int ad_dprince_dieb8 = 14808;
constexpr int ad_dprince_dieb9 = 14809;
constexpr int ad_dprince_dieb10 = 14810;
constexpr int ad_dprince_dieb11 = 14811;
constexpr int ad_dprince_dieb12 = 14812;
constexpr int ad_dprince_dieb13 = 14813;
constexpr int ad_dprince_dieb14 = 14814;
constexpr int ad_dprince_dieb15 = 14815;
constexpr int ad_dprince_dieb16 = 14816;
constexpr int ad_dprince_dieb17 = 14817;
constexpr int ad_dprince_dieb18 = 14818;
constexpr int ad_dprince_dieb19 = 14819;
constexpr int ad_dprince_dieb20 = 14820;
constexpr int ad_dprince_die = 14821;
constexpr int ad_dprince_sword_sound = 14822;
constexpr int ad_monster_dprince = 14823;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dprince_miss_wav {67629}; // "dknight/dprince_miss.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dprince_mdl {68985}; // "progs/h_dprince.mdl"
constexpr game::StrImm progs_mon_dprince_mdl {68984}; // "progs/mon_dprince.mdl"
constexpr game::StrImm progs_w_dprincesword_mdl {68986}; // "progs/w_dprincesword.mdl"
constexpr game::StrImm was_annihilated_by_a_dark_prince {68990}; // " was annihilated by a Dark Prince\n"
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

// ad/ad_mon_dprince.qc:87
void ad_dprince_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA1);
	// void() ad_dprince_standA1 =[ $standA1, ad_dprince_standA2 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_dprince_standA2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:88
void ad_dprince_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA2);
	// void() ad_dprince_standA2 =[ $standA2, ad_dprince_standA3 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_dprince_standA3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:89
void ad_dprince_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA3);
	// void() ad_dprince_standA3 =[ $standA3, ad_dprince_standA4 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_dprince_standA4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:90
void ad_dprince_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA4);
	// void() ad_dprince_standA4 =[ $standA4, ad_dprince_standA5 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_dprince_standA5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:91
void ad_dprince_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA5);
	// void() ad_dprince_standA5 =[ $standA5, ad_dprince_standA6 ] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_dprince_standA6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:92
void ad_dprince_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA6);
	// void() ad_dprince_standA6 =[ $standA6, ad_dprince_standA7 ] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_dprince_standA7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:93
void ad_dprince_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA7);
	// void() ad_dprince_standA7 =[ $standA7, ad_dprince_standA8 ] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_dprince_standA8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:94
void ad_dprince_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA8);
	// void() ad_dprince_standA8 =[ $standA8, ad_dprince_standA9 ] {ad_ai_stand();};
	game::self ().state (19.0f, G->ad_dprince_standA9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:95
void ad_dprince_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA9);
	// void() ad_dprince_standA9 =[ $standA9, ad_dprince_standA10] {ad_ai_stand();};
	game::self ().state (20.0f, G->ad_dprince_standA10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:96
void ad_dprince_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA10);
	// void() ad_dprince_standA10=[ $standA10, ad_dprince_standA11] {ad_ai_stand();};
	game::self ().state (21.0f, G->ad_dprince_standA11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:97
void ad_dprince_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA11);
	// void() ad_dprince_standA11=[ $standA11, ad_dprince_standA12] {ad_ai_stand();};
	game::self ().state (22.0f, G->ad_dprince_standA12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:98
void ad_dprince_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standA12);
	// void() ad_dprince_standA12=[ $standA12, ad_dprince_stand1 ] {ad_ai_stand();};
	game::self ().state (23.0f, G->ad_dprince_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:101
void ad_dprince_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB1);
	// void() ad_dprince_standB1 =[ $standB1, ad_dprince_standB2 ] {ad_ai_stand();};
	game::self ().state (24.0f, G->ad_dprince_standB2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:102
void ad_dprince_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB2);
	// void() ad_dprince_standB2 =[ $standB2, ad_dprince_standB3 ] {ad_ai_stand();};
	game::self ().state (25.0f, G->ad_dprince_standB3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:103
void ad_dprince_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB3);
	// void() ad_dprince_standB3 =[ $standB3, ad_dprince_standB4 ] {ad_ai_stand();};
	game::self ().state (26.0f, G->ad_dprince_standB4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:104
void ad_dprince_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB4);
	// void() ad_dprince_standB4 =[ $standB4, ad_dprince_standB5 ] {ad_ai_stand();};
	game::self ().state (27.0f, G->ad_dprince_standB5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:105
void ad_dprince_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB5);
	// void() ad_dprince_standB5 =[ $standB5, ad_dprince_standB6 ] {ad_ai_stand();};
	game::self ().state (28.0f, G->ad_dprince_standB6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:106
void ad_dprince_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB6);
	// void() ad_dprince_standB6 =[ $standB6, ad_dprince_standB7 ] {ad_ai_stand();};
	game::self ().state (29.0f, G->ad_dprince_standB7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:107
void ad_dprince_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB7);
	// void() ad_dprince_standB7 =[ $standB7, ad_dprince_standB8 ] {ad_ai_stand();};
	game::self ().state (30.0f, G->ad_dprince_standB8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:108
void ad_dprince_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB8);
	// void() ad_dprince_standB8 =[ $standB8, ad_dprince_standB9 ] {ad_ai_stand();};
	game::self ().state (31.0f, G->ad_dprince_standB9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:109
void ad_dprince_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB9);
	// void() ad_dprince_standB9 =[ $standB9, ad_dprince_standB10] {ad_ai_stand();};
	game::self ().state (32.0f, G->ad_dprince_standB10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:110
void ad_dprince_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB10);
	// void() ad_dprince_standB10=[ $standB10, ad_dprince_standB11] {ad_ai_stand();};
	game::self ().state (33.0f, G->ad_dprince_standB11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:111
void ad_dprince_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB11);
	// void() ad_dprince_standB11=[ $standB11, ad_dprince_standB12] {ad_ai_stand();};
	game::self ().state (34.0f, G->ad_dprince_standB12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:112
void ad_dprince_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB12);
	// void() ad_dprince_standB12=[ $standB12, ad_dprince_standB13] {ad_ai_stand();};
	game::self ().state (35.0f, G->ad_dprince_standB13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:113
void ad_dprince_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB13);
	// void() ad_dprince_standB13=[ $standB13, ad_dprince_standB14] {ad_ai_stand();};
	game::self ().state (36.0f, G->ad_dprince_standB14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:114
void ad_dprince_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB14);
	// void() ad_dprince_standB14=[ $standB14, ad_dprince_standB15] {ad_ai_stand();};
	game::self ().state (37.0f, G->ad_dprince_standB15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:115
void ad_dprince_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB15);
	// void() ad_dprince_standB15=[ $standB15, ad_dprince_standB16] {ad_ai_stand();};
	game::self ().state (38.0f, G->ad_dprince_standB16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:116
void ad_dprince_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB16);
	// void() ad_dprince_standB16=[ $standB16, ad_dprince_standB17] {ad_ai_stand();};
	game::self ().state (39.0f, G->ad_dprince_standB17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:117
void ad_dprince_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB17);
	// void() ad_dprince_standB17=[ $standB17, ad_dprince_standB18] {ad_ai_stand();};
	game::self ().state (40.0f, G->ad_dprince_standB18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:118
void ad_dprince_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB18);
	// void() ad_dprince_standB18=[ $standB18, ad_dprince_standB19] {ad_ai_stand();};
	game::self ().state (41.0f, G->ad_dprince_standB19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:119
void ad_dprince_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB19);
	// void() ad_dprince_standB19=[ $standB19, ad_dprince_standB20] {ad_ai_stand();};
	game::self ().state (42.0f, G->ad_dprince_standB20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:120
void ad_dprince_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB20);
	// void() ad_dprince_standB20=[ $standB20, ad_dprince_standB21] {ad_ai_stand();};
	game::self ().state (43.0f, G->ad_dprince_standB21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:121
void ad_dprince_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB21);
	// void() ad_dprince_standB21=[ $standB21, ad_dprince_standB22] {ad_ai_stand();};
	game::self ().state (44.0f, G->ad_dprince_standB22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:122
void ad_dprince_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB22);
	// void() ad_dprince_standB22=[ $standB22, ad_dprince_standB23] {ad_ai_stand();};
	game::self ().state (45.0f, G->ad_dprince_standB23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:123
void ad_dprince_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB23);
	// void() ad_dprince_standB23=[ $standB23, ad_dprince_standB24] {ad_ai_stand();};
	game::self ().state (46.0f, G->ad_dprince_standB24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:124
void ad_dprince_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standB24);
	// void() ad_dprince_standB24=[ $standB24, ad_dprince_stand1 ] {ad_ai_stand();};
	game::self ().state (47.0f, G->ad_dprince_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:127
void ad_dprince_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC1);
	// void() ad_dprince_standC1 =[ $standC1, ad_dprince_standC2 ] {ad_ai_stand();};
	game::self ().state (48.0f, G->ad_dprince_standC2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:128
void ad_dprince_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC2);
	// void() ad_dprince_standC2 =[ $standC2, ad_dprince_standC3 ] {ad_ai_stand();};
	game::self ().state (49.0f, G->ad_dprince_standC3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:129
void ad_dprince_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC3);
	// void() ad_dprince_standC3 =[ $standC3, ad_dprince_standC4 ] {ad_ai_stand();};
	game::self ().state (50.0f, G->ad_dprince_standC4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:130
void ad_dprince_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC4);
	// void() ad_dprince_standC4 =[ $standC4, ad_dprince_standC5 ] {ad_ai_stand();};
	game::self ().state (51.0f, G->ad_dprince_standC5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:131
void ad_dprince_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC5);
	// void() ad_dprince_standC5 =[ $standC5, ad_dprince_standC6 ] {ad_ai_stand();};
	game::self ().state (52.0f, G->ad_dprince_standC6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:132
void ad_dprince_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC6);
	// void() ad_dprince_standC6 =[ $standC6, ad_dprince_standC7 ] {ad_ai_stand();};
	game::self ().state (53.0f, G->ad_dprince_standC7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:133
void ad_dprince_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC7);
	// void() ad_dprince_standC7 =[ $standC7, ad_dprince_standC8 ] {ad_ai_stand();};
	game::self ().state (54.0f, G->ad_dprince_standC8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:134
void ad_dprince_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC8);
	// void() ad_dprince_standC8 =[ $standC8, ad_dprince_standC9 ] {ad_ai_stand();};
	game::self ().state (55.0f, G->ad_dprince_standC9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:135
void ad_dprince_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC9);
	// void() ad_dprince_standC9 =[ $standC9, ad_dprince_standC10] {ad_ai_stand();};
	game::self ().state (56.0f, G->ad_dprince_standC10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:136
void ad_dprince_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC10);
	// void() ad_dprince_standC10=[ $standC10, ad_dprince_standC11] {ad_ai_stand();};
	game::self ().state (57.0f, G->ad_dprince_standC11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:137
void ad_dprince_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC11);
	// void() ad_dprince_standC11=[ $standC11, ad_dprince_standC12] {ad_ai_stand();};
	game::self ().state (58.0f, G->ad_dprince_standC12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:138
void ad_dprince_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC12);
	// void() ad_dprince_standC12=[ $standC12, ad_dprince_standC13] {ad_ai_stand();};
	game::self ().state (59.0f, G->ad_dprince_standC13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:139
void ad_dprince_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC13);
	// void() ad_dprince_standC13=[ $standC13, ad_dprince_standC14] {ad_ai_stand();};
	game::self ().state (60.0f, G->ad_dprince_standC14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:140
void ad_dprince_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC14);
	// void() ad_dprince_standC14=[ $standC14, ad_dprince_standC15] {ad_ai_stand();};
	game::self ().state (61.0f, G->ad_dprince_standC15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:141
void ad_dprince_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC15);
	// void() ad_dprince_standC15=[ $standC15, ad_dprince_standC16] {ad_ai_stand();};
	game::self ().state (62.0f, G->ad_dprince_standC16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:142
void ad_dprince_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC16);
	// void() ad_dprince_standC16=[ $standC16, ad_dprince_standC17] {ad_ai_stand();};
	game::self ().state (63.0f, G->ad_dprince_standC17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:143
void ad_dprince_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC17);
	// void() ad_dprince_standC17=[ $standC17, ad_dprince_standC18] {ad_ai_stand();};
	game::self ().state (64.0f, G->ad_dprince_standC18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:144
void ad_dprince_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC18);
	// void() ad_dprince_standC18=[ $standC18, ad_dprince_standC19] {ad_ai_stand();};
	game::self ().state (65.0f, G->ad_dprince_standC19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:145
void ad_dprince_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC19);
	// void() ad_dprince_standC19=[ $standC19, ad_dprince_standC20] {ad_ai_stand();};
	game::self ().state (66.0f, G->ad_dprince_standC20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:146
void ad_dprince_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC20);
	// void() ad_dprince_standC20=[ $standC20, ad_dprince_standC21] {ad_ai_stand();};
	game::self ().state (67.0f, G->ad_dprince_standC21);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:147
void ad_dprince_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC21);
	// void() ad_dprince_standC21=[ $standC21, ad_dprince_standC22] {ad_ai_stand();};
	game::self ().state (68.0f, G->ad_dprince_standC22);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:148
void ad_dprince_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC22);
	// void() ad_dprince_standC22=[ $standC22, ad_dprince_standC23] {ad_ai_stand();};
	game::self ().state (69.0f, G->ad_dprince_standC23);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:149
void ad_dprince_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC23);
	// void() ad_dprince_standC23=[ $standC23, ad_dprince_standC24] {ad_ai_stand();};
	game::self ().state (70.0f, G->ad_dprince_standC24);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:150
void ad_dprince_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standC24);
	// void() ad_dprince_standC24=[ $standC24, ad_dprince_stand1 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_dprince_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:153
void ad_dprince_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD1);
	// void() ad_dprince_standD1 =[ $standD1, ad_dprince_standD2 ] {ad_ai_stand();};
	game::self ().state (72.0f, G->ad_dprince_standD2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:154
void ad_dprince_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD2);
	// void() ad_dprince_standD2 =[ $standD2, ad_dprince_standD3 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_dprince_standD3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:155
void ad_dprince_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD3);
	// void() ad_dprince_standD3 =[ $standD3, ad_dprince_standD4 ] {ad_ai_stand();};
	game::self ().state (74.0f, G->ad_dprince_standD4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:156
void ad_dprince_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD4);
	// void() ad_dprince_standD4 =[ $standD4, ad_dprince_standD5 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_dprince_standD5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:157
void ad_dprince_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD5);
	// void() ad_dprince_standD5 =[ $standD5, ad_dprince_standD6 ] {ad_ai_stand();};
	game::self ().state (76.0f, G->ad_dprince_standD6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:158
void ad_dprince_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD6);
	// void() ad_dprince_standD6 =[ $standD6, ad_dprince_standD7 ] {ad_ai_stand();};
	game::self ().state (77.0f, G->ad_dprince_standD7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:159
void ad_dprince_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD7);
	// void() ad_dprince_standD7 =[ $standD7, ad_dprince_standD8 ] {ad_ai_stand();};
	game::self ().state (78.0f, G->ad_dprince_standD8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:160
void ad_dprince_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD8);
	// void() ad_dprince_standD8 =[ $standD8, ad_dprince_standD9 ] {ad_ai_stand();};
	game::self ().state (79.0f, G->ad_dprince_standD9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:161
void ad_dprince_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD9);
	// void() ad_dprince_standD9 =[ $standD9, ad_dprince_standD10] {ad_ai_stand();};
	game::self ().state (80.0f, G->ad_dprince_standD10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:162
void ad_dprince_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD10);
	// void() ad_dprince_standD10=[ $standD10, ad_dprince_standD11] {ad_ai_stand();};
	game::self ().state (81.0f, G->ad_dprince_standD11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:163
void ad_dprince_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD11);
	// void() ad_dprince_standD11=[ $standD11, ad_dprince_standD12] {ad_ai_stand();};
	game::self ().state (82.0f, G->ad_dprince_standD12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:164
void ad_dprince_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD12);
	// void() ad_dprince_standD12=[ $standD12, ad_dprince_standD13] {ad_ai_stand();};
	game::self ().state (83.0f, G->ad_dprince_standD13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:165
void ad_dprince_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD13);
	// void() ad_dprince_standD13=[ $standD13, ad_dprince_standD14] {ad_ai_stand();};
	game::self ().state (84.0f, G->ad_dprince_standD14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:166
void ad_dprince_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD14);
	// void() ad_dprince_standD14=[ $standD14, ad_dprince_standD15] {ad_ai_stand();};
	game::self ().state (85.0f, G->ad_dprince_standD15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:167
void ad_dprince_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD15);
	// void() ad_dprince_standD15=[ $standD15, ad_dprince_standD16] {ad_ai_stand();};
	game::self ().state (86.0f, G->ad_dprince_standD16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:168
void ad_dprince_standD16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD16);
	// void() ad_dprince_standD16=[ $standD16, ad_dprince_standD17] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_dprince_standD17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:169
void ad_dprince_standD17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD17);
	// void() ad_dprince_standD17=[ $standD17, ad_dprince_standD18] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_dprince_standD18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:170
void ad_dprince_standD18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD18);
	// void() ad_dprince_standD18=[ $standD18, ad_dprince_standD19] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_dprince_standD19);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:171
void ad_dprince_standD19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD19);
	// void() ad_dprince_standD19=[ $standD19, ad_dprince_standD20] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_dprince_standD20);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:172
void ad_dprince_standD20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_standD20);
	// void() ad_dprince_standD20=[ $standD20, ad_dprince_stand1 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_dprince_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:175
void ad_dprince_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand1);
	// void() ad_dprince_stand1 =[ $stand1, ad_dprince_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (0.0f, G->ad_dprince_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:176
void ad_dprince_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand2);
	// void() ad_dprince_stand2 =[ $stand2, ad_dprince_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dprince_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:177
void ad_dprince_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand3);
	// void() ad_dprince_stand3 =[ $stand3, ad_dprince_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dprince_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:178
void ad_dprince_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand4);
	// void() ad_dprince_stand4 =[ $stand4, ad_dprince_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dprince_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:179
void ad_dprince_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand5);
	// void() ad_dprince_stand5 =[ $stand5, ad_dprince_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dprince_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:180
void ad_dprince_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand6);
	// void() ad_dprince_stand6 =[ $stand6, ad_dprince_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dprince_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:181
void ad_dprince_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand7);
	// void() ad_dprince_stand7 =[ $stand7, ad_dprince_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dprince_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:182
void ad_dprince_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand8);
	// void() ad_dprince_stand8 =[ $stand8, ad_dprince_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dprince_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:183
void ad_dprince_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand9);
	// void() ad_dprince_stand9 =[ $stand9, ad_dprince_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dprince_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:184
void ad_dprince_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand10);
	// void() ad_dprince_stand10 =[ $stand10, ad_dprince_stand11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_dprince_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:185
void ad_dprince_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand11);
	// void() ad_dprince_stand11 =[ $stand11, ad_dprince_stand12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_dprince_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dprince.qc:186
void ad_dprince_stand12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_stand12);
	// void() ad_dprince_stand12 =[ $stand12, ad_dprince_stand1 ] {
	self.state (11.0f, G->ad_dprince_stand1);
	// self.ad_idlebusy = ad_FALSE;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		self.set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		self.set (&qfields::lefty, self->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			frame.loop ();
			if (!(self->lefty == self->lip))
				break;
			self.set (&qfields::lefty, qbi::rint (qbi::random () * 4.0f));
		}
		// self.lip = self.lefty;
		self.set (&qfields::lip, self->lefty);
		// if (self.lip < 1) self.think = ad_dprince_standD1;   // Scratch chin
		if (self->lip < 1.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standD1);
			// };
			return;
		}
		// else if (self.lip < 2) self.think = ad_dprince_standC1; // Look at weapon
		if (self->lip < 2.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standC1);
			// };
			return;
		}
		// else if (self.lip < 3) self.think = ad_dprince_standA1; // Shoulder hunch
		if (self->lip < 3.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standA1);
			// };
			return;
		}
		// else self.think = ad_dprince_standB1;      // Look around
		self.set (&qfields::think, G->ad_dprince_standB1);
	}
	// };
}

// ad/ad_mon_dprince.qc:202
void ad_dprince_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk1);
	// void() ad_dprince_walk1 =[ $walk1,  ad_dprince_walk2 ] {
	game::self ().state (92.0f, G->ad_dprince_walk2);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dprince.qc:204
void ad_dprince_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk2);
	// void() ad_dprince_walk2 =[ $walk2,  ad_dprince_walk3 ] {
	game::self ().state (93.0f, G->ad_dprince_walk3);
	// ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dprince.qc:206
void ad_dprince_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk3);
	// void() ad_dprince_walk3 =[ $walk3,  ad_dprince_walk4 ] {ad_ai_walk(5);};
	game::self ().state (94.0f, G->ad_dprince_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dprince.qc:207
void ad_dprince_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk4);
	// void() ad_dprince_walk4 =[ $walk4,  ad_dprince_walk5 ] {ad_ai_walk(4);};
	game::self ().state (95.0f, G->ad_dprince_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dprince.qc:208
void ad_dprince_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk5);
	// void() ad_dprince_walk5 =[ $walk5,  ad_dprince_walk6 ] {ad_ai_walk(4);};
	game::self ().state (96.0f, G->ad_dprince_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dprince.qc:209
void ad_dprince_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk6);
	// void() ad_dprince_walk6 =[ $walk6,  ad_dprince_walk7 ] {ad_ai_walk(2);};
	game::self ().state (97.0f, G->ad_dprince_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dprince.qc:210
void ad_dprince_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk7);
	// void() ad_dprince_walk7 =[ $walk7,  ad_dprince_walk8 ] {ad_ai_walk(2);};
	game::self ().state (98.0f, G->ad_dprince_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dprince.qc:211
void ad_dprince_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk8);
	// void() ad_dprince_walk8 =[ $walk8,  ad_dprince_walk9 ] {
	game::self ().state (99.0f, G->ad_dprince_walk9);
	// ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dprince.qc:213
void ad_dprince_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk9);
	// void() ad_dprince_walk9 =[ $walk9,  ad_dprince_walk10 ] {ad_ai_walk(3);};
	game::self ().state (100.0f, G->ad_dprince_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dprince.qc:214
void ad_dprince_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk10);
	// void() ad_dprince_walk10 =[ $walk10, ad_dprince_walk11 ] {ad_ai_walk(4);};
	game::self ().state (101.0f, G->ad_dprince_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dprince.qc:215
void ad_dprince_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk11);
	// void() ad_dprince_walk11 =[ $walk11, ad_dprince_walk12 ] {ad_ai_walk(3);};
	game::self ().state (102.0f, G->ad_dprince_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dprince.qc:216
void ad_dprince_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk12);
	// void() ad_dprince_walk12 =[ $walk12, ad_dprince_walk13 ] {ad_ai_walk(4);};
	game::self ().state (103.0f, G->ad_dprince_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dprince.qc:217
void ad_dprince_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk13);
	// void() ad_dprince_walk13 =[ $walk13, ad_dprince_walk14 ] {ad_ai_walk(6);};
	game::self ().state (104.0f, G->ad_dprince_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dprince.qc:218
void ad_dprince_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_walk14);
	// void() ad_dprince_walk14 =[ $walk14, ad_dprince_walk1 ] {ad_ai_walk(2);};
	game::self ().state (105.0f, G->ad_dprince_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dprince.qc:221
void ad_dprince_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run1);
	// void() ad_dprince_run1 =[ $run1, ad_dprince_run2 ] {ad_monster_idle_sound();
	game::self ().state (106.0f, G->ad_dprince_run2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dprince.qc:223
void ad_dprince_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run2);
	// void() ad_dprince_run2 =[ $run2, ad_dprince_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (107.0f, G->ad_dprince_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dprince.qc:224
void ad_dprince_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run3);
	// void() ad_dprince_run3 =[ $run3, ad_dprince_run4 ] {ad_ai_run(16);};
	game::self ().state (108.0f, G->ad_dprince_run4);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dprince.qc:225
void ad_dprince_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run4);
	// void() ad_dprince_run4 =[ $run4, ad_dprince_run5 ] {ad_ai_run(14);};
	game::self ().state (109.0f, G->ad_dprince_run5);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_dprince.qc:226
void ad_dprince_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run5);
	// void() ad_dprince_run5 =[ $run5, ad_dprince_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (110.0f, G->ad_dprince_run6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dprince.qc:227
void ad_dprince_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_run6);
	// void() ad_dprince_run6 =[ $run6, ad_dprince_run1 ] {ad_ai_run(13);};
	game::self ().state (111.0f, G->ad_dprince_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_dprince.qc:235
void ad_dprince_char_a1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a1);
	// void() ad_dprince_char_a1 =[ $char_a1, ad_dprince_char_a2 ] {ad_ai_charge(20); ad_dprince_sword_sound();};
	self.state (194.0f, G->ad_dprince_char_a2);
	qc::ad_ai_charge (self, 20.0f);
	qc::ad_dprince_sword_sound (self);
}

// ad/ad_mon_dprince.qc:236
void ad_dprince_char_a2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a2);
	// void() ad_dprince_char_a2 =[ $char_a2, ad_dprince_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);ad_ai_melee(); };
	game::self ().state (195.0f, G->ad_dprince_char_a3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 25.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:237
void ad_dprince_char_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a3);
	// void() ad_dprince_char_a3 =[ $char_a3, ad_dprince_char_a4 ] {ad_ai_charge(18);ad_ai_melee(); };
	game::self ().state (196.0f, G->ad_dprince_char_a4);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:238
void ad_dprince_char_a4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a4);
	// void() ad_dprince_char_a4 =[ $char_a4, ad_dprince_char_a5 ] {ad_ai_charge(16);};
	self.state (197.0f, G->ad_dprince_char_a5);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_dprince.qc:239
void ad_dprince_char_a5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a5);
	// void() ad_dprince_char_a5 =[ $char_a5, ad_dprince_char_a6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(14);};
	self.state (198.0f, G->ad_dprince_char_a6);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 14.0f);
}

// ad/ad_mon_dprince.qc:240
void ad_dprince_char_a6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a6);
	// void() ad_dprince_char_a6 =[ $char_a6, ad_dprince_char_a7 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (199.0f, G->ad_dprince_char_a7);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:241
void ad_dprince_char_a7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a7);
	// void() ad_dprince_char_a7 =[ $char_a7, ad_dprince_char_a8 ] {ad_ai_charge(21); ad_ai_melee(); ad_dprince_sword_sound();};
	game::self ().state (200.0f, G->ad_dprince_char_a8);
	qc::ad_ai_charge (game::self (), 21.0f);
	qc::ad_ai_melee ();
	qc::ad_dprince_sword_sound (game::self ());
}

// ad/ad_mon_dprince.qc:242
void ad_dprince_char_a8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a8);
	// void() ad_dprince_char_a8 =[ $char_a8, ad_dprince_char_a9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13); ad_ai_melee();};
	game::self ().state (201.0f, G->ad_dprince_char_a9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:243
void ad_dprince_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a9);
	// void() ad_dprince_char_a9 =[ $char_a9, ad_dprince_char_a10] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (202.0f, G->ad_dprince_char_a10);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:244
void ad_dprince_char_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a10);
	// void() ad_dprince_char_a10=[ $char_a10, ad_dprince_char_a11] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (203.0f, G->ad_dprince_char_a11);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:245
void ad_dprince_char_a11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a11);
	// void() ad_dprince_char_a11=[ $char_a11, ad_dprince_char_a12] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18);};
	self.state (204.0f, G->ad_dprince_char_a12);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 18.0f);
}

// ad/ad_mon_dprince.qc:246
void ad_dprince_char_a12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_a12);
	// void() ad_dprince_char_a12=[ $char_a12, ad_dprince_run1 ] {ad_ai_charge(16);};
	self.state (205.0f, G->ad_dprince_run1);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_dprince.qc:251
void ad_dprince_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b1);
	// void() ad_dprince_char_b1 =[ $char_b1, ad_dprince_char_b2 ] {
	game::self ().state (206.0f, G->ad_dprince_char_b2);
	// ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee(); ad_dprince_sword_sound();};
	qc::ad_CheckContinueCharge ();
	qc::ad_ai_charge (game::self (), 23.0f);
	qc::ad_ai_melee ();
	qc::ad_dprince_sword_sound (game::self ());
}

// ad/ad_mon_dprince.qc:253
void ad_dprince_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b2);
	// void() ad_dprince_char_b2 =[ $char_b2, ad_dprince_char_b3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(17); ad_ai_melee();};
	game::self ().state (207.0f, G->ad_dprince_char_b3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 17.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:254
void ad_dprince_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b3);
	// void() ad_dprince_char_b3 =[ $char_b3, ad_dprince_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	game::self ().state (208.0f, G->ad_dprince_char_b4);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:255
void ad_dprince_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b4);
	// void() ad_dprince_char_b4 =[ $char_b4, ad_dprince_char_b5 ] {ad_ai_charge(22); ad_ai_melee();};
	game::self ().state (209.0f, G->ad_dprince_char_b5);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:256
void ad_dprince_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b5);
	// void() ad_dprince_char_b5 =[ $char_b5, ad_dprince_char_b6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18); ad_ai_melee();};
	game::self ().state (210.0f, G->ad_dprince_char_b6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:257
void ad_dprince_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_char_b6);
	// void() ad_dprince_char_b6 =[ $char_b6, ad_dprince_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (211.0f, G->ad_dprince_char_b1);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:264
void ad_dprince_slice1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice1);
	// void() ad_dprince_slice1 =[ $slice2, ad_dprince_slice2 ] {ad_ai_charge(9);};
	self.state (113.0f, G->ad_dprince_slice2);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_dprince.qc:265
void ad_dprince_slice2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice2);
	// void() ad_dprince_slice2 =[ $slice4, ad_dprince_slice3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(6);};
	self.state (115.0f, G->ad_dprince_slice3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_dprince.qc:266
void ad_dprince_slice3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice3);
	// void() ad_dprince_slice3 =[ $slice5, ad_dprince_slice4 ] {ad_ai_charge(13);};
	self.state (116.0f, G->ad_dprince_slice4);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dprince.qc:267
void ad_dprince_slice4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice4);
	// void() ad_dprince_slice4 =[ $slice6, ad_dprince_slice5 ] {ad_ai_charge(4); ad_dprince_sword_sound();};
	self.state (117.0f, G->ad_dprince_slice5);
	qc::ad_ai_charge (self, 4.0f);
	qc::ad_dprince_sword_sound (self);
}

// ad/ad_mon_dprince.qc:268
void ad_dprince_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice5);
	// void() ad_dprince_slice5 =[ $slice7, ad_dprince_slice6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7); ad_ai_melee();};
	game::self ().state (118.0f, G->ad_dprince_slice6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:269
void ad_dprince_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice6);
	// void() ad_dprince_slice6 =[ $slice8, ad_dprince_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	game::self ().state (119.0f, G->ad_dprince_slice7);
	qc::ad_ai_charge (game::self (), 15.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:270
void ad_dprince_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice7);
	// void() ad_dprince_slice7 =[ $slice9, ad_dprince_slice8 ] {ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (120.0f, G->ad_dprince_slice8);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:271
void ad_dprince_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice8);
	// void() ad_dprince_slice8 =[ $slice10, ad_dprince_slice9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (121.0f, G->ad_dprince_slice9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:272
void ad_dprince_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice9);
	// void() ad_dprince_slice9 =[ $slice11, ad_dprince_slice10 ] {ad_ai_melee();};
	game::self ().state (122.0f, G->ad_dprince_slice10);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:273
void ad_dprince_slice10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice10);
	// void() ad_dprince_slice10 =[ $slice13, ad_dprince_slice11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	self.state (124.0f, G->ad_dprince_slice11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:274
void ad_dprince_slice11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_slice11);
	// void() ad_dprince_slice11 =[ $slice14, ad_dprince_run1 ] {ad_ai_charge(3);};
	self.state (125.0f, G->ad_dprince_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dprince.qc:281
void ad_dprince_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash1);
	// void() ad_dprince_smash1 =[ $smash2, ad_dprince_smash2 ] {ad_ai_charge(1);};
	self.state (128.0f, G->ad_dprince_smash2);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dprince.qc:282
void ad_dprince_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash2);
	// void() ad_dprince_smash2 =[ $smash3, ad_dprince_smash3 ] {ad_ai_charge(13);};
	self.state (129.0f, G->ad_dprince_smash3);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dprince.qc:283
void ad_dprince_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash3);
	// void() ad_dprince_smash3 =[ $smash4, ad_dprince_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(9);};
	self.state (130.0f, G->ad_dprince_smash4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_dprince.qc:284
void ad_dprince_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash4);
	// void() ad_dprince_smash4 =[ $smash5, ad_dprince_smash5 ] {ad_ai_charge(11);ad_dprince_sword_sound();};
	self.state (131.0f, G->ad_dprince_smash5);
	qc::ad_ai_charge (self, 11.0f);
	qc::ad_dprince_sword_sound (self);
}

// ad/ad_mon_dprince.qc:285
void ad_dprince_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash5);
	// void() ad_dprince_smash5 =[ $smash6, ad_dprince_smash6 ] {ad_ai_charge(10);};
	self.state (132.0f, G->ad_dprince_smash6);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dprince.qc:286
void ad_dprince_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash6);
	// void() ad_dprince_smash6 =[ $smash7, ad_dprince_smash7 ] {ad_ai_charge(7); self.ad_meleecontact = ad_TRUE; ad_ai_meleesmash(40);};
	game::self ().state (133.0f, G->ad_dprince_smash7);
	qc::ad_ai_charge (game::self (), 7.0f);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (40.0f);
}

// ad/ad_mon_dprince.qc:287
void ad_dprince_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash7);
	// void() ad_dprince_smash7 =[ $smash8, ad_dprince_smash8 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(12);ad_ai_melee();};
	game::self ().state (134.0f, G->ad_dprince_smash8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:288
void ad_dprince_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash8);
	// void() ad_dprince_smash8 =[ $smash9, ad_dprince_smash9 ] {ad_ai_charge(2);self.ad_meleecontact = ad_FALSE;ad_ai_melee();};
	game::self ().state (135.0f, G->ad_dprince_smash9);
	qc::ad_ai_charge (game::self (), 2.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:289
void ad_dprince_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash9);
	// void() ad_dprince_smash9 =[ $smash10, ad_dprince_smash10 ] {ad_ai_charge(3);ad_ai_melee();};
	game::self ().state (136.0f, G->ad_dprince_smash10);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:290
void ad_dprince_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash10);
	// void() ad_dprince_smash10 =[ $smash12, ad_dprince_smash11 ] {ad_ai_charge(0);ad_ai_melee();};
	game::self ().state (138.0f, G->ad_dprince_smash11);
	qc::ad_ai_charge (game::self (), 0.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:291
void ad_dprince_smash11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_smash11);
	// void() ad_dprince_smash11 =[ $smash13, ad_dprince_run1 ] {ad_ai_charge(0);};
	self.state (139.0f, G->ad_dprince_run1);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:297
void ad_dprince_watk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk1);
	// void() ad_dprince_watk1 =[ $w_attack1, ad_dprince_watk2 ] {ad_ai_charge(2);};
	self.state (142.0f, G->ad_dprince_watk2);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dprince.qc:298
void ad_dprince_watk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk2);
	// void() ad_dprince_watk2 =[ $w_attack2, ad_dprince_watk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	self.state (143.0f, G->ad_dprince_watk3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:299
void ad_dprince_watk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk3);
	// void() ad_dprince_watk3 =[ $w_attack3, ad_dprince_watk4 ] {ad_ai_charge(0);};
	self.state (144.0f, G->ad_dprince_watk4);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:300
void ad_dprince_watk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk4);
	// void() ad_dprince_watk4 =[ $w_attack4, ad_dprince_watk5 ] {ad_ai_charge(0); ad_dprince_sword_sound();};
	self.state (145.0f, G->ad_dprince_watk5);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dprince_sword_sound (self);
}

// ad/ad_mon_dprince.qc:301
void ad_dprince_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk5);
	// void() ad_dprince_watk5 =[ $w_attack5, ad_dprince_watk6 ] {ad_ai_melee();};
	game::self ().state (146.0f, G->ad_dprince_watk6);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:302
void ad_dprince_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk6);
	// void() ad_dprince_watk6 =[ $w_attack6, ad_dprince_watk7 ] {ad_ai_melee();};
	game::self ().state (147.0f, G->ad_dprince_watk7);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:303
void ad_dprince_watk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk7);
	// void() ad_dprince_watk7 =[ $w_attack7, ad_dprince_watk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1);};
	self.state (148.0f, G->ad_dprince_watk8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dprince.qc:304
void ad_dprince_watk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk8);
	// void() ad_dprince_watk8 =[ $w_attack8, ad_dprince_watk9 ] {ad_ai_charge(4);};
	self.state (149.0f, G->ad_dprince_watk9);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dprince.qc:305
void ad_dprince_watk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk9);
	// void() ad_dprince_watk9 =[ $w_attack9, ad_dprince_watk10 ] {ad_ai_charge(5);};
	self.state (150.0f, G->ad_dprince_watk10);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dprince.qc:306
void ad_dprince_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk10);
	// void() ad_dprince_watk10 =[ $w_attack10,ad_dprince_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (151.0f, G->ad_dprince_watk11);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:307
void ad_dprince_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk11);
	// void() ad_dprince_watk11 =[ $w_attack11,ad_dprince_watk12 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (152.0f, G->ad_dprince_watk12);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:308
void ad_dprince_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk12);
	// void() ad_dprince_watk12 =[ $w_attack12,ad_dprince_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (153.0f, G->ad_dprince_watk13);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:309
void ad_dprince_watk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk13);
	// void() ad_dprince_watk13 =[ $w_attack13,ad_dprince_watk14 ] {ad_ai_charge(0);};
	self.state (154.0f, G->ad_dprince_watk14);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:310
void ad_dprince_watk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk14);
	// void() ad_dprince_watk14 =[ $w_attack14,ad_dprince_watk15 ] {ad_ai_charge(0);};
	self.state (155.0f, G->ad_dprince_watk15);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dprince.qc:311
void ad_dprince_watk15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk15);
	// void() ad_dprince_watk15 =[ $w_attack15,ad_dprince_watk16 ] {ad_ai_charge(0); ad_dprince_sword_sound();};
	self.state (156.0f, G->ad_dprince_watk16);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dprince_sword_sound (self);
}

// ad/ad_mon_dprince.qc:312
void ad_dprince_watk16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk16);
	// void() ad_dprince_watk16 =[ $w_attack16,ad_dprince_watk17 ] {ad_ai_charge(1);};
	self.state (157.0f, G->ad_dprince_watk17);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dprince.qc:313
void ad_dprince_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk17);
	// void() ad_dprince_watk17 =[ $w_attack17,ad_dprince_watk18 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (158.0f, G->ad_dprince_watk18);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:314
void ad_dprince_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk18);
	// void() ad_dprince_watk18 =[ $w_attack18,ad_dprince_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (159.0f, G->ad_dprince_watk19);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:315
void ad_dprince_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk19);
	// void() ad_dprince_watk19 =[ $w_attack19,ad_dprince_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (160.0f, G->ad_dprince_watk20);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:316
void ad_dprince_watk20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk20);
	// void() ad_dprince_watk20 =[ $w_attack20,ad_dprince_watk21 ] {ad_ai_charge(6);};
	self.state (161.0f, G->ad_dprince_watk21);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_dprince.qc:317
void ad_dprince_watk21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk21);
	// void() ad_dprince_watk21 =[ $w_attack21,ad_dprince_watk22 ] {ad_ai_charge(7);};
	self.state (162.0f, G->ad_dprince_watk22);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dprince.qc:318
void ad_dprince_watk22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_watk22);
	// void() ad_dprince_watk22 =[ $w_attack22,ad_dprince_run1 ] {ad_ai_charge(3);};
	self.state (163.0f, G->ad_dprince_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dprince.qc:328
void ad_dprince_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_melee);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_dprince_smash1();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_dprince_smash1 (self);
		// };
		return;
	}
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dprince_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_dprince_slice1 (self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_dprince_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		qc::ad_dprince_smash1 (self);
		// };
		return;
	}
	// ad_dprince_watk1 ();
	qc::ad_dprince_watk1 (self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dprince.qc:349
void ad_dprince_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_rocket);
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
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
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_DPRINCEBOLT + (ad_skill * ad_SPEED_DPRINCESKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	// ad_avel = ad_avel = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	ad_avel = QV (OFS_RETURN);
	ad_avel = QV (OFS_RETURN);
	// ad_Launch_Missile(ad_org, ad_dir, ad_avel, ad_CT_PROJ_DPRINCE1, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DPRINCE1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dprince.qc:374
void ad_dprince_hazard (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_hazard);
	float ad_targetang, ad_haz_loop;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// if (ad_skill <= ad_SKILL_NORMAL) ad_haz_loop = 1;
	if (G->ad_skill <= G->TRUE_)
	{
		ad_haz_loop = 1.0f;
		// else ad_haz_loop = 2;
	}
	else
	{
		ad_haz_loop = 2.0f;
		// while(ad_haz_loop > 0) {
	}
	for (;;)
	{
		frame.loop ();
		if (!(ad_haz_loop > 0.0f))
			break;
		// ad_haz_loop = ad_haz_loop - 1;
		ad_haz_loop = ad_haz_loop - 1.0f;
		// ad_torg = self.enemy.origin;
		ad_torg = E (self->enemy)->origin;
		// if (ad_haz_loop > 0) {
		if (ad_haz_loop > 0.0f)
		{
			// ad_torg_x = ad_torg_x + (ad_crandom() * 128);
			t3 = QI (qc::ad_crandom () * 128.0f);
			ad_torg.x = ad_torg.x + QF (t3);
			// ad_torg_y = ad_torg_y + (ad_crandom() * 128);
			t3 = QI (qc::ad_crandom () * 128.0f);
			ad_torg.y = ad_torg.y + QF (t3);
		}
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_DPRINCE);
		ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - ad_org);
		ad_ang = bi::vectoangles (ad_torg - ad_org);
		// ad_ang_x = -ad_targetang;
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = ( (v_forward * (0.75 + random()*0.25)) + (v_right * (ad_offset*0.1)) ) * ad_SPEED_DPRINCE;
		t3 = QI (qbi::random () * 0.25f);
		v0 = G->v_forward * (0.75f + QF (t3));
		ad_dir = (v0 + (G->v_right * (ad_offset * 0.100000001f))) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
		// ad_Launch_Hazard(ad_org, ad_dir, ad_avel, ad_CT_PROJ_DPRINCE2);
		qc::ad_Launch_Hazard (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DPRINCE2);
	}
	// }
	// };
}

// ad/ad_mon_dprince.qc:415
void ad_dprince_magicframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_magicframe);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 561637);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_dprince_magicframe;
	game::self ().set (&qfields::think, G->ad_dprince_magicframe);
	// if (self.ad_weaponstate == 2) {
	if (E (G->self)->ad_weaponstate == 2.0f)
	{
		// if (self.ad_walkframe == 0) self.ad_attack_track = self.enemy.origin;
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			v0 = E (E (G->self)->enemy)->origin;
			game::self ().set (&qfields::ad_attack_track, v0);
			// else ad_ai_trackenemy();
		}
		else
		{
			qc::ad_ai_trackenemy (game::self ());
			// if (self.ad_walkframe == 4 && ad_skill >= ad_SKILL_NORMAL) ad_dprince_rocket();
		}
		if ((E (G->self)->ad_walkframe == 4.0f) && (G->ad_skill >= G->TRUE_))
		{
			qc::ad_dprince_rocket (game::self ());
			// else if (self.ad_walkframe == 6) ad_dprince_rocket();
		}
		else if (E (G->self)->ad_walkframe == 6.0f)
		{
			qc::ad_dprince_rocket (game::self ());
			// else if (self.ad_walkframe == 8 && ad_skill >= ad_SKILL_HARD) ad_dprince_rocket();
		}
		else if ((E (G->self)->ad_walkframe == 8.0f) && (G->ad_skill >= G->VR_ATT_DAGGER_))
		{
			qc::ad_dprince_rocket (game::self ());
		}
		// else {
		// if (self.ad_walkframe <= 5) ad_ai_face();
	}
	else
	{
		if (E (G->self)->ad_walkframe <= 5.0f)
		{
			qc::ad_ai_face (game::self ());
		}
		// if (self.ad_walkframe == 0)
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_DPRINCE);
			F (OFS_RETURN) = qc::ad_SUB_Elevation (game::self (),
			                                       G->IID_LAVA_NAILGUN_,
			                                       E (G->self)->origin,
			                                       E (E (G->self)->enemy)->origin,
			                                       G->VR_TRAILER_CLEAN_RADIUS_);
			game::self ().set (&qfields::ad_attack_elev, F (OFS_RETURN));
			// else if (self.ad_walkframe > 0 && self.ad_walkframe < 5)
		}
		else
		{
			t0 = E (G->self)->ad_walkframe > 0.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe < 5.0f);
			}
			if (t0 && QF (t1))
			{
				// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_DPRINCE);
				F (OFS_RETURN) = qc::ad_SUB_Elevation (game::self (),
				                                       E (G->self)->ad_attack_elev,
				                                       E (G->self)->origin,
				                                       E (E (G->self)->enemy)->origin,
				                                       G->VR_TRAILER_CLEAN_RADIUS_);
				game::self ().set (&qfields::ad_attack_elev, F (OFS_RETURN));
			}
			// if (self.ad_walkframe == 5) ad_dprince_hazard(-2);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 5:
				qc::ad_dprince_hazard (game::self (), -2.0f);
				// else if (self.ad_walkframe == 6) ad_dprince_hazard(-1);
				break;
			case 6:
				qc::ad_dprince_hazard (game::self (), -1.0f);
				// else if (self.ad_walkframe == 7) ad_dprince_hazard(0);
				break;
			case 7:
				qc::ad_dprince_hazard (game::self (), 0.0f);
				// else if (self.ad_walkframe == 8) ad_dprince_hazard(1);
				break;
			case 8:
				qc::ad_dprince_hazard (game::self (), 1.0f);
				// else if (self.ad_walkframe == 9) ad_dprince_hazard(2);
				break;
			case 9:
				qc::ad_dprince_hazard (game::self (), 2.0f);
				// else if (self.ad_walkframe == 10) ad_dprince_hazard(3);
				break;
			case 10:
				qc::ad_dprince_hazard (game::self (), 3.0f);
				break;
		}
		// self.frame = $magicc2 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 165.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 10) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 10.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_dprince.qc:461
void ad_dprince_range ()
{
	const FnFrame frame (fnum::ad_dprince_range);
	// void() ad_dprince_range = { self.ad_walkframe = 0; ad_dprince_magicframe();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_dprince_magicframe ();
}

// ad/ad_mon_dprince.qc:464
void ad_dprince_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painA1);
	// void() ad_dprince_painA1 =[ $painA1, ad_dprince_painA2 ] {};
	game::self ().state (178.0f, G->ad_dprince_painA2);
}

// ad/ad_mon_dprince.qc:465
void ad_dprince_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painA2);
	// void() ad_dprince_painA2 =[ $painA2, ad_dprince_painA3 ] {};
	game::self ().state (179.0f, G->ad_dprince_painA3);
}

// ad/ad_mon_dprince.qc:466
void ad_dprince_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painA3);
	// void() ad_dprince_painA3 =[ $painA3, ad_dprince_painA4 ] {};
	game::self ().state (180.0f, G->ad_dprince_painA4);
}

// ad/ad_mon_dprince.qc:467
void ad_dprince_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painA4);
	// void() ad_dprince_painA4 =[ $painA4, ad_dprince_painA5 ] {};
	game::self ().state (181.0f, G->ad_dprince_painA5);
}

// ad/ad_mon_dprince.qc:468
void ad_dprince_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painA5);
	// void() ad_dprince_painA5 =[ $painA5, ad_dprince_run1 ] {};
	game::self ().state (182.0f, G->ad_dprince_run1);
}

// ad/ad_mon_dprince.qc:471
void ad_dprince_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD1);
	// void() ad_dprince_painD1 =[ $painD1, ad_dprince_painD2 ] {};
	game::self ().state (183.0f, G->ad_dprince_painD2);
}

// ad/ad_mon_dprince.qc:472
void ad_dprince_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD2);
	// void() ad_dprince_painD2 =[ $painD2, ad_dprince_painD3 ] {};
	game::self ().state (184.0f, G->ad_dprince_painD3);
}

// ad/ad_mon_dprince.qc:473
void ad_dprince_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD3);
	// void() ad_dprince_painD3 =[ $painD3, ad_dprince_painD4 ] {};
	game::self ().state (185.0f, G->ad_dprince_painD4);
}

// ad/ad_mon_dprince.qc:474
void ad_dprince_painD4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD4);
	// void() ad_dprince_painD4 =[ $painD4, ad_dprince_painD5 ] {ad_monster_footstep(ad_FALSE); };
	self.state (186.0f, G->ad_dprince_painD5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dprince.qc:475
void ad_dprince_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD5);
	// void() ad_dprince_painD5 =[ $painD5, ad_dprince_painD6 ] {};
	game::self ().state (187.0f, G->ad_dprince_painD6);
}

// ad/ad_mon_dprince.qc:476
void ad_dprince_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD6);
	// void() ad_dprince_painD6 =[ $painD6, ad_dprince_painD7 ] {};
	game::self ().state (188.0f, G->ad_dprince_painD7);
}

// ad/ad_mon_dprince.qc:477
void ad_dprince_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD7);
	// void() ad_dprince_painD7 =[ $painD7, ad_dprince_painD8 ] {};
	game::self ().state (189.0f, G->ad_dprince_painD8);
}

// ad/ad_mon_dprince.qc:478
void ad_dprince_painD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD8);
	// void() ad_dprince_painD8 =[ $painD8, ad_dprince_painD9 ] {ad_monster_footstep(ad_FALSE); };
	self.state (190.0f, G->ad_dprince_painD9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dprince.qc:479
void ad_dprince_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD9);
	// void() ad_dprince_painD9 =[ $painD9, ad_dprince_painD10 ] {};
	game::self ().state (191.0f, G->ad_dprince_painD10);
}

// ad/ad_mon_dprince.qc:480
void ad_dprince_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD10);
	// void() ad_dprince_painD10 =[ $painD10, ad_dprince_painD11 ] {};
	game::self ().state (192.0f, G->ad_dprince_painD11);
}

// ad/ad_mon_dprince.qc:481
void ad_dprince_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_painD11);
	// void() ad_dprince_painD11 =[ $painD11, ad_dprince_run1 ] {};
	game::self ().state (193.0f, G->ad_dprince_run1);
}

// ad/ad_mon_dprince.qc:485
void ad_dprince_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_pain);
	float t0;
	// if (self.spawnflags & ad_MON_GHOST_ONLY) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		return;
	}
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
			// if (random() < 0.85) ad_dprince_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_dprince_painA1 ();
				// else {
				return;
			}
			// ad_dprince_painD1 ();    // Cool stumble, hand over mouth
			qc::ad_dprince_painD1 ();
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
			// ad_dprince_painD1 ();
			qc::ad_dprince_painD1 ();
		}
		// };
	}
}

// ad/ad_mon_dprince.qc:512
void ad_dprince_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die1);
	// void() ad_dprince_die1 =[ $death1, ad_dprince_die2 ] {ad_ai_forward(10);};
	self.state (212.0f, G->ad_dprince_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dprince.qc:513
void ad_dprince_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die2);
	// void() ad_dprince_die2 =[ $death2, ad_dprince_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (213.0f, G->ad_dprince_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dprince.qc:514
void ad_dprince_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die3);
	// void() ad_dprince_die3 =[ $death3, ad_dprince_die4 ] {ad_monster_check_gib();
	game::self ().state (214.0f, G->ad_dprince_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dprince.qc:516
void ad_dprince_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die4);
	// void() ad_dprince_die4 =[ $death4, ad_dprince_die5 ] {};
	game::self ().state (215.0f, G->ad_dprince_die5);
}

// ad/ad_mon_dprince.qc:517
void ad_dprince_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die5);
	// void() ad_dprince_die5 =[ $death5, ad_dprince_die6 ] {};
	game::self ().state (216.0f, G->ad_dprince_die6);
}

// ad/ad_mon_dprince.qc:518
void ad_dprince_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die6);
	// void() ad_dprince_die6 =[ $death6, ad_dprince_die7 ] {
	self.state (217.0f, G->ad_dprince_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_dprince.qc:520
void ad_dprince_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die7);
	// void() ad_dprince_die7 =[ $death7, ad_dprince_die8 ] {};
	game::self ().state (218.0f, G->ad_dprince_die8);
}

// ad/ad_mon_dprince.qc:521
void ad_dprince_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die8);
	// void() ad_dprince_die8 =[ $death8, ad_dprince_die9 ] {ad_ai_forward(10);};
	self.state (219.0f, G->ad_dprince_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dprince.qc:522
void ad_dprince_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die9);
	// void() ad_dprince_die9 =[ $death9, ad_dprince_die10 ] {ad_ai_forward(11);};
	self.state (220.0f, G->ad_dprince_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dprince.qc:523
void ad_dprince_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die10);
	// void() ad_dprince_die10 =[ $death10, ad_dprince_die11 ] {};
	game::self ().state (221.0f, G->ad_dprince_die11);
}

// ad/ad_mon_dprince.qc:524
void ad_dprince_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die11);
	// void() ad_dprince_die11 =[ $death11, ad_dprince_die12 ] {ad_monster_death_postcheck();};
	self.state (222.0f, G->ad_dprince_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dprince.qc:525
void ad_dprince_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die12);
	// void() ad_dprince_die12 =[ $death12, ad_dprince_die12 ] {ad_monster_deadbody_check();};
	self.state (223.0f, G->ad_dprince_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dprince.qc:528
void ad_dprince_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb1);
	// void() ad_dprince_dieb1 =[ $deathb1, ad_dprince_dieb2 ] {};
	game::self ().state (224.0f, G->ad_dprince_dieb2);
}

// ad/ad_mon_dprince.qc:529
void ad_dprince_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb2);
	// void() ad_dprince_dieb2 =[ $deathb2, ad_dprince_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (225.0f, G->ad_dprince_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dprince.qc:530
void ad_dprince_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb3);
	// void() ad_dprince_dieb3 =[ $deathb3, ad_dprince_dieb4 ] {ad_monster_check_gib();
	game::self ().state (226.0f, G->ad_dprince_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dprince.qc:532
void ad_dprince_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb4);
	// void() ad_dprince_dieb4 =[ $deathb4, ad_dprince_dieb5 ] {};
	game::self ().state (227.0f, G->ad_dprince_dieb5);
}

// ad/ad_mon_dprince.qc:533
void ad_dprince_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb5);
	// void() ad_dprince_dieb5 =[ $deathb5, ad_dprince_dieb6 ] {};
	game::self ().state (228.0f, G->ad_dprince_dieb6);
}

// ad/ad_mon_dprince.qc:534
void ad_dprince_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb6);
	// void() ad_dprince_dieb6 =[ $deathb6, ad_dprince_dieb7 ] {};
	game::self ().state (229.0f, G->ad_dprince_dieb7);
}

// ad/ad_mon_dprince.qc:535
void ad_dprince_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb7);
	// void() ad_dprince_dieb7 =[ $deathb7, ad_dprince_dieb8 ] {};
	game::self ().state (230.0f, G->ad_dprince_dieb8);
}

// ad/ad_mon_dprince.qc:536
void ad_dprince_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb8);
	// void() ad_dprince_dieb8 =[ $deathb8, ad_dprince_dieb9 ] {};
	game::self ().state (231.0f, G->ad_dprince_dieb9);
}

// ad/ad_mon_dprince.qc:537
void ad_dprince_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb9);
	// void() ad_dprince_dieb9 =[ $deathb9, ad_dprince_dieb10 ] {
	self.state (232.0f, G->ad_dprince_dieb10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_);
}

// ad/ad_mon_dprince.qc:539
void ad_dprince_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb10);
	// void() ad_dprince_dieb10 =[ $deathb10, ad_dprince_dieb11 ] {};
	game::self ().state (233.0f, G->ad_dprince_dieb11);
}

// ad/ad_mon_dprince.qc:540
void ad_dprince_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb11);
	// void() ad_dprince_dieb11 =[ $deathb11, ad_dprince_dieb12 ] {};
	game::self ().state (234.0f, G->ad_dprince_dieb12);
}

// ad/ad_mon_dprince.qc:541
void ad_dprince_dieb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb12);
	// void() ad_dprince_dieb12 =[ $deathb12, ad_dprince_dieb13 ] {};
	game::self ().state (235.0f, G->ad_dprince_dieb13);
}

// ad/ad_mon_dprince.qc:542
void ad_dprince_dieb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb13);
	// void() ad_dprince_dieb13 =[ $deathb13, ad_dprince_dieb14 ] {};
	game::self ().state (236.0f, G->ad_dprince_dieb14);
}

// ad/ad_mon_dprince.qc:543
void ad_dprince_dieb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb14);
	// void() ad_dprince_dieb14 =[ $deathb14, ad_dprince_dieb15 ] {};
	game::self ().state (237.0f, G->ad_dprince_dieb15);
}

// ad/ad_mon_dprince.qc:544
void ad_dprince_dieb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb15);
	// void() ad_dprince_dieb15 =[ $deathb15, ad_dprince_dieb16 ] {};
	game::self ().state (238.0f, G->ad_dprince_dieb16);
}

// ad/ad_mon_dprince.qc:545
void ad_dprince_dieb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb16);
	// void() ad_dprince_dieb16 =[ $deathb16, ad_dprince_dieb17 ] {};
	game::self ().state (239.0f, G->ad_dprince_dieb17);
}

// ad/ad_mon_dprince.qc:546
void ad_dprince_dieb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb17);
	// void() ad_dprince_dieb17 =[ $deathb17, ad_dprince_dieb18 ] {};
	game::self ().state (240.0f, G->ad_dprince_dieb18);
}

// ad/ad_mon_dprince.qc:547
void ad_dprince_dieb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb18);
	// void() ad_dprince_dieb18 =[ $deathb18, ad_dprince_dieb19 ] {};
	game::self ().state (241.0f, G->ad_dprince_dieb19);
}

// ad/ad_mon_dprince.qc:548
void ad_dprince_dieb19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb19);
	// void() ad_dprince_dieb19 =[ $deathb19, ad_dprince_dieb20 ] {ad_monster_death_postcheck();};
	self.state (242.0f, G->ad_dprince_dieb20);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dprince.qc:549
void ad_dprince_dieb20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_dieb20);
	// void() ad_dprince_dieb20 =[ $deathb20, ad_dprince_dieb20 ] {ad_monster_deadbody_check();};
	self.state (243.0f, G->ad_dprince_dieb20);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dprince.qc:553
void ad_dprince_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dprince_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dprince_die1 (game::self ());
			// };
			return;
		}
		// else ad_dprince_dieb1 ();
		qc::ad_dprince_dieb1 ();
	}
	// };
}

// ad/ad_mon_dprince.qc:567
void ad_dprince_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_sword_sound);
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

// ad/ad_mon_dprince.qc:579
void ad_monster_dprince ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dprince);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dprince.mdl";   // New Hell Knight
	self.set (&qfields::mdl, qstr::progs_mon_dprince_mdl);
	// self.ad_headmdl = "progs/h_dprince.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_dprince_mdl);
	// self.ad_gib1mdl = "progs/w_dprincesword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_dprincesword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, qstr::empty);
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, qstr::empty);
	}
	// if (self.spawnflags & ad_MON_DPRINCE_FIRE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_exactskin = 1;      // Red armour
		self.set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = 1;      // Red sword
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_RED;
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj1 = ad_MODEL_PROJ_DPRINCE1R; // Steering rocket
		self.set (&qfields::ad_attack_proj1, game::Str (G->ad_MODEL_PROJ_DPRINCE1R));
		// self.ad_attack_proj2 = ad_MODEL_PROJ_DPRINCE2R; // Red hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_DPRINCE2R));
		// else {
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_BLUE;
	}
	else
	{
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj1 = ad_MODEL_PROJ_DPRINCE1B; // Steering rocket
		self.set (&qfields::ad_attack_proj1, game::Str (G->ad_MODEL_PROJ_DPRINCE1B));
		// self.ad_attack_proj2 = ad_MODEL_PROJ_DPRINCE2B; // Blue hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_DPRINCE2B));
		// precache_model (self.ad_attack_proj1);
	}
	bi::precache_model (self->ad_attack_proj1);
	// precache_model (self.ad_attack_proj2);
	bi::precache_model (self->ad_attack_proj2);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound ("dknight/dprince_miss.wav");
	bi::precache_sound (qstr::dknight_dprince_miss_wav);
	// self.ad_sight_sound = "hknight/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::hknight_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
	// self.ad_death_sound = "hknight/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::hknight_death1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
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
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 4; // High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 4.0f);
	}
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '20 0 8';  // Middle of body (id location)
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 8.0f));
	// self.ad_attack_count = 6;    // Default floor projectiles
	self.set (&qfields::ad_attack_count, 6.0f);
	// self.ad_deathstring = " was annihilated by a Dark Prince\n";
	self.set (&qfields::ad_deathstring, qstr::was_annihilated_by_a_dark_prince);
	// self.ad_resist_shells = self.ad_resist_nails = self.ad_resist_rockets = 0;
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_cells = 0.75;
	self.set (&qfields::ad_resist_cells, 0.75f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_th_checkattack = ad_DPrinceCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DPrinceCheckAttack);
	// self.ad_th_stand = ad_dprince_stand1;
	self.set (&qfields::ad_th_stand, G->ad_dprince_stand1);
	// self.ad_th_walk = ad_dprince_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dprince_walk1);
	// self.ad_th_run = ad_dprince_run1;
	self.set (&qfields::ad_th_run, G->ad_dprince_run1);
	// self.ad_th_melee = ad_dprince_melee;
	self.set (&qfields::ad_th_melee, G->ad_dprince_melee);
	// self.ad_th_charge = ad_dprince_char_a1;
	self.set (&qfields::ad_th_charge, G->ad_dprince_char_a1);
	// self.ad_th_missile = ad_dprince_range;
	self.set (&qfields::ad_th_missile, G->ad_dprince_range);
	// self.ad_th_pain = ad_dprince_pain;
	self.set (&qfields::ad_th_pain, G->ad_dprince_pain);
	// self.ad_th_die = ad_dprince_die;
	self.set (&qfields::ad_th_die, G->ad_dprince_die);
	// self.ad_meleeattack = rint(random()*3);
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// self.ad_classtype = ad_CT_MONDPRINCE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDPRINCE);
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
void ad_dprince_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA1 ();
	QCPP_DONEG ();
}
void ad_dprince_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA2 ();
	QCPP_DONEG ();
}
void ad_dprince_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA3 ();
	QCPP_DONEG ();
}
void ad_dprince_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA4 ();
	QCPP_DONEG ();
}
void ad_dprince_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA5 ();
	QCPP_DONEG ();
}
void ad_dprince_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA6 ();
	QCPP_DONEG ();
}
void ad_dprince_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA7 ();
	QCPP_DONEG ();
}
void ad_dprince_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA8 ();
	QCPP_DONEG ();
}
void ad_dprince_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA9 ();
	QCPP_DONEG ();
}
void ad_dprince_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA10 ();
	QCPP_DONEG ();
}
void ad_dprince_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA11 ();
	QCPP_DONEG ();
}
void ad_dprince_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standA12 ();
	QCPP_DONEG ();
}
void ad_dprince_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB1 ();
	QCPP_DONEG ();
}
void ad_dprince_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB2 ();
	QCPP_DONEG ();
}
void ad_dprince_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB3 ();
	QCPP_DONEG ();
}
void ad_dprince_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB4 ();
	QCPP_DONEG ();
}
void ad_dprince_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB5 ();
	QCPP_DONEG ();
}
void ad_dprince_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB6 ();
	QCPP_DONEG ();
}
void ad_dprince_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB7 ();
	QCPP_DONEG ();
}
void ad_dprince_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB8 ();
	QCPP_DONEG ();
}
void ad_dprince_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB9 ();
	QCPP_DONEG ();
}
void ad_dprince_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB10 ();
	QCPP_DONEG ();
}
void ad_dprince_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB11 ();
	QCPP_DONEG ();
}
void ad_dprince_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB12 ();
	QCPP_DONEG ();
}
void ad_dprince_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB13 ();
	QCPP_DONEG ();
}
void ad_dprince_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB14 ();
	QCPP_DONEG ();
}
void ad_dprince_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB15 ();
	QCPP_DONEG ();
}
void ad_dprince_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB16 ();
	QCPP_DONEG ();
}
void ad_dprince_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB17 ();
	QCPP_DONEG ();
}
void ad_dprince_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB18 ();
	QCPP_DONEG ();
}
void ad_dprince_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB19 ();
	QCPP_DONEG ();
}
void ad_dprince_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB20 ();
	QCPP_DONEG ();
}
void ad_dprince_standB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB21 ();
	QCPP_DONEG ();
}
void ad_dprince_standB22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB22 ();
	QCPP_DONEG ();
}
void ad_dprince_standB23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB23 ();
	QCPP_DONEG ();
}
void ad_dprince_standB24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standB24 ();
	QCPP_DONEG ();
}
void ad_dprince_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC1 ();
	QCPP_DONEG ();
}
void ad_dprince_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC2 ();
	QCPP_DONEG ();
}
void ad_dprince_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC3 ();
	QCPP_DONEG ();
}
void ad_dprince_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC4 ();
	QCPP_DONEG ();
}
void ad_dprince_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC5 ();
	QCPP_DONEG ();
}
void ad_dprince_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC6 ();
	QCPP_DONEG ();
}
void ad_dprince_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC7 ();
	QCPP_DONEG ();
}
void ad_dprince_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC8 ();
	QCPP_DONEG ();
}
void ad_dprince_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC9 ();
	QCPP_DONEG ();
}
void ad_dprince_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC10 ();
	QCPP_DONEG ();
}
void ad_dprince_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC11 ();
	QCPP_DONEG ();
}
void ad_dprince_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC12 ();
	QCPP_DONEG ();
}
void ad_dprince_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC13 ();
	QCPP_DONEG ();
}
void ad_dprince_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC14 ();
	QCPP_DONEG ();
}
void ad_dprince_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC15 ();
	QCPP_DONEG ();
}
void ad_dprince_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC16 ();
	QCPP_DONEG ();
}
void ad_dprince_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC17 ();
	QCPP_DONEG ();
}
void ad_dprince_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC18 ();
	QCPP_DONEG ();
}
void ad_dprince_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC19 ();
	QCPP_DONEG ();
}
void ad_dprince_standC20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC20 ();
	QCPP_DONEG ();
}
void ad_dprince_standC21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC21 ();
	QCPP_DONEG ();
}
void ad_dprince_standC22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC22 ();
	QCPP_DONEG ();
}
void ad_dprince_standC23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC23 ();
	QCPP_DONEG ();
}
void ad_dprince_standC24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standC24 ();
	QCPP_DONEG ();
}
void ad_dprince_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD1 ();
	QCPP_DONEG ();
}
void ad_dprince_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD2 ();
	QCPP_DONEG ();
}
void ad_dprince_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD3 ();
	QCPP_DONEG ();
}
void ad_dprince_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD4 ();
	QCPP_DONEG ();
}
void ad_dprince_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD5 ();
	QCPP_DONEG ();
}
void ad_dprince_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD6 ();
	QCPP_DONEG ();
}
void ad_dprince_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD7 ();
	QCPP_DONEG ();
}
void ad_dprince_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD8 ();
	QCPP_DONEG ();
}
void ad_dprince_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD9 ();
	QCPP_DONEG ();
}
void ad_dprince_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD10 ();
	QCPP_DONEG ();
}
void ad_dprince_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD11 ();
	QCPP_DONEG ();
}
void ad_dprince_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD12 ();
	QCPP_DONEG ();
}
void ad_dprince_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD13 ();
	QCPP_DONEG ();
}
void ad_dprince_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD14 ();
	QCPP_DONEG ();
}
void ad_dprince_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD15 ();
	QCPP_DONEG ();
}
void ad_dprince_standD16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD16 ();
	QCPP_DONEG ();
}
void ad_dprince_standD17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD17 ();
	QCPP_DONEG ();
}
void ad_dprince_standD18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD18 ();
	QCPP_DONEG ();
}
void ad_dprince_standD19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD19 ();
	QCPP_DONEG ();
}
void ad_dprince_standD20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_standD20 ();
	QCPP_DONEG ();
}
void ad_dprince_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand1 ();
	QCPP_DONEG ();
}
void ad_dprince_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand2 ();
	QCPP_DONEG ();
}
void ad_dprince_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand3 ();
	QCPP_DONEG ();
}
void ad_dprince_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand4 ();
	QCPP_DONEG ();
}
void ad_dprince_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand5 ();
	QCPP_DONEG ();
}
void ad_dprince_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand6 ();
	QCPP_DONEG ();
}
void ad_dprince_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand7 ();
	QCPP_DONEG ();
}
void ad_dprince_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand8 ();
	QCPP_DONEG ();
}
void ad_dprince_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand9 ();
	QCPP_DONEG ();
}
void ad_dprince_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand10 ();
	QCPP_DONEG ();
}
void ad_dprince_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand11 ();
	QCPP_DONEG ();
}
void ad_dprince_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_stand12 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk1 ();
	QCPP_DONEG ();
}
void ad_dprince_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk2 ();
	QCPP_DONEG ();
}
void ad_dprince_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk3 ();
	QCPP_DONEG ();
}
void ad_dprince_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk4 ();
	QCPP_DONEG ();
}
void ad_dprince_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk5 ();
	QCPP_DONEG ();
}
void ad_dprince_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk6 ();
	QCPP_DONEG ();
}
void ad_dprince_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk7 ();
	QCPP_DONEG ();
}
void ad_dprince_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk8 ();
	QCPP_DONEG ();
}
void ad_dprince_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk9 ();
	QCPP_DONEG ();
}
void ad_dprince_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk10 ();
	QCPP_DONEG ();
}
void ad_dprince_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk11 ();
	QCPP_DONEG ();
}
void ad_dprince_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk12 ();
	QCPP_DONEG ();
}
void ad_dprince_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk13 ();
	QCPP_DONEG ();
}
void ad_dprince_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_walk14 ();
	QCPP_DONEG ();
}
void ad_dprince_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run1 ();
	QCPP_DONEG ();
}
void ad_dprince_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run2 ();
	QCPP_DONEG ();
}
void ad_dprince_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run3 ();
	QCPP_DONEG ();
}
void ad_dprince_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run4 ();
	QCPP_DONEG ();
}
void ad_dprince_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run5 ();
	QCPP_DONEG ();
}
void ad_dprince_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_run6 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a1 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_char_a2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a2 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a3 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a4 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_char_a5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a5 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_char_a6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a6 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a7 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a8 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a9 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a10 ();
	QCPP_DONEG ();
}
void ad_dprince_char_a11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a11 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_char_a12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_a12 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_char_b1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b1 ();
	QCPP_DONEG ();
}
void ad_dprince_char_b2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b2 ();
	QCPP_DONEG ();
}
void ad_dprince_char_b3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b3 ();
	QCPP_DONEG ();
}
void ad_dprince_char_b4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b4 ();
	QCPP_DONEG ();
}
void ad_dprince_char_b5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b5 ();
	QCPP_DONEG ();
}
void ad_dprince_char_b6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_char_b6 ();
	QCPP_DONEG ();
}
void ad_dprince_slice1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice1 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_slice2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice2 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_slice3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice3 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_slice4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice4 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_slice5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice5 ();
	QCPP_DONEG ();
}
void ad_dprince_slice6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice6 ();
	QCPP_DONEG ();
}
void ad_dprince_slice7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice7 ();
	QCPP_DONEG ();
}
void ad_dprince_slice8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice8 ();
	QCPP_DONEG ();
}
void ad_dprince_slice9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice9 ();
	QCPP_DONEG ();
}
void ad_dprince_slice10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice10 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_slice11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_slice11 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash6 ();
	QCPP_DONEG ();
}
void ad_dprince_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash7 ();
	QCPP_DONEG ();
}
void ad_dprince_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash8 ();
	QCPP_DONEG ();
}
void ad_dprince_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash9 ();
	QCPP_DONEG ();
}
void ad_dprince_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash10 ();
	QCPP_DONEG ();
}
void ad_dprince_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_smash11 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk1 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk2 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk3 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk4 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk5 ();
	QCPP_DONEG ();
}
void ad_dprince_watk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk6 ();
	QCPP_DONEG ();
}
void ad_dprince_watk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk7 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk8 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk9 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk10 ();
	QCPP_DONEG ();
}
void ad_dprince_watk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk11 ();
	QCPP_DONEG ();
}
void ad_dprince_watk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk12 ();
	QCPP_DONEG ();
}
void ad_dprince_watk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk13 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk14 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk15 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk16 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk17 ();
	QCPP_DONEG ();
}
void ad_dprince_watk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk18 ();
	QCPP_DONEG ();
}
void ad_dprince_watk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk19 ();
	QCPP_DONEG ();
}
void ad_dprince_watk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk20 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk21 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_watk22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_watk22 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_rocket (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_hazard ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_hazard (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dprince_magicframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_magicframe ();
	QCPP_DONEG ();
}
void ad_dprince_range ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_range ();
	QCPP_DONEG ();
}
void ad_dprince_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painA1 ();
	QCPP_DONEG ();
}
void ad_dprince_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painA2 ();
	QCPP_DONEG ();
}
void ad_dprince_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painA3 ();
	QCPP_DONEG ();
}
void ad_dprince_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painA4 ();
	QCPP_DONEG ();
}
void ad_dprince_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painA5 ();
	QCPP_DONEG ();
}
void ad_dprince_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD1 ();
	QCPP_DONEG ();
}
void ad_dprince_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD2 ();
	QCPP_DONEG ();
}
void ad_dprince_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD3 ();
	QCPP_DONEG ();
}
void ad_dprince_painD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD4 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_painD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD5 ();
	QCPP_DONEG ();
}
void ad_dprince_painD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD6 ();
	QCPP_DONEG ();
}
void ad_dprince_painD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD7 ();
	QCPP_DONEG ();
}
void ad_dprince_painD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_painD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD9 ();
	QCPP_DONEG ();
}
void ad_dprince_painD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD10 ();
	QCPP_DONEG ();
}
void ad_dprince_painD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_painD11 ();
	QCPP_DONEG ();
}
void ad_dprince_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dprince_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die2 ();
	QCPP_DONEG ();
}
void ad_dprince_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die3 ();
	QCPP_DONEG ();
}
void ad_dprince_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die4 ();
	QCPP_DONEG ();
}
void ad_dprince_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die5 ();
	QCPP_DONEG ();
}
void ad_dprince_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die7 ();
	QCPP_DONEG ();
}
void ad_dprince_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die10 ();
	QCPP_DONEG ();
}
void ad_dprince_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb1 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb2 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb3 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb4 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb5 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb6 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb7 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb8 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb10 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb11 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb12 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb13 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb14 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb15 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb16 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb17 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb18 ();
	QCPP_DONEG ();
}
void ad_dprince_dieb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb19 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_dieb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_dieb20 (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die ();
	QCPP_DONEG ();
}
void ad_dprince_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dprince ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dprince ();
	QCPP_DONEG ();
}
} // namespace qct
