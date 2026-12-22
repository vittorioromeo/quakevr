// ad_mon_hknight.cpp -- the game code of QuakeC's ad/ad_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_hknight.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int ad_finaldest_x = 3068;
constexpr int ad_finaldest_y = 3069;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hknight_stand1 = 11704;
constexpr int ad_hknight_stand2 = 11705;
constexpr int ad_hknight_stand3 = 11706;
constexpr int ad_hknight_stand4 = 11707;
constexpr int ad_hknight_stand5 = 11708;
constexpr int ad_hknight_stand6 = 11709;
constexpr int ad_hknight_stand7 = 11710;
constexpr int ad_hknight_stand8 = 11711;
constexpr int ad_hknight_stand9 = 11712;
constexpr int ad_hknight_walk1 = 11713;
constexpr int ad_hknight_walk2 = 11714;
constexpr int ad_hknight_walk3 = 11715;
constexpr int ad_hknight_walk4 = 11716;
constexpr int ad_hknight_walk5 = 11717;
constexpr int ad_hknight_walk6 = 11718;
constexpr int ad_hknight_walk7 = 11719;
constexpr int ad_hknight_walk8 = 11720;
constexpr int ad_hknight_walk9 = 11721;
constexpr int ad_hknight_walk10 = 11722;
constexpr int ad_hknight_walk11 = 11723;
constexpr int ad_hknight_walk12 = 11724;
constexpr int ad_hknight_walk13 = 11725;
constexpr int ad_hknight_walk14 = 11726;
constexpr int ad_hknight_walk15 = 11727;
constexpr int ad_hknight_walk16 = 11728;
constexpr int ad_hknight_walk17 = 11729;
constexpr int ad_hknight_walk18 = 11730;
constexpr int ad_hknight_walk19 = 11731;
constexpr int ad_hknight_walk20 = 11732;
constexpr int ad_CheckForCharge = 11733;
constexpr int ad_hknight_run1 = 11734;
constexpr int ad_hknight_run2 = 11735;
constexpr int ad_hknight_run3 = 11736;
constexpr int ad_hknight_run4 = 11737;
constexpr int ad_hknight_run5 = 11738;
constexpr int ad_hknight_run6 = 11739;
constexpr int ad_hknight_run7 = 11740;
constexpr int ad_hknight_run8 = 11741;
constexpr int ad_hknight_char_a1 = 11742;
constexpr int ad_hknight_char_a2 = 11743;
constexpr int ad_hknight_char_a3 = 11744;
constexpr int ad_hknight_char_a4 = 11745;
constexpr int ad_hknight_char_a5 = 11746;
constexpr int ad_hknight_char_a6 = 11747;
constexpr int ad_hknight_char_a7 = 11748;
constexpr int ad_hknight_char_a8 = 11749;
constexpr int ad_hknight_char_a9 = 11750;
constexpr int ad_hknight_char_a10 = 11751;
constexpr int ad_hknight_char_a11 = 11752;
constexpr int ad_hknight_char_a12 = 11753;
constexpr int ad_hknight_char_a13 = 11754;
constexpr int ad_hknight_char_a14 = 11755;
constexpr int ad_hknight_char_a15 = 11756;
constexpr int ad_hknight_char_a16 = 11757;
constexpr int ad_CheckContinueCharge = 11758;
constexpr int ad_hknight_char_b1 = 11759;
constexpr int ad_hknight_char_b2 = 11760;
constexpr int ad_hknight_char_b3 = 11761;
constexpr int ad_hknight_char_b4 = 11762;
constexpr int ad_hknight_char_b5 = 11763;
constexpr int ad_hknight_char_b6 = 11764;
constexpr int ad_hknight_slice1 = 11765;
constexpr int ad_hknight_slice2 = 11766;
constexpr int ad_hknight_slice3 = 11767;
constexpr int ad_hknight_slice4 = 11768;
constexpr int ad_hknight_slice5 = 11769;
constexpr int ad_hknight_slice6 = 11770;
constexpr int ad_hknight_slice7 = 11771;
constexpr int ad_hknight_slice8 = 11772;
constexpr int ad_hknight_slice9 = 11773;
constexpr int ad_hknight_slice10 = 11774;
constexpr int ad_hknight_smash1 = 11775;
constexpr int ad_hknight_smash2 = 11776;
constexpr int ad_hknight_smash3 = 11777;
constexpr int ad_hknight_smash4 = 11778;
constexpr int ad_hknight_smash5 = 11779;
constexpr int ad_hknight_smash6 = 11780;
constexpr int ad_hknight_smash7 = 11781;
constexpr int ad_hknight_smash8 = 11782;
constexpr int ad_hknight_smash9 = 11783;
constexpr int ad_hknight_smash10 = 11784;
constexpr int ad_hknight_smash11 = 11785;
constexpr int ad_hknight_watk1 = 11786;
constexpr int ad_hknight_watk2 = 11787;
constexpr int ad_hknight_watk3 = 11788;
constexpr int ad_hknight_watk4 = 11789;
constexpr int ad_hknight_watk5 = 11790;
constexpr int ad_hknight_watk6 = 11791;
constexpr int ad_hknight_watk7 = 11792;
constexpr int ad_hknight_watk8 = 11793;
constexpr int ad_hknight_watk9 = 11794;
constexpr int ad_hknight_watk10 = 11795;
constexpr int ad_hknight_watk11 = 11796;
constexpr int ad_hknight_watk12 = 11797;
constexpr int ad_hknight_watk13 = 11798;
constexpr int ad_hknight_watk14 = 11799;
constexpr int ad_hknight_watk15 = 11800;
constexpr int ad_hknight_watk16 = 11801;
constexpr int ad_hknight_watk17 = 11802;
constexpr int ad_hknight_watk18 = 11803;
constexpr int ad_hknight_watk19 = 11804;
constexpr int ad_hknight_watk20 = 11805;
constexpr int ad_hknight_watk21 = 11806;
constexpr int ad_hknight_watk22 = 11807;
constexpr int ad_hknight_melee = 11808;
constexpr int ad_hknight_shot = 11809;
constexpr int ad_hknight_magica1 = 11810;
constexpr int ad_hknight_magica2 = 11811;
constexpr int ad_hknight_magica3 = 11812;
constexpr int ad_hknight_magica4 = 11813;
constexpr int ad_hknight_magica5 = 11814;
constexpr int ad_hknight_magica6 = 11815;
constexpr int ad_hknight_magica7 = 11816;
constexpr int ad_hknight_magica8 = 11817;
constexpr int ad_hknight_magica9 = 11818;
constexpr int ad_hknight_magica10 = 11819;
constexpr int ad_hknight_magica11 = 11820;
constexpr int ad_hknight_magica12 = 11821;
constexpr int ad_hknight_magica13 = 11822;
constexpr int ad_hknight_magica14 = 11823;
constexpr int ad_hknight_magicb1 = 11824;
constexpr int ad_hknight_magicb2 = 11825;
constexpr int ad_hknight_magicb3 = 11826;
constexpr int ad_hknight_magicb4 = 11827;
constexpr int ad_hknight_magicb5 = 11828;
constexpr int ad_hknight_magicb6 = 11829;
constexpr int ad_hknight_magicb7 = 11830;
constexpr int ad_hknight_magicb8 = 11831;
constexpr int ad_hknight_magicb9 = 11832;
constexpr int ad_hknight_magicb10 = 11833;
constexpr int ad_hknight_magicb11 = 11834;
constexpr int ad_hknight_magicb12 = 11835;
constexpr int ad_hknight_magicb13 = 11836;
constexpr int ad_hknight_magicc1 = 11837;
constexpr int ad_hknight_magicc2 = 11838;
constexpr int ad_hknight_magicc3 = 11839;
constexpr int ad_hknight_magicc4 = 11840;
constexpr int ad_hknight_magicc5 = 11841;
constexpr int ad_hknight_magicc6 = 11842;
constexpr int ad_hknight_magicc7 = 11843;
constexpr int ad_hknight_magicc8 = 11844;
constexpr int ad_hknight_magicc9 = 11845;
constexpr int ad_hknight_magicc10 = 11846;
constexpr int ad_hknight_magicc11 = 11847;
constexpr int ad_hknight_create_attachment = 11848;
constexpr int ad_hknight_remove_attachment = 11849;
constexpr int ad_hknight_pointfire = 11850;
constexpr int ad_hknight_pointsetup = 11851;
constexpr int ad_hknight_pain1 = 11852;
constexpr int ad_hknight_pain2 = 11853;
constexpr int ad_hknight_pain3 = 11854;
constexpr int ad_hknight_pain4 = 11855;
constexpr int ad_hknight_pain5 = 11856;
constexpr int ad_hknight_pain = 11857;
constexpr int ad_hknight_die1 = 11858;
constexpr int ad_hknight_die2 = 11859;
constexpr int ad_hknight_die3 = 11860;
constexpr int ad_hknight_die4 = 11861;
constexpr int ad_hknight_die5 = 11862;
constexpr int ad_hknight_die6 = 11863;
constexpr int ad_hknight_die7 = 11864;
constexpr int ad_hknight_die8 = 11865;
constexpr int ad_hknight_die9 = 11866;
constexpr int ad_hknight_die10 = 11867;
constexpr int ad_hknight_die11 = 11868;
constexpr int ad_hknight_die12 = 11869;
constexpr int ad_hknight_dieb1 = 11870;
constexpr int ad_hknight_dieb2 = 11871;
constexpr int ad_hknight_dieb3 = 11872;
constexpr int ad_hknight_dieb4 = 11873;
constexpr int ad_hknight_dieb5 = 11874;
constexpr int ad_hknight_dieb6 = 11875;
constexpr int ad_hknight_dieb7 = 11876;
constexpr int ad_hknight_dieb8 = 11877;
constexpr int ad_hknight_dieb9 = 11878;
constexpr int ad_hknight_die = 11879;
constexpr int ad_hknight_sword_sound = 11880;
constexpr int ad_hknight_aistates = 11881;
constexpr int ad_hknight_wakeup = 11882;
constexpr int ad_hknight_pointwakeup = 11883;
constexpr int ad_hknight_pointpain = 11884;
constexpr int ad_hknight_pointuse = 11885;
constexpr int ad_monster_hell_knight = 11886;
constexpr int ad_monster_hell_pointknight = 11887;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm pointing_knight_invalid_target_nl {68715}; // "......... Pointing knight invalid target!\n"
constexpr game::StrImm pointing_knight_needs_target_nl {68736}; // "......... Pointing knight needs target!\n"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_mon_hknight_glow_mdl {68725}; // "progs/mon_hknight_glow.mdl"
constexpr game::StrImm progs_mon_hknight_mdl {68581}; // "progs/mon_hknight.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm statue_comidle_wav {68721}; // "statue/comidle.wav"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_hurt_wav {68723}; // "statue/hurt.wav"
constexpr game::StrImm statue_idle1_wav {68719}; // "statue/idle1.wav"
constexpr game::StrImm statue_idle2_wav {68720}; // "statue/idle2.wav"
constexpr game::StrImm statue_sight_wav {68722}; // "statue/sight.wav"
constexpr game::StrImm was_slain_by_a_hell_knight {68724}; // " was slain by a Hell Knight\n"
constexpr game::StrImm was_smashed_by_a_stone_hell {68735}; // " was smashed by a Stone Hell Knight\n"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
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

// ad/ad_mon_hknight.qc:71
void ad_hknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand1);
	// void() ad_hknight_stand1 =[ $stand1, ad_hknight_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_hknight_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:72
void ad_hknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand2);
	// void() ad_hknight_stand2 =[ $stand2, ad_hknight_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_hknight_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:73
void ad_hknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand3);
	// void() ad_hknight_stand3 =[ $stand3, ad_hknight_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_hknight_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:74
void ad_hknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand4);
	// void() ad_hknight_stand4 =[ $stand4, ad_hknight_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_hknight_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:75
void ad_hknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand5);
	// void() ad_hknight_stand5 =[ $stand5, ad_hknight_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_hknight_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:76
void ad_hknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand6);
	// void() ad_hknight_stand6 =[ $stand6, ad_hknight_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_hknight_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:77
void ad_hknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand7);
	// void() ad_hknight_stand7 =[ $stand7, ad_hknight_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_hknight_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:78
void ad_hknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand8);
	// void() ad_hknight_stand8 =[ $stand8, ad_hknight_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_hknight_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:79
void ad_hknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand9);
	// void() ad_hknight_stand9 =[ $stand9, ad_hknight_stand1 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_hknight_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hknight.qc:82
void ad_hknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk1);
	// void() ad_hknight_walk1 =[ $walk1,  ad_hknight_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().state (9.0f, G->ad_hknight_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:83
void ad_hknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk2);
	// void() ad_hknight_walk2 =[ $walk2,  ad_hknight_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (10.0f, G->ad_hknight_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_hknight.qc:84
void ad_hknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk3);
	// void() ad_hknight_walk3 =[ $walk3,  ad_hknight_walk4 ] {ad_ai_walk(5);};
	game::self ().state (11.0f, G->ad_hknight_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_hknight.qc:85
void ad_hknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk4);
	// void() ad_hknight_walk4 =[ $walk4,  ad_hknight_walk5 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_hknight_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hknight.qc:86
void ad_hknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk5);
	// void() ad_hknight_walk5 =[ $walk5,  ad_hknight_walk6 ] {ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_hknight_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hknight.qc:87
void ad_hknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk6);
	// void() ad_hknight_walk6 =[ $walk6,  ad_hknight_walk7 ] {ad_ai_walk(2);};
	game::self ().state (14.0f, G->ad_hknight_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:88
void ad_hknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk7);
	// void() ad_hknight_walk7 =[ $walk7,  ad_hknight_walk8 ] {ad_ai_walk(2);};
	game::self ().state (15.0f, G->ad_hknight_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:89
void ad_hknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk8);
	// void() ad_hknight_walk8 =[ $walk8,  ad_hknight_walk9 ] {ad_ai_walk(3);};
	game::self ().state (16.0f, G->ad_hknight_walk9);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:90
void ad_hknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk9);
	// void() ad_hknight_walk9 =[ $walk9,  ad_hknight_walk10 ] {ad_ai_walk(3);};
	game::self ().state (17.0f, G->ad_hknight_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:91
void ad_hknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk10);
	// void() ad_hknight_walk10 =[ $walk10, ad_hknight_walk11 ] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_hknight_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hknight.qc:92
void ad_hknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk11);
	// void() ad_hknight_walk11 =[ $walk11, ad_hknight_walk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (19.0f, G->ad_hknight_walk12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:93
void ad_hknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk12);
	// void() ad_hknight_walk12 =[ $walk12, ad_hknight_walk13 ] {ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_hknight_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hknight.qc:94
void ad_hknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk13);
	// void() ad_hknight_walk13 =[ $walk13, ad_hknight_walk14 ] {ad_ai_walk(6);};
	game::self ().state (21.0f, G->ad_hknight_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hknight.qc:95
void ad_hknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk14);
	// void() ad_hknight_walk14 =[ $walk14, ad_hknight_walk15 ] {ad_ai_walk(2);};
	game::self ().state (22.0f, G->ad_hknight_walk15);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:96
void ad_hknight_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk15);
	// void() ad_hknight_walk15 =[ $walk15, ad_hknight_walk16 ] {ad_ai_walk(2);};
	game::self ().state (23.0f, G->ad_hknight_walk16);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:97
void ad_hknight_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk16);
	// void() ad_hknight_walk16 =[ $walk16, ad_hknight_walk17 ] {ad_ai_walk(4);};
	game::self ().state (24.0f, G->ad_hknight_walk17);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hknight.qc:98
void ad_hknight_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk17);
	// void() ad_hknight_walk17 =[ $walk17, ad_hknight_walk18 ] {ad_ai_walk(3);};
	game::self ().state (25.0f, G->ad_hknight_walk18);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:99
void ad_hknight_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk18);
	// void() ad_hknight_walk18 =[ $walk18, ad_hknight_walk19 ] {ad_ai_walk(3);};
	game::self ().state (26.0f, G->ad_hknight_walk19);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:100
void ad_hknight_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk19);
	// void() ad_hknight_walk19 =[ $walk19, ad_hknight_walk20 ] {ad_ai_walk(3);};
	game::self ().state (27.0f, G->ad_hknight_walk20);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hknight.qc:101
void ad_hknight_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk20);
	// void() ad_hknight_walk20 =[ $walk20, ad_hknight_walk1 ] {ad_ai_walk(2);};
	game::self ().state (28.0f, G->ad_hknight_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hknight.qc:105
void ad_CheckForCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckForCharge);
	float t0;
	// ad_enemy_vis = ad_visible(self.enemy);
	G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_movespeed < 0) return;
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		return;
	}
	// if (self.ad_tetherlock) return;
	if (E (G->self)->ad_tetherlock != 0.0f)
	{
		return;
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > ad_MONAI_CHARGEZAXIS) return;
	if (qbi::fabs (E (G->self)->origin.z - E (E (G->self)->enemy)->origin.z) > G->VR_MELEE_JUMP_)
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) return;
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (2);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f);
	// if (self.ad_th_charge) self.ad_th_charge();
	if (E (G->self)->ad_th_charge)
	{
		QCALLD (E (G->self)->ad_th_charge);
		// };
		return;
	}
	// else self.ad_th_run();
	QCALLD (E (G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:127
void ad_hknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run1);
	// void() ad_hknight_run1 =[ $run1,  ad_hknight_run2 ] {ad_monster_idle_sound();
	game::self ().state (29.0f, G->ad_hknight_run2);
	qc::ad_monster_idle_sound (game::self ());
	// ad_ai_run (20); ad_CheckForCharge(); };
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_hknight.qc:129
void ad_hknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run2);
	// void() ad_hknight_run2 =[ $run2,  ad_hknight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (30.0f, G->ad_hknight_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_hknight.qc:130
void ad_hknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run3);
	// void() ad_hknight_run3 =[ $run3,  ad_hknight_run4 ] {ad_ai_run(18);};
	game::self ().state (31.0f, G->ad_hknight_run4);
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_hknight.qc:131
void ad_hknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run4);
	// void() ad_hknight_run4 =[ $run4,  ad_hknight_run5 ] {ad_ai_run(16);};
	game::self ().state (32.0f, G->ad_hknight_run5);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_hknight.qc:132
void ad_hknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run5);
	// void() ad_hknight_run5 =[ $run5,  ad_hknight_run6 ] {ad_ai_run(14);};
	game::self ().state (33.0f, G->ad_hknight_run6);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_hknight.qc:133
void ad_hknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run6);
	// void() ad_hknight_run6 =[ $run6,  ad_hknight_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (34.0f, G->ad_hknight_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_hknight.qc:134
void ad_hknight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run7);
	// void() ad_hknight_run7 =[ $run7,  ad_hknight_run8 ] {ad_ai_run(21);};
	game::self ().state (35.0f, G->ad_hknight_run8);
	qc::ad_ai_run (21.0f);
}

// ad/ad_mon_hknight.qc:135
void ad_hknight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run8);
	// void() ad_hknight_run8 =[ $run8,  ad_hknight_run1 ] {ad_ai_run(13);};
	game::self ().state (36.0f, G->ad_hknight_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hknight.qc:138
void ad_hknight_char_a1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a1);
	// void() ad_hknight_char_a1 =[ $char_a1, ad_hknight_char_a2 ] {ad_ai_charge(20);};
	self.state (63.0f, G->ad_hknight_char_a2);
	qc::ad_ai_charge (self, 20.0f);
}

// ad/ad_mon_hknight.qc:139
void ad_hknight_char_a2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a2);
	// void() ad_hknight_char_a2 =[ $char_a2, ad_hknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);};
	self.state (64.0f, G->ad_hknight_char_a3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 25.0f);
}

// ad/ad_mon_hknight.qc:140
void ad_hknight_char_a3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a3);
	// void() ad_hknight_char_a3 =[ $char_a3, ad_hknight_char_a4 ] {ad_ai_charge(18);};
	self.state (65.0f, G->ad_hknight_char_a4);
	qc::ad_ai_charge (self, 18.0f);
}

// ad/ad_mon_hknight.qc:141
void ad_hknight_char_a4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a4);
	// void() ad_hknight_char_a4 =[ $char_a4, ad_hknight_char_a5 ] {ad_ai_charge(16);ad_hknight_sword_sound();};
	self.state (66.0f, G->ad_hknight_char_a5);
	qc::ad_ai_charge (self, 16.0f);
	qc::ad_hknight_sword_sound (self);
}

// ad/ad_mon_hknight.qc:142
void ad_hknight_char_a5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a5);
	// void() ad_hknight_char_a5 =[ $char_a5, ad_hknight_char_a6 ] {ad_ai_charge(14);};
	self.state (67.0f, G->ad_hknight_char_a6);
	qc::ad_ai_charge (self, 14.0f);
}

// ad/ad_mon_hknight.qc:143
void ad_hknight_char_a6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a6);
	// void() ad_hknight_char_a6 =[ $char_a6, ad_hknight_char_a7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (68.0f, G->ad_hknight_char_a7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:144
void ad_hknight_char_a7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a7);
	// void() ad_hknight_char_a7 =[ $char_a7, ad_hknight_char_a8 ] {ad_ai_charge(21); ad_ai_melee();};
	game::self ().state (69.0f, G->ad_hknight_char_a8);
	qc::ad_ai_charge (game::self (), 21.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:145
void ad_hknight_char_a8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a8);
	// void() ad_hknight_char_a8 =[ $char_a8, ad_hknight_char_a9 ] {ad_ai_charge(13); ad_ai_melee();};
	game::self ().state (70.0f, G->ad_hknight_char_a9);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:146
void ad_hknight_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a9);
	// void() ad_hknight_char_a9 =[ $char_a9, ad_hknight_char_a10 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (71.0f, G->ad_hknight_char_a10);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:147
void ad_hknight_char_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a10);
	// void() ad_hknight_char_a10=[ $char_a10, ad_hknight_char_a11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (72.0f, G->ad_hknight_char_a11);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:148
void ad_hknight_char_a11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a11);
	// void() ad_hknight_char_a11=[ $char_a11, ad_hknight_char_a12 ] {ad_ai_charge(18); ad_ai_melee();};
	game::self ().state (73.0f, G->ad_hknight_char_a12);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:149
void ad_hknight_char_a12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a12);
	// void() ad_hknight_char_a12=[ $char_a12, ad_hknight_char_a13 ] {ad_ai_charge(16);};
	self.state (74.0f, G->ad_hknight_char_a13);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_hknight.qc:150
void ad_hknight_char_a13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a13);
	// void() ad_hknight_char_a13=[ $char_a13, ad_hknight_char_a14 ] {ad_ai_charge(14);};
	self.state (75.0f, G->ad_hknight_char_a14);
	qc::ad_ai_charge (self, 14.0f);
}

// ad/ad_mon_hknight.qc:151
void ad_hknight_char_a14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a14);
	// void() ad_hknight_char_a14=[ $char_a14, ad_hknight_char_a15 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(25);};
	self.state (76.0f, G->ad_hknight_char_a15);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 25.0f);
}

// ad/ad_mon_hknight.qc:152
void ad_hknight_char_a15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a15);
	// void() ad_hknight_char_a15=[ $char_a15, ad_hknight_char_a16 ] {ad_ai_charge(21);};
	self.state (77.0f, G->ad_hknight_char_a16);
	qc::ad_ai_charge (self, 21.0f);
}

// ad/ad_mon_hknight.qc:153
void ad_hknight_char_a16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a16);
	// void() ad_hknight_char_a16=[ $char_a16, ad_hknight_run1 ] {ad_ai_charge(13);};
	self.state (78.0f, G->ad_hknight_run1);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_hknight.qc:159
void ad_CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckContinueCharge);
	// if (time > self.ad_attack_finished) {
	if (G->time > E (G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished (3);
		qc::ad_SUB_AttackFinished (game::self (), 3.0f);
		// self.ad_th_run();
		QCALLD (E (G->self)->ad_th_run);
		// return;  // done charging
		return;
	}
	// };
}

// ad/ad_mon_hknight.qc:167
void ad_hknight_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b1);
	// void() ad_hknight_char_b1 =[ $char_b1, ad_hknight_char_b2 ]
	game::self ().state (106.0f, G->ad_hknight_char_b2);
	// {ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee();};
	qc::ad_CheckContinueCharge ();
	qc::ad_ai_charge (game::self (), 23.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:169
void ad_hknight_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b2);
	// void() ad_hknight_char_b2 =[ $char_b2, ad_hknight_char_b3 ] {ad_hknight_sword_sound(); ad_ai_charge(17); ad_ai_melee();};
	game::self ().state (107.0f, G->ad_hknight_char_b3);
	qc::ad_hknight_sword_sound (game::self ());
	qc::ad_ai_charge (game::self (), 17.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:170
void ad_hknight_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b3);
	// void() ad_hknight_char_b3 =[ $char_b3, ad_hknight_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	game::self ().state (108.0f, G->ad_hknight_char_b4);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:171
void ad_hknight_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b4);
	// void() ad_hknight_char_b4 =[ $char_b4, ad_hknight_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(22); ad_ai_melee();};
	game::self ().state (109.0f, G->ad_hknight_char_b5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:172
void ad_hknight_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b5);
	// void() ad_hknight_char_b5 =[ $char_b5, ad_hknight_char_b6 ] {ad_ai_charge(18); ad_ai_melee();};
	game::self ().state (110.0f, G->ad_hknight_char_b6);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:173
void ad_hknight_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b6);
	// void() ad_hknight_char_b6 =[ $char_b6, ad_hknight_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (111.0f, G->ad_hknight_char_b1);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:176
void ad_hknight_slice1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice1);
	// void() ad_hknight_slice1 =[ $slice1, ad_hknight_slice2 ] {ad_ai_charge(9);};
	self.state (112.0f, G->ad_hknight_slice2);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hknight.qc:177
void ad_hknight_slice2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice2);
	// void() ad_hknight_slice2 =[ $slice2, ad_hknight_slice3 ] {ad_ai_charge(6);};
	self.state (113.0f, G->ad_hknight_slice3);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hknight.qc:178
void ad_hknight_slice3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice3);
	// void() ad_hknight_slice3 =[ $slice3, ad_hknight_slice4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13);};
	self.state (114.0f, G->ad_hknight_slice4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_hknight.qc:179
void ad_hknight_slice4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice4);
	// void() ad_hknight_slice4 =[ $slice4, ad_hknight_slice5 ] {ad_hknight_sword_sound(); ad_ai_charge(4);};
	self.state (115.0f, G->ad_hknight_slice5);
	qc::ad_hknight_sword_sound (self);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_hknight.qc:180
void ad_hknight_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice5);
	// void() ad_hknight_slice5 =[ $slice5, ad_hknight_slice6 ] {ad_ai_charge(7); ad_ai_melee();};
	game::self ().state (116.0f, G->ad_hknight_slice6);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:181
void ad_hknight_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice6);
	// void() ad_hknight_slice6 =[ $slice6, ad_hknight_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	game::self ().state (117.0f, G->ad_hknight_slice7);
	qc::ad_ai_charge (game::self (), 15.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:182
void ad_hknight_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice7);
	// void() ad_hknight_slice7 =[ $slice7, ad_hknight_slice8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (118.0f, G->ad_hknight_slice8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:183
void ad_hknight_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice8);
	// void() ad_hknight_slice8 =[ $slice8, ad_hknight_slice9 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (119.0f, G->ad_hknight_slice9);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:184
void ad_hknight_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice9);
	// void() ad_hknight_slice9 =[ $slice9, ad_hknight_slice10 ] {ad_ai_melee();};
	game::self ().state (120.0f, G->ad_hknight_slice10);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:185
void ad_hknight_slice10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice10);
	// void() ad_hknight_slice10 =[ $slice10, ad_hknight_run1 ] {ad_ai_charge(3);};
	self.state (121.0f, G->ad_hknight_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_hknight.qc:188
void ad_hknight_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash1);
	// void() ad_hknight_smash1 =[ $smash1, ad_hknight_smash2 ] {ad_ai_charge(1);};
	self.state (122.0f, G->ad_hknight_smash2);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_hknight.qc:189
void ad_hknight_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash2);
	// void() ad_hknight_smash2 =[ $smash2, ad_hknight_smash3 ] {ad_ai_charge(13);};
	self.state (123.0f, G->ad_hknight_smash3);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_hknight.qc:190
void ad_hknight_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash3);
	// void() ad_hknight_smash3 =[ $smash3, ad_hknight_smash4 ] {ad_hknight_sword_sound(); ad_ai_charge(9);};
	self.state (124.0f, G->ad_hknight_smash4);
	qc::ad_hknight_sword_sound (self);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hknight.qc:191
void ad_hknight_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash4);
	// void() ad_hknight_smash4 =[ $smash4, ad_hknight_smash5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(11);};
	self.state (125.0f, G->ad_hknight_smash5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 11.0f);
}

// ad/ad_mon_hknight.qc:192
void ad_hknight_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash5);
	// void() ad_hknight_smash5 =[ $smash5, ad_hknight_smash6 ] {ad_ai_charge(10); ad_ai_melee();};
	game::self ().state (126.0f, G->ad_hknight_smash6);
	qc::ad_ai_charge (game::self (), 10.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:193
void ad_hknight_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash6);
	// void() ad_hknight_smash6 =[ $smash6, ad_hknight_smash7 ] {ad_ai_charge(7); ad_ai_melee();};
	game::self ().state (127.0f, G->ad_hknight_smash7);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:194
void ad_hknight_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash7);
	// void() ad_hknight_smash7 =[ $smash7, ad_hknight_smash8 ] {ad_ai_charge(12); ad_ai_melee();};
	game::self ().state (128.0f, G->ad_hknight_smash8);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:195
void ad_hknight_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash8);
	// void() ad_hknight_smash8 =[ $smash8, ad_hknight_smash9 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (129.0f, G->ad_hknight_smash9);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:196
void ad_hknight_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash9);
	// void() ad_hknight_smash9 =[ $smash9, ad_hknight_smash10 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (130.0f, G->ad_hknight_smash10);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:197
void ad_hknight_smash10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash10);
	// void() ad_hknight_smash10 =[ $smash10, ad_hknight_smash11 ] {ad_ai_charge(0);};
	self.state (131.0f, G->ad_hknight_smash11);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:198
void ad_hknight_smash11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash11);
	// void() ad_hknight_smash11 =[ $smash11, ad_hknight_run1 ] {ad_ai_charge(0);};
	self.state (132.0f, G->ad_hknight_run1);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:201
void ad_hknight_watk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk1);
	// void() ad_hknight_watk1 =[ $w_attack1, ad_hknight_watk2 ] {ad_ai_charge(2);};
	self.state (133.0f, G->ad_hknight_watk2);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_hknight.qc:202
void ad_hknight_watk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk2);
	// void() ad_hknight_watk2 =[ $w_attack2, ad_hknight_watk3 ] {ad_ai_charge(0);};
	self.state (134.0f, G->ad_hknight_watk3);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:203
void ad_hknight_watk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk3);
	// void() ad_hknight_watk3 =[ $w_attack3, ad_hknight_watk4 ] {ad_ai_charge(0);};
	self.state (135.0f, G->ad_hknight_watk4);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:204
void ad_hknight_watk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk4);
	// void() ad_hknight_watk4 =[ $w_attack4, ad_hknight_watk5 ] {ad_hknight_sword_sound(); ad_ai_melee();};
	game::self ().state (136.0f, G->ad_hknight_watk5);
	qc::ad_hknight_sword_sound (game::self ());
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:205
void ad_hknight_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk5);
	// void() ad_hknight_watk5 =[ $w_attack5, ad_hknight_watk6 ] {ad_ai_melee();};
	game::self ().state (137.0f, G->ad_hknight_watk6);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:206
void ad_hknight_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk6);
	// void() ad_hknight_watk6 =[ $w_attack6, ad_hknight_watk7 ] {ad_ai_melee();};
	game::self ().state (138.0f, G->ad_hknight_watk7);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:207
void ad_hknight_watk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk7);
	// void() ad_hknight_watk7 =[ $w_attack7, ad_hknight_watk8 ] {ad_ai_charge(1);};
	self.state (139.0f, G->ad_hknight_watk8);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_hknight.qc:208
void ad_hknight_watk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk8);
	// void() ad_hknight_watk8 =[ $w_attack8, ad_hknight_watk9 ] {ad_ai_charge(4);};
	self.state (140.0f, G->ad_hknight_watk9);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_hknight.qc:209
void ad_hknight_watk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk9);
	// void() ad_hknight_watk9 =[ $w_attack9, ad_hknight_watk10 ] {ad_ai_charge(5);};
	self.state (141.0f, G->ad_hknight_watk10);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_hknight.qc:210
void ad_hknight_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk10);
	// void() ad_hknight_watk10 =[ $w_attack10, ad_hknight_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (142.0f, G->ad_hknight_watk11);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:211
void ad_hknight_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk11);
	// void() ad_hknight_watk11 =[ $w_attack11, ad_hknight_watk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (143.0f, G->ad_hknight_watk12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:212
void ad_hknight_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk12);
	// void() ad_hknight_watk12 =[ $w_attack12, ad_hknight_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (144.0f, G->ad_hknight_watk13);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:213
void ad_hknight_watk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk13);
	// void() ad_hknight_watk13 =[ $w_attack13, ad_hknight_watk14 ] {ad_ai_charge(0);};
	self.state (145.0f, G->ad_hknight_watk14);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:214
void ad_hknight_watk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk14);
	// void() ad_hknight_watk14 =[ $w_attack14, ad_hknight_watk15 ] {ad_hknight_sword_sound(); ad_ai_charge(0);};
	self.state (146.0f, G->ad_hknight_watk15);
	qc::ad_hknight_sword_sound (self);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:215
void ad_hknight_watk15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk15);
	// void() ad_hknight_watk15 =[ $w_attack15, ad_hknight_watk16 ] {ad_ai_charge(0);};
	self.state (147.0f, G->ad_hknight_watk16);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_hknight.qc:216
void ad_hknight_watk16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk16);
	// void() ad_hknight_watk16 =[ $w_attack16, ad_hknight_watk17 ] {ad_ai_charge(1);};
	self.state (148.0f, G->ad_hknight_watk17);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_hknight.qc:217
void ad_hknight_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk17);
	// void() ad_hknight_watk17 =[ $w_attack17, ad_hknight_watk18 ] {ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (149.0f, G->ad_hknight_watk18);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:218
void ad_hknight_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk18);
	// void() ad_hknight_watk18 =[ $w_attack18, ad_hknight_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (150.0f, G->ad_hknight_watk19);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:219
void ad_hknight_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk19);
	// void() ad_hknight_watk19 =[ $w_attack19, ad_hknight_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (151.0f, G->ad_hknight_watk20);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:220
void ad_hknight_watk20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk20);
	// void() ad_hknight_watk20 =[ $w_attack20, ad_hknight_watk21 ] {ad_ai_charge(6);};
	self.state (152.0f, G->ad_hknight_watk21);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hknight.qc:221
void ad_hknight_watk21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk21);
	// void() ad_hknight_watk21 =[ $w_attack21, ad_hknight_watk22 ] {ad_ai_charge(7);};
	self.state (153.0f, G->ad_hknight_watk22);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_hknight.qc:222
void ad_hknight_watk22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk22);
	// void() ad_hknight_watk22 =[ $w_attack22, ad_hknight_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	self.state (154.0f, G->ad_hknight_run1);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_hknight.qc:232
void ad_hknight_melee (Ent self)
{
	const FnFrame frame (fnum::ad_hknight_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_hknight_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_hknight_slice1 (self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_hknight_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		qc::ad_hknight_smash1 (self);
		// };
		return;
	}
	// ad_hknight_watk1 ();
	qc::ad_hknight_watk1 (self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_hknight.qc:245
void ad_hknight_shot (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_shot);
	int t2, t3;
	glm::vec3 ad_offang, ad_org, ad_dir, v0;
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
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_HKSPIKE + ( ad_skill * ad_SPEED_HKSKILL);
	self.set (&qfields::ad_attack_speed, G->MAX_CHARMER_DISTANCE_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + self.mins + self.size*0.5 + v_forward * 20;
	v0 = self->origin + self->mins;
	v0 = v0 + (self->size * 0.5f);
	ad_org = v0 + (G->v_forward * 20.0f);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize (G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1;
	t2 = QI (0.0f - ad_dir.z);
	t3 = QI (qbi::random () - 0.5f);
	ad_dir.z = QF (t2) + (QF (t3) * 0.100000001f);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_HKN, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_HKN, self->ad_attack_speed);
	// };
}

// ad/ad_mon_hknight.qc:267
void ad_hknight_magica1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica1);
	// void() ad_hknight_magica1 =[ $magica1, ad_hknight_magica2 ] {ad_ai_face();};
	self.state (79.0f, G->ad_hknight_magica2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:268
void ad_hknight_magica2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica2);
	// void() ad_hknight_magica2 =[ $magica2, ad_hknight_magica3 ] {ad_ai_face();};
	self.state (80.0f, G->ad_hknight_magica3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:269
void ad_hknight_magica3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica3);
	// void() ad_hknight_magica3 =[ $magica3, ad_hknight_magica4 ] {ad_ai_face();};
	self.state (81.0f, G->ad_hknight_magica4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:270
void ad_hknight_magica4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica4);
	// void() ad_hknight_magica4 =[ $magica4, ad_hknight_magica5 ] {ad_ai_face();};
	self.state (82.0f, G->ad_hknight_magica5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:271
void ad_hknight_magica5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica5);
	// void() ad_hknight_magica5 =[ $magica5, ad_hknight_magica6 ] {ad_ai_face();};
	self.state (83.0f, G->ad_hknight_magica6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:272
void ad_hknight_magica6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica6);
	// void() ad_hknight_magica6 =[ $magica6, ad_hknight_magica7 ] {ad_ai_face();};
	self.state (84.0f, G->ad_hknight_magica7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:273
void ad_hknight_magica7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica7);
	bool t0;
	// void() ad_hknight_magica7 =[ $magica7, ad_hknight_magica8 ] {
	self.state (85.0f, G->ad_hknight_magica8);
	// if (VR_AimCone_Wait(ad_hknight_magica7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magica7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:276
void ad_hknight_magica8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica8);
	// void() ad_hknight_magica8 =[ $magica8, ad_hknight_magica9 ] {ad_hknight_shot(-1);};
	self.state (86.0f, G->ad_hknight_magica9);
	qc::ad_hknight_shot (self, -1.0f);
}

// ad/ad_mon_hknight.qc:277
void ad_hknight_magica9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica9);
	// void() ad_hknight_magica9 =[ $magica9, ad_hknight_magica10] {ad_hknight_shot(0);};
	self.state (87.0f, G->ad_hknight_magica10);
	qc::ad_hknight_shot (self, 0.0f);
}

// ad/ad_mon_hknight.qc:278
void ad_hknight_magica10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica10);
	// void() ad_hknight_magica10 =[ $magica10, ad_hknight_magica11] {ad_hknight_shot(1);};
	self.state (88.0f, G->ad_hknight_magica11);
	qc::ad_hknight_shot (self, 1.0f);
}

// ad/ad_mon_hknight.qc:279
void ad_hknight_magica11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica11);
	// void() ad_hknight_magica11 =[ $magica11, ad_hknight_magica12] {ad_hknight_shot(2);};
	self.state (89.0f, G->ad_hknight_magica12);
	qc::ad_hknight_shot (self, 2.0f);
}

// ad/ad_mon_hknight.qc:280
void ad_hknight_magica12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica12);
	// void() ad_hknight_magica12 =[ $magica12, ad_hknight_magica13] {ad_hknight_shot(3);};
	self.state (90.0f, G->ad_hknight_magica13);
	qc::ad_hknight_shot (self, 3.0f);
}

// ad/ad_mon_hknight.qc:281
void ad_hknight_magica13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica13);
	// void() ad_hknight_magica13 =[ $magica13, ad_hknight_magica14] {ad_ai_face();};
	self.state (91.0f, G->ad_hknight_magica14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:282
void ad_hknight_magica14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica14);
	// void() ad_hknight_magica14 =[ $magica14, ad_hknight_run1 ] {ad_ai_face();};
	self.state (92.0f, G->ad_hknight_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:286
void ad_hknight_magicb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb1);
	// void() ad_hknight_magicb1 =[ $magicb1, ad_hknight_magicb2 ] {ad_ai_face();};
	self.state (93.0f, G->ad_hknight_magicb2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:287
void ad_hknight_magicb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb2);
	// void() ad_hknight_magicb2 =[ $magicb2, ad_hknight_magicb3 ] {ad_ai_face();};
	self.state (94.0f, G->ad_hknight_magicb3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:288
void ad_hknight_magicb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb3);
	// void() ad_hknight_magicb3 =[ $magicb3, ad_hknight_magicb4 ] {ad_ai_face();};
	self.state (95.0f, G->ad_hknight_magicb4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:289
void ad_hknight_magicb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb4);
	// void() ad_hknight_magicb4 =[ $magicb4, ad_hknight_magicb5 ] {ad_ai_face();};
	self.state (96.0f, G->ad_hknight_magicb5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:290
void ad_hknight_magicb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb5);
	// void() ad_hknight_magicb5 =[ $magicb5, ad_hknight_magicb6 ] {ad_ai_face();};
	self.state (97.0f, G->ad_hknight_magicb6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:291
void ad_hknight_magicb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb6);
	// void() ad_hknight_magicb6 =[ $magicb6, ad_hknight_magicb7 ] {ad_ai_face();};
	self.state (98.0f, G->ad_hknight_magicb7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:292
void ad_hknight_magicb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb7);
	bool t0;
	// void() ad_hknight_magicb7 =[ $magicb7, ad_hknight_magicb8 ] {
	self.state (99.0f, G->ad_hknight_magicb8);
	// if (VR_AimCone_Wait(ad_hknight_magicb7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magicb7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:295
void ad_hknight_magicb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb8);
	// void() ad_hknight_magicb8 =[ $magicb8, ad_hknight_magicb9 ] {ad_hknight_shot(-1);};
	self.state (100.0f, G->ad_hknight_magicb9);
	qc::ad_hknight_shot (self, -1.0f);
}

// ad/ad_mon_hknight.qc:296
void ad_hknight_magicb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb9);
	// void() ad_hknight_magicb9 =[ $magicb9, ad_hknight_magicb10] {ad_hknight_shot(0);};
	self.state (101.0f, G->ad_hknight_magicb10);
	qc::ad_hknight_shot (self, 0.0f);
}

// ad/ad_mon_hknight.qc:297
void ad_hknight_magicb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb10);
	// void() ad_hknight_magicb10 =[ $magicb10, ad_hknight_magicb11] {ad_hknight_shot(1);};
	self.state (102.0f, G->ad_hknight_magicb11);
	qc::ad_hknight_shot (self, 1.0f);
}

// ad/ad_mon_hknight.qc:298
void ad_hknight_magicb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb11);
	// void() ad_hknight_magicb11 =[ $magicb11, ad_hknight_magicb12] {ad_hknight_shot(2);};
	self.state (103.0f, G->ad_hknight_magicb12);
	qc::ad_hknight_shot (self, 2.0f);
}

// ad/ad_mon_hknight.qc:299
void ad_hknight_magicb12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb12);
	// void() ad_hknight_magicb12 =[ $magicb12, ad_hknight_magicb13] {ad_hknight_shot(3);};
	self.state (104.0f, G->ad_hknight_magicb13);
	qc::ad_hknight_shot (self, 3.0f);
}

// ad/ad_mon_hknight.qc:300
void ad_hknight_magicb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb13);
	// void() ad_hknight_magicb13 =[ $magicb13, ad_hknight_run1] {ad_ai_face();};
	self.state (105.0f, G->ad_hknight_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:304
void ad_hknight_magicc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc1);
	// void() ad_hknight_magicc1 =[ $magicc1, ad_hknight_magicc2 ] {ad_ai_face();};
	self.state (155.0f, G->ad_hknight_magicc2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:305
void ad_hknight_magicc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc2);
	// void() ad_hknight_magicc2 =[ $magicc2, ad_hknight_magicc3 ] {ad_ai_face();};
	self.state (156.0f, G->ad_hknight_magicc3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:306
void ad_hknight_magicc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc3);
	// void() ad_hknight_magicc3 =[ $magicc3, ad_hknight_magicc4 ] {ad_ai_face();};
	self.state (157.0f, G->ad_hknight_magicc4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:307
void ad_hknight_magicc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc4);
	// void() ad_hknight_magicc4 =[ $magicc4, ad_hknight_magicc5 ] {ad_ai_face();};
	self.state (158.0f, G->ad_hknight_magicc5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:308
void ad_hknight_magicc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc5);
	// void() ad_hknight_magicc5 =[ $magicc5, ad_hknight_magicc6 ] {ad_ai_face();};
	self.state (159.0f, G->ad_hknight_magicc6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hknight.qc:309
void ad_hknight_magicc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc6);
	bool t0;
	// void() ad_hknight_magicc6 =[ $magicc6, ad_hknight_magicc7 ] {
	self.state (160.0f, G->ad_hknight_magicc7);
	// if (VR_AimCone_Wait(ad_hknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:312
void ad_hknight_magicc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc7);
	// void() ad_hknight_magicc7 =[ $magicc7, ad_hknight_magicc8 ] {ad_hknight_shot(-1);};
	self.state (161.0f, G->ad_hknight_magicc8);
	qc::ad_hknight_shot (self, -1.0f);
}

// ad/ad_mon_hknight.qc:313
void ad_hknight_magicc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc8);
	// void() ad_hknight_magicc8 =[ $magicc8, ad_hknight_magicc9 ] {ad_hknight_shot(0);};
	self.state (162.0f, G->ad_hknight_magicc9);
	qc::ad_hknight_shot (self, 0.0f);
}

// ad/ad_mon_hknight.qc:314
void ad_hknight_magicc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc9);
	// void() ad_hknight_magicc9 =[ $magicc9, ad_hknight_magicc10] {ad_hknight_shot(1);};
	self.state (163.0f, G->ad_hknight_magicc10);
	qc::ad_hknight_shot (self, 1.0f);
}

// ad/ad_mon_hknight.qc:315
void ad_hknight_magicc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc10);
	// void() ad_hknight_magicc10 =[ $magicc10, ad_hknight_magicc11] {ad_hknight_shot(2);};
	self.state (164.0f, G->ad_hknight_magicc11);
	qc::ad_hknight_shot (self, 2.0f);
}

// ad/ad_mon_hknight.qc:316
void ad_hknight_magicc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc11);
	// void() ad_hknight_magicc11 =[ $magicc11, ad_hknight_run1] {ad_hknight_shot(3);};
	self.state (165.0f, G->ad_hknight_run1);
	qc::ad_hknight_shot (self, 3.0f);
}

// ad/ad_mon_hknight.qc:322
void ad_hknight_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = self.ad_weaponglow;
		self->ad_attachment.set (&qfields::mdl, self->ad_weaponglow);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
	}
	// };
}

// ad/ad_mon_hknight.qc:338
void ad_hknight_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_hknight.qc:347
void ad_hknight_pointfire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointfire);
	float t6;
	int t7;
	glm::vec3 ad_hkp_start, ad_hkp_rand, ad_hkp_end, v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.t_width < time) {
	if (E (G->self)->t_width < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 0.75, ad_ATTN_IDLE);
		qc::sound (G->self, G->TRUE_, qstr::weapons_lhit_wav, 0.75f, G->VR_ATT_DAGGER_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.frame = self.frame + self.ad_pos3_z;
	t6 = E (G->self)->frame + E (G->self)->ad_pos3.z;
	game::self ().set (&qfields::frame, t6);
	// if (self.frame < self.ad_pos3_x) self.frame = self.ad_pos3_y;
	if (E (G->self)->frame < E (G->self)->ad_pos3.x)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.y);
	}
	// if (self.frame > self.ad_pos3_y) self.frame = self.ad_pos3_x;
	if (E (G->self)->frame > E (G->self)->ad_pos3.y)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.x);
	}
	// self.ideal_yaw = vectoyaw(self.ad_movetarget.origin - self.origin);
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->ad_movetarget)->origin - E (G->self)->origin));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_hkp_start = v_forward*self.pos1_x + v_right*self.pos1_y + v_up*self.pos1_z;
	v0 = G->v_forward * E (G->self)->pos1.x;
	v0 = v0 + (G->v_right * E (G->self)->pos1.y);
	ad_hkp_start = v0 + (G->v_up * E (G->self)->pos1.z);
	// ad_hkp_rand = v_forward * (self.pos2_x * random());
	t6 = E (G->self)->pos2.x;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = G->v_forward * t6;
	// ad_hkp_rand = ad_hkp_rand + v_right * (self.pos2_y * random());
	t6 = E (G->self)->pos2.y;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = ad_hkp_rand + (G->v_right * t6);
	// ad_hkp_rand = ad_hkp_rand + v_up * (self.pos2_z * random());
	t6 = E (G->self)->pos2.z;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = ad_hkp_rand + (G->v_up * t6);
	// ad_hkp_start = ad_hkp_start + self.origin + ad_hkp_rand;
	ad_hkp_start = (ad_hkp_start + E (G->self)->origin) + ad_hkp_rand;
	// if (self.t_length > 0) {
	if (E (G->self)->t_length > 0.0f)
	{
		// ad_hkp_end = ad_vecrand(0,self.t_length,1);
		ad_hkp_end = qc::ad_vecrand (0.0f, E (G->self)->t_length, 1.0f);
		// ad_hkp_end = ad_hkp_end + self.ad_movetarget.origin;
		ad_hkp_end = ad_hkp_end + E (E (G->self)->ad_movetarget)->origin;
		// else ad_hkp_end = self.ad_movetarget.origin;
	}
	else
	{
		ad_hkp_end = E (E (G->self)->ad_movetarget)->origin;
		// if (self.ad_attachment) {
	}
	if (E (G->self)->ad_attachment)
	{
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin);
		// self.ad_attachment.frame = self.frame;
		Ent (E (G->self)->ad_attachment).set (&qfields::frame, E (G->self)->frame);
		// self.ad_attachment.angles = self.angles;
		Ent (E (G->self)->ad_attachment).set (&qfields::angles, E (G->self)->angles);
		// self.ad_attachment.alpha = self.ad_attachment.alpha + random();
		t6 = E (G->self)->ad_attachment.bits ();
		t7 = QI (E (E (G->self)->ad_attachment)->alpha);
		t7 = QI (QF (t7) + qbi::random ());
		Ent (QI (t6)).set (&qfields::alpha, QF (t7));
		// if (self.ad_attachment.alpha > 1) self.ad_attachment.alpha = 0.01;
		if (E (E (G->self)->ad_attachment)->alpha > 1.0f)
		{
			Ent (E (G->self)->ad_attachment).set (&qfields::alpha, 0.00999999978f);
		}
		// self.lip = self.ad_attachment.skin + 1;
		game::self ().set (&qfields::lip, E (E (G->self)->ad_attachment)->skin + 1.0f);
		// if (self.lip > 3) self.lip = 0;
		if (E (G->self)->lip > 3.0f)
		{
			game::self ().set (&qfields::lip, 0.0f);
		}
		// self.ad_attachment.skin = self.lip;
		Ent (E (G->self)->ad_attachment).set (&qfields::skin, E (G->self)->lip);
		// ad_particle_explode(ad_hkp_start, 2, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode (game::self (), ad_hkp_start, 2.0f, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_z);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_z);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.z);
	// if (self.dmg > 0)
	if (E (G->self)->dmg > 0.0f)
	{
		// ad_LightningDamage (ad_hkp_start, ad_hkp_end, self, self.dmg);
		qc::ad_LightningDamage (ad_hkp_start, ad_hkp_end, G->self, E (G->self)->dmg);
	}
	// self.think = self.ad_th_run;
	game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:425
void ad_hknight_pointsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointsetup);
	int t0;
	// self.ad_movetarget = find(world, targetname, self.target);
	game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
	// if (!self.ad_movetarget) {
	if (!E (G->self)->ad_movetarget)
	{
		// dprint("\b[HKNIGHT]\b Pointing knight invalid target!\n");
		bi::dprint (qstr::pointing_knight_invalid_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.ad_finaldest_x = self.ad_pain_flinch;
	QSETF (G->self, fld::ad_finaldest_x, 540413, E (G->self)->ad_pain_flinch);
	// self.ad_finaldest_y = self.ad_pain_timeout;
	QSETF (G->self, fld::ad_finaldest_y, 540416, E (G->self)->ad_pain_timeout);
	// self.ad_pain_flinch = self.ad_pain_timeout = 0;
	game::self ().set (&qfields::ad_pain_timeout, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 0.0f);
	// self.ad_pain_finished = self.ad_pain_ignore = 0;
	game::self ().set (&qfields::ad_pain_ignore, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	// self.ad_infightextra = self.ad_noinfighting = 0;
	game::self ().set (&qfields::ad_noinfighting, 0.0f);
	game::self ().set (&qfields::ad_infightextra, 0.0f);
	// self.flags = self.flags - (self.flags & ad_FL_MONSTER);
	t0 = QI (E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->FL_MONSTER_));
	game::self ().set (&qfields::flags, QF (t0));
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// ad_hknight_create_attachment();
	qc::ad_hknight_create_attachment (game::self ());
	// self.ad_th_run();
	QCALLD (E (G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:453
void ad_hknight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain1);
	// void() ad_hknight_pain1 =[ $pain1,  ad_hknight_pain2 ] {};
	game::self ().state (37.0f, G->ad_hknight_pain2);
}

// ad/ad_mon_hknight.qc:454
void ad_hknight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain2);
	// void() ad_hknight_pain2 =[ $pain2,  ad_hknight_pain3 ] {};
	game::self ().state (38.0f, G->ad_hknight_pain3);
}

// ad/ad_mon_hknight.qc:455
void ad_hknight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain3);
	// void() ad_hknight_pain3 =[ $pain3,  ad_hknight_pain4 ] {};
	game::self ().state (39.0f, G->ad_hknight_pain4);
}

// ad/ad_mon_hknight.qc:456
void ad_hknight_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain4);
	// void() ad_hknight_pain4 =[ $pain4,  ad_hknight_pain5 ] {};
	game::self ().state (40.0f, G->ad_hknight_pain5);
}

// ad/ad_mon_hknight.qc:457
void ad_hknight_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain5);
	// void() ad_hknight_pain5 =[ $pain5,  ad_hknight_run1 ] {};
	game::self ().state (41.0f, G->ad_hknight_run1);
}

// ad/ad_mon_hknight.qc:461
void ad_hknight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_hknight_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_hknight_pain1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_hknight_pain1 ();
			qc::ad_hknight_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_hknight.qc:479
void ad_hknight_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die1);
	// void() ad_hknight_die1 =[ $death1, ad_hknight_die2 ] {ad_ai_forward(10);};
	self.state (42.0f, G->ad_hknight_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_hknight.qc:480
void ad_hknight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die2);
	// void() ad_hknight_die2 =[ $death2, ad_hknight_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (43.0f, G->ad_hknight_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_hknight.qc:481
void ad_hknight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die3);
	// void() ad_hknight_die3 =[ $death3, ad_hknight_die4 ] {ad_monster_check_gib();
	game::self ().state (44.0f, G->ad_hknight_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_hknight.qc:483
void ad_hknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die4);
	// void() ad_hknight_die4 =[ $death4, ad_hknight_die5 ] {};
	game::self ().state (45.0f, G->ad_hknight_die5);
}

// ad/ad_mon_hknight.qc:484
void ad_hknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die5);
	// void() ad_hknight_die5 =[ $death5, ad_hknight_die6 ] {};
	game::self ().state (46.0f, G->ad_hknight_die6);
}

// ad/ad_mon_hknight.qc:485
void ad_hknight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die6);
	// void() ad_hknight_die6 =[ $death6, ad_hknight_die7 ] {};
	game::self ().state (47.0f, G->ad_hknight_die7);
}

// ad/ad_mon_hknight.qc:486
void ad_hknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die7);
	// void() ad_hknight_die7 =[ $death7, ad_hknight_die8 ] {};
	game::self ().state (48.0f, G->ad_hknight_die8);
}

// ad/ad_mon_hknight.qc:487
void ad_hknight_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die8);
	// void() ad_hknight_die8 =[ $death8, ad_hknight_die9 ] {ad_ai_forward(10);};
	self.state (49.0f, G->ad_hknight_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_hknight.qc:488
void ad_hknight_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die9);
	// void() ad_hknight_die9 =[ $death9, ad_hknight_die10 ] {ad_ai_forward(11);};
	self.state (50.0f, G->ad_hknight_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_hknight.qc:489
void ad_hknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die10);
	// void() ad_hknight_die10 =[ $death10, ad_hknight_die11 ] {};
	game::self ().state (51.0f, G->ad_hknight_die11);
}

// ad/ad_mon_hknight.qc:490
void ad_hknight_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die11);
	// void() ad_hknight_die11 =[ $death11, ad_hknight_die12 ] {ad_monster_death_postcheck();};
	self.state (52.0f, G->ad_hknight_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hknight.qc:491
void ad_hknight_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die12);
	// void() ad_hknight_die12 =[ $death12, ad_hknight_die12 ] {ad_monster_deadbody_check();};
	self.state (53.0f, G->ad_hknight_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hknight.qc:494
void ad_hknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb1);
	// void() ad_hknight_dieb1 =[ $deathb1, ad_hknight_dieb2 ] {};
	game::self ().state (54.0f, G->ad_hknight_dieb2);
}

// ad/ad_mon_hknight.qc:495
void ad_hknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb2);
	// void() ad_hknight_dieb2 =[ $deathb2, ad_hknight_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (55.0f, G->ad_hknight_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_hknight.qc:496
void ad_hknight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb3);
	// void() ad_hknight_dieb3 =[ $deathb3, ad_hknight_dieb4 ] {ad_monster_check_gib();
	game::self ().state (56.0f, G->ad_hknight_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_hknight.qc:498
void ad_hknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb4);
	// void() ad_hknight_dieb4 =[ $deathb4, ad_hknight_dieb5 ] {};
	game::self ().state (57.0f, G->ad_hknight_dieb5);
}

// ad/ad_mon_hknight.qc:499
void ad_hknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb5);
	// void() ad_hknight_dieb5 =[ $deathb5, ad_hknight_dieb6 ] {};
	game::self ().state (58.0f, G->ad_hknight_dieb6);
}

// ad/ad_mon_hknight.qc:500
void ad_hknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb6);
	// void() ad_hknight_dieb6 =[ $deathb6, ad_hknight_dieb7 ] {};
	game::self ().state (59.0f, G->ad_hknight_dieb7);
}

// ad/ad_mon_hknight.qc:501
void ad_hknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb7);
	// void() ad_hknight_dieb7 =[ $deathb7, ad_hknight_dieb8 ] {};
	game::self ().state (60.0f, G->ad_hknight_dieb8);
}

// ad/ad_mon_hknight.qc:502
void ad_hknight_dieb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb8);
	// void() ad_hknight_dieb8 =[ $deathb8, ad_hknight_dieb9 ] {ad_monster_death_postcheck();};
	self.state (61.0f, G->ad_hknight_dieb9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hknight.qc:503
void ad_hknight_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb9);
	// void() ad_hknight_dieb9 =[ $deathb9, ad_hknight_dieb9 ] {ad_monster_deadbody_check();};
	self.state (62.0f, G->ad_hknight_dieb9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hknight.qc:507
void ad_hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_hknight_remove_attachment();
	qc::ad_hknight_remove_attachment (game::self ());
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_hknight_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_hknight_die1 (game::self ());
			// };
			return;
		}
		// else ad_hknight_dieb1 ();     // Backward - standard
		qc::ad_hknight_dieb1 ();
	}
	// };
}

// ad/ad_mon_hknight.qc:523
void ad_hknight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_sword_sound);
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

// ad/ad_mon_hknight.qc:535
void ad_hknight_aistates (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_aistates);
	// self.ad_th_stand = ad_hknight_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_hknight_stand1);
	// self.ad_th_walk = ad_hknight_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_hknight_walk1);
	// self.ad_th_run = ad_hknight_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_hknight_run1);
	// self.ad_th_melee = ad_hknight_melee;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_hknight_melee);
	// self.ad_th_missile = ad_hknight_magicc1; // Fire spikes
	self.set (&qfields::ad_th_missile, G->ad_hknight_magicc1);
	// self.ad_th_charge = ad_hknight_char_a1; // Run + melee
	self.set (&qfields::ad_th_charge, G->ad_hknight_char_a1);
	// self.ad_th_pain = ad_hknight_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_hknight_pain);
	// self.ad_th_die = ad_hknight_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_hknight_die);
	// };
}

// ad/ad_mon_hknight.qc:548
void ad_hknight_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_wakeup);
	// if (self.health < 0) return;  // Check for sudden death!
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_spawnstatue = ad_FALSE;   // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates (self);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_hknight.qc:563
void ad_hknight_pointwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointwakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.health = self.max_health = self.ad_reset_health;
	t0 = self->ad_reset_health;
	self.set (&qfields::max_health, t0);
	self.set (&qfields::health, t0);
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// ad_trigger_strs(self.ad_target2, self.enemy);
		qc::ad_trigger_strs (self->ad_target2, self->enemy);
		// self.ad_target2 = "";  // Trigger once
		self.set (&qfields::ad_target2, qstr::empty);
	}
	// self.ad_pain_flinch = self.ad_finaldest_x;
	self.set (&qfields::ad_pain_flinch, self->ad_finaldest.x);
	// self.ad_pain_timeout = self.ad_finaldest_y;
	self.set (&qfields::ad_pain_timeout, self->ad_finaldest.y);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.flags = self.flags | ad_FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// if (self.spawnflags & ad_MON_STATUE) self.ad_resist_nails = 0.2;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_resist_nails, 0.200000003f);
	}
	// ad_hknight_remove_attachment();  // Remove glowing sword
	qc::ad_hknight_remove_attachment (self);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates (self);
	// if (self.enemy) {
	if (self->enemy)
	{
		// ad_monster_sightsound();   // Sword sounds!
		qc::ad_monster_sightsound (self);
		// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and targets
		qc::ad_FoundHuntTarget (self, G->TRUE_);
		// self.think = self.ad_th_run;  // Move to running
		self.set (&qfields::think, self->ad_th_run);
		// else self.think = self.ad_th_stand; // Stand around
	}
	else
	{
		self.set (&qfields::think, self->ad_th_stand);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:599
void ad_hknight_pointpain (Ent, Ent ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointpain);
	const Ent self = game::self ();
	// self.ad_pain_finished = 0;
	self.set (&qfields::ad_pain_finished, 0.0f);
	// if (!(ad_attacker.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_attacker)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// self.enemy = ad_attacker;
	self.set (&qfields::enemy, ad_attacker);
	// ad_hknight_pointwakeup();
	qc::ad_hknight_pointwakeup ();
	// };
}

// ad/ad_mon_hknight.qc:610
void ad_hknight_pointuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointuse);
	const Ent self = game::self ();
	// if (self.enemy) return;
	if (self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_activator.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E (G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return;
	}
	// if (ad_activator.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
		// else self.enemy = world;
	}
	else
	{
		self.set (&qfields::enemy, G->world);
		// ad_hknight_pointwakeup();
	}
	qc::ad_hknight_pointwakeup ();
	// };
}

// ad/ad_mon_hknight.qc:629
void ad_monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_knight);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_hknight.mdl";   // Original ID Knight + extra skins
	game::self ().set (&qfields::mdl, qstr::progs_mon_hknight_mdl);
	// self.ad_headmdl = "progs/h_hellkn.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_hellkn_mdl);
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_HKN);
	bi::precache_model (Str (G->ad_MODEL_PROJ_HKN));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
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
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		game::self ().set (&qfields::ad_idle_sound, qstr::statue_idle1_wav);
		// self.ad_idle_sound2 = "statue/idle2.wav";
		game::self ().set (&qfields::ad_idle_sound2, qstr::statue_idle2_wav);
		// self.ad_idle_soundcom = "statue/comidle.wav";
		game::self ().set (&qfields::ad_idle_soundcom, qstr::statue_comidle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (E (G->self)->ad_idle_sound2);
		// precache_sound (self.ad_idle_soundcom);
		bi::precache_sound (E (G->self)->ad_idle_soundcom);
		// self.ad_sight_sound = "statue/sight.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::statue_sight_wav);
		// self.ad_pain_sound = "statue/hurt.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::statue_hurt_wav);
		// self.ad_death_sound = "statue/death.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::statue_death_wav);
		// self.ad_gib1skin = 1;     // Stoney sword
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
		// ad_precache_stonegibs();    // Cache gib models
		qc::ad_precache_stonegibs ();
		// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
		game::self ().set (&qfields::ad_gibtype, G->TRUE_);
		// self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
		// else {
		// self.ad_idle_sound = "hknight/idle.wav";
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// self.ad_sight_sound = "hknight/sight1.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::hknight_sight1_wav);
		// self.ad_pain_sound = "hknight/pain1.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
		// self.ad_death_sound = "hknight/death1.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::hknight_death1_wav);
		// if (self.ad_poisonous) {
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs ();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// precache_model (ad_MODEL_PROJ_HKNGRN);
			bi::precache_model (Str (G->ad_MODEL_PROJ_HKNGRN));
		}
		// precache_sound (self.ad_sight_sound);
	}
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONHELLK;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_timeout = 1.5;    // Higher than a knight
	game::self ().set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy player
	game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	F (OFS_RETURN) = qbi::rint (qbi::random () * 3.0f);
	game::self ().set (&qfields::ad_meleeattack, F (OFS_RETURN));
	// self.ad_th_die = ad_hknight_die;    // Face meets floor
	game::self ().set (&qfields::ad_th_die, G->ad_hknight_die);
	// self.ad_deathstring = " was slain by a Hell Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_slain_by_a_hell_knight);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_POINT_KNIGHT) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.ad_weaponglow = "progs/mon_hknight_glow.mdl";
		game::self ().set (&qfields::ad_weaponglow, qstr::progs_mon_hknight_glow_mdl);
		// precache_model (self.ad_weaponglow); // Glowing magical swords
		bi::precache_model (E (G->self)->ad_weaponglow);
		// if (self.spawnflags & ad_MON_STATUE) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
			game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
			// self.skin = self.ad_exactskin = 1; // Stone skin
			game::self ().set (&qfields::ad_exactskin, 1.0f);
			game::self ().set (&qfields::skin, 1.0f);
			// self.ad_pain_flinch = 60;   // Higher resistance
			game::self ().set (&qfields::ad_pain_flinch, 60.0f);
			// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
			game::self ().set (&qfields::ad_pain_longanim, 0.0f);
			// self.ad_pain_timeout = 2;   // high pain threshold
			game::self ().set (&qfields::ad_pain_timeout, 2.0f);
			// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
			game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		}
		// self.ad_th_stand = ad_hknight_pointsetup; // Find target before shoot
		game::self ().set (&qfields::ad_th_stand, G->ad_hknight_pointsetup);
		// self.ad_th_run = ad_hknight_pointfire; // Keep Looping
		game::self ().set (&qfields::ad_th_run, G->ad_hknight_pointfire);
		// self.ad_th_pain = ad_hknight_pointpain; // Release from pointing
		game::self ().set (&qfields::ad_th_pain, G->ad_hknight_pointpain);
		// self.ad_think1 = ad_hknight_pointuse;  // Special trigger event
		game::self ().set (&qfields::ad_think1, G->ad_hknight_pointuse);
		// self.ad_reset_health = self.health; // Save for later
		game::self ().set (&qfields::ad_reset_health, E (G->self)->health);
		// self.health = ad_MEGADEATH;   // Should be impossible to kill
		game::self ().set (&qfields::health, G->ad_MEGADEATH);
		// if (self.t_length < 0) self.t_length = 5; // Random target factor
		if (E (G->self)->t_length < 0.0f)
		{
			game::self ().set (&qfields::t_length, 5.0f);
		}
		// if (self.dmg < 0) self.dmg = 5;    // Contact damage
		if (E (G->self)->dmg < 0.0f)
		{
			game::self ().set (&qfields::dmg, 5.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '20 0 24';
		t0 = qc::ad_CheckZeroVector (E (G->self)->pos1) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::pos1, glm::vec3 (20.0f, 0.0f, 24.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '30 0 2';
		t0 = qc::ad_CheckZeroVector (E (G->self)->pos2) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::pos2, glm::vec3 (30.0f, 0.0f, 2.0f));
		}
		// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '98 103 1';
		t0 = qc::ad_CheckZeroVector (E (G->self)->ad_pos3) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::ad_pos3, glm::vec3 (98.0f, 103.0f, 1.0f));
		}
		// else if (self.spawnflags & ad_MON_STATUE) {
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, G->TRUE_);
		// self.skin = self.ad_exactskin = 1; // Stone skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
		// self.ad_pain_flinch = 60;   // Higher resistance
		game::self ().set (&qfields::ad_pain_flinch, 60.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// self.ad_pain_timeout = 2;   // high pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Hell Knight\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_stone_hell);
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_hknight_aistates();   // setup AI state functions
			qc::ad_hknight_aistates (game::self ());
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			game::self ().set (&qfields::ad_th_stand, G->ad_knight_statue);
			// self.ad_think1 = ad_hknight_wakeup; // Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, G->ad_hknight_wakeup);
			// if (!self.pos1_x) {
			if (!QI (E (G->self)->pos1.x))
			{
				// self.pos1_x = $w_attack1;  // Default pose (attacking)
				QSETF (G->self, fld::pos1, 540987, 133.0f);
				// self.pos1_y = $w_attack15;
				QSETF (G->self, fld::pos1_y, 540989, 147.0f);
			}
			// if (self.frame > 0) {
			if (E (G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E (G->self)->frame;
				QSETF (G->self, fld::pos1_y, 540995, t0);
				QSETF (G->self, fld::pos1, 540997, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F (OFS_RETURN) = qbi::fabs (E (G->self)->pos1.y - E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1_z, 541003, F (OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// else {
			// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		}
	}
	else
	{
		game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
		// self.ad_classgroup = ad_CG_DKNIGHT; // Classic tincan!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_DKNIGHT);
		// ad_hknight_aistates();    // setup AI state functions
		qc::ad_hknight_aistates (game::self ());
		// self.ad_classtype = ad_CT_MONHELLK;
	}
	game::self ().set (&qfields::ad_classtype, G->VR_ESHOVE_DECEL_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_hknight.qc:836
void ad_monster_hell_pointknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_pointknight);
	float t0;
	// self.spawnflags = self.spawnflags | ad_MON_POINT_KNIGHT;
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_NOTFROZEN);
	t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
	t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.ad_poisonous = ad_FALSE;   // Never poisonous
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// if (self.target == "") {
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		// dprint("\b[HKNIGHT]\b Pointing knight needs target!\n");
		bi::dprint (qstr::pointing_knight_needs_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// else ad_monster_hell_knight();
	qc::ad_monster_hell_knight ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hknight_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand1 ();
	QCPP_DONEG ();
}
void ad_hknight_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand2 ();
	QCPP_DONEG ();
}
void ad_hknight_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand3 ();
	QCPP_DONEG ();
}
void ad_hknight_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand4 ();
	QCPP_DONEG ();
}
void ad_hknight_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand5 ();
	QCPP_DONEG ();
}
void ad_hknight_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand6 ();
	QCPP_DONEG ();
}
void ad_hknight_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand7 ();
	QCPP_DONEG ();
}
void ad_hknight_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand8 ();
	QCPP_DONEG ();
}
void ad_hknight_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_stand9 ();
	QCPP_DONEG ();
}
void ad_hknight_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk1 ();
	QCPP_DONEG ();
}
void ad_hknight_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk2 ();
	QCPP_DONEG ();
}
void ad_hknight_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk3 ();
	QCPP_DONEG ();
}
void ad_hknight_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk4 ();
	QCPP_DONEG ();
}
void ad_hknight_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk5 ();
	QCPP_DONEG ();
}
void ad_hknight_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk6 ();
	QCPP_DONEG ();
}
void ad_hknight_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk7 ();
	QCPP_DONEG ();
}
void ad_hknight_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk8 ();
	QCPP_DONEG ();
}
void ad_hknight_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk9 ();
	QCPP_DONEG ();
}
void ad_hknight_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk10 ();
	QCPP_DONEG ();
}
void ad_hknight_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk11 ();
	QCPP_DONEG ();
}
void ad_hknight_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk12 ();
	QCPP_DONEG ();
}
void ad_hknight_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk13 ();
	QCPP_DONEG ();
}
void ad_hknight_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk14 ();
	QCPP_DONEG ();
}
void ad_hknight_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk15 ();
	QCPP_DONEG ();
}
void ad_hknight_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk16 ();
	QCPP_DONEG ();
}
void ad_hknight_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk17 ();
	QCPP_DONEG ();
}
void ad_hknight_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk18 ();
	QCPP_DONEG ();
}
void ad_hknight_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk19 ();
	QCPP_DONEG ();
}
void ad_hknight_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_walk20 ();
	QCPP_DONEG ();
}
void ad_CheckForCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckForCharge ();
	QCPP_DONEG ();
}
void ad_hknight_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run1 ();
	QCPP_DONEG ();
}
void ad_hknight_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run2 ();
	QCPP_DONEG ();
}
void ad_hknight_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run3 ();
	QCPP_DONEG ();
}
void ad_hknight_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run4 ();
	QCPP_DONEG ();
}
void ad_hknight_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run5 ();
	QCPP_DONEG ();
}
void ad_hknight_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run6 ();
	QCPP_DONEG ();
}
void ad_hknight_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run7 ();
	QCPP_DONEG ();
}
void ad_hknight_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_run8 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a5 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a6 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a7 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a8 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a9 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a10 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a11 ();
	QCPP_DONEG ();
}
void ad_hknight_char_a12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a12 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a13 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a14 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a15 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_char_a16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_a16 (game::self ());
	QCPP_DONEG ();
}
void ad_CheckContinueCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckContinueCharge ();
	QCPP_DONEG ();
}
void ad_hknight_char_b1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b1 ();
	QCPP_DONEG ();
}
void ad_hknight_char_b2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b2 ();
	QCPP_DONEG ();
}
void ad_hknight_char_b3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b3 ();
	QCPP_DONEG ();
}
void ad_hknight_char_b4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b4 ();
	QCPP_DONEG ();
}
void ad_hknight_char_b5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b5 ();
	QCPP_DONEG ();
}
void ad_hknight_char_b6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_char_b6 ();
	QCPP_DONEG ();
}
void ad_hknight_slice1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_slice2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_slice3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_slice4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_slice5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice5 ();
	QCPP_DONEG ();
}
void ad_hknight_slice6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice6 ();
	QCPP_DONEG ();
}
void ad_hknight_slice7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice7 ();
	QCPP_DONEG ();
}
void ad_hknight_slice8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice8 ();
	QCPP_DONEG ();
}
void ad_hknight_slice9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice9 ();
	QCPP_DONEG ();
}
void ad_hknight_slice10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_slice10 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash5 ();
	QCPP_DONEG ();
}
void ad_hknight_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash6 ();
	QCPP_DONEG ();
}
void ad_hknight_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash7 ();
	QCPP_DONEG ();
}
void ad_hknight_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash8 ();
	QCPP_DONEG ();
}
void ad_hknight_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash9 ();
	QCPP_DONEG ();
}
void ad_hknight_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash10 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_smash11 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk4 ();
	QCPP_DONEG ();
}
void ad_hknight_watk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk5 ();
	QCPP_DONEG ();
}
void ad_hknight_watk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk6 ();
	QCPP_DONEG ();
}
void ad_hknight_watk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk7 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk10 ();
	QCPP_DONEG ();
}
void ad_hknight_watk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk11 ();
	QCPP_DONEG ();
}
void ad_hknight_watk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk12 ();
	QCPP_DONEG ();
}
void ad_hknight_watk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk13 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk14 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk15 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk16 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk17 ();
	QCPP_DONEG ();
}
void ad_hknight_watk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk18 ();
	QCPP_DONEG ();
}
void ad_hknight_watk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk19 ();
	QCPP_DONEG ();
}
void ad_hknight_watk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk20 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk21 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_watk22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_watk22 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_shot (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hknight_magica1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica5 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica6 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica7 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica10 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica11 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica12 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica13 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magica14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magica14 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb5 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb6 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb7 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb10 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb11 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb12 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicb13 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc2 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc3 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc4 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc5 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc6 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc7 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc10 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_magicc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_magicc11 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_pointfire ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointfire ();
	QCPP_DONEG ();
}
void ad_hknight_pointsetup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointsetup ();
	QCPP_DONEG ();
}
void ad_hknight_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain1 ();
	QCPP_DONEG ();
}
void ad_hknight_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain2 ();
	QCPP_DONEG ();
}
void ad_hknight_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain3 ();
	QCPP_DONEG ();
}
void ad_hknight_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain4 ();
	QCPP_DONEG ();
}
void ad_hknight_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain5 ();
	QCPP_DONEG ();
}
void ad_hknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hknight_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die2 ();
	QCPP_DONEG ();
}
void ad_hknight_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die3 ();
	QCPP_DONEG ();
}
void ad_hknight_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die4 ();
	QCPP_DONEG ();
}
void ad_hknight_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die5 ();
	QCPP_DONEG ();
}
void ad_hknight_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die6 ();
	QCPP_DONEG ();
}
void ad_hknight_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die7 ();
	QCPP_DONEG ();
}
void ad_hknight_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die10 ();
	QCPP_DONEG ();
}
void ad_hknight_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb1 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb2 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb3 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb4 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb5 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb6 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb7 ();
	QCPP_DONEG ();
}
void ad_hknight_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb8 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die ();
	QCPP_DONEG ();
}
void ad_hknight_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_aistates ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_aistates (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_pointwakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointwakeup ();
	QCPP_DONEG ();
}
void ad_hknight_pointpain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointpain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hknight_pointuse ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointuse ();
	QCPP_DONEG ();
}
void ad_monster_hell_knight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hell_knight ();
	QCPP_DONEG ();
}
void ad_monster_hell_pointknight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hell_pointknight ();
	QCPP_DONEG ();
}
} // namespace qct
