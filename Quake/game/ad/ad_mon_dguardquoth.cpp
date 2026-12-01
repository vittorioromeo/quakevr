// ad_mon_dguardquoth.cpp -- the game code of QuakeC's ad/ad_mon_dguardquoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dguardquoth.h"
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
constexpr int ad_dguardq_stand1 = 14121;
constexpr int ad_dguardq_stand2 = 14122;
constexpr int ad_dguardq_stand3 = 14123;
constexpr int ad_dguardq_stand4 = 14124;
constexpr int ad_dguardq_stand5 = 14125;
constexpr int ad_dguardq_stand6 = 14126;
constexpr int ad_dguardq_stand7 = 14127;
constexpr int ad_dguardq_stand8 = 14128;
constexpr int ad_dguardq_stand9 = 14129;
constexpr int ad_dguardq_walk1 = 14130;
constexpr int ad_dguardq_walk2 = 14131;
constexpr int ad_dguardq_walk3 = 14132;
constexpr int ad_dguardq_walk4 = 14133;
constexpr int ad_dguardq_walk5 = 14134;
constexpr int ad_dguardq_walk6 = 14135;
constexpr int ad_dguardq_walk7 = 14136;
constexpr int ad_dguardq_walk8 = 14137;
constexpr int ad_dguardq_walk9 = 14138;
constexpr int ad_dguardq_walk10 = 14139;
constexpr int ad_dguardq_walk11 = 14140;
constexpr int ad_dguardq_walk12 = 14141;
constexpr int ad_dguardq_walk13 = 14142;
constexpr int ad_dguardq_walk14 = 14143;
constexpr int ad_dguardq_walk15 = 14144;
constexpr int ad_dguardq_walk16 = 14145;
constexpr int ad_dguardq_walk17 = 14146;
constexpr int ad_dguardq_walk18 = 14147;
constexpr int ad_dguardq_walk19 = 14148;
constexpr int ad_dguardq_walk20 = 14149;
constexpr int ad_dguardq_run1 = 14150;
constexpr int ad_dguardq_run2 = 14151;
constexpr int ad_dguardq_run3 = 14152;
constexpr int ad_dguardq_run4 = 14153;
constexpr int ad_dguardq_run5 = 14154;
constexpr int ad_dguardq_run6 = 14155;
constexpr int ad_dguardq_run7 = 14156;
constexpr int ad_dguardq_run8 = 14157;
constexpr int ad_dguardq_smashforward = 14158;
constexpr int ad_dguardq_meleesmash = 14159;
constexpr int ad_dguardq_smash1 = 14160;
constexpr int ad_dguardq_smash2 = 14161;
constexpr int ad_dguardq_smash3 = 14162;
constexpr int ad_dguardq_smash4 = 14163;
constexpr int ad_dguardq_smash5 = 14164;
constexpr int ad_dguardq_smash6 = 14165;
constexpr int ad_dguardq_smash7 = 14166;
constexpr int ad_dguardq_smash8 = 14167;
constexpr int ad_dguardq_smash9 = 14168;
constexpr int ad_dguardq_smash10 = 14169;
constexpr int ad_dguardq_smash11 = 14170;
constexpr int ad_dguardq_smash12 = 14171;
constexpr int ad_dguardq_smash13 = 14172;
constexpr int ad_dguardq_smash14 = 14173;
constexpr int ad_dguardq_char_b1 = 14174;
constexpr int ad_dguardq_char_b2 = 14175;
constexpr int ad_dguardq_char_b3 = 14176;
constexpr int ad_dguardq_char_b4 = 14177;
constexpr int ad_dguardq_char_b5 = 14178;
constexpr int ad_dguardq_char_b6 = 14179;
constexpr int ad_dguardq_fireball = 14180;
constexpr int ad_dguardq_magicb1 = 14181;
constexpr int ad_dguardq_magicb2 = 14182;
constexpr int ad_dguardq_magicb3 = 14183;
constexpr int ad_dguardq_magicb4 = 14184;
constexpr int ad_dguardq_magicb5 = 14185;
constexpr int ad_dguardq_magicb6 = 14186;
constexpr int ad_dguardq_magicb7 = 14187;
constexpr int ad_dguardq_magicb8 = 14188;
constexpr int ad_dguardq_magicb9 = 14189;
constexpr int ad_dguardq_magicb10 = 14190;
constexpr int ad_dguardq_magicb11 = 14191;
constexpr int ad_dguardq_magicb12 = 14192;
constexpr int ad_dguardq_magicb13 = 14193;
constexpr int ad_dguardq_pain1 = 14194;
constexpr int ad_dguardq_pain2 = 14195;
constexpr int ad_dguardq_pain3 = 14196;
constexpr int ad_dguardq_pain4 = 14197;
constexpr int ad_dguardq_pain5 = 14198;
constexpr int ad_dguardq_pain = 14199;
constexpr int ad_dguardq_die1 = 14200;
constexpr int ad_dguardq_die2 = 14201;
constexpr int ad_dguardq_die3 = 14202;
constexpr int ad_dguardq_die4 = 14203;
constexpr int ad_dguardq_die5 = 14204;
constexpr int ad_dguardq_die6 = 14205;
constexpr int ad_dguardq_die7 = 14206;
constexpr int ad_dguardq_die8 = 14207;
constexpr int ad_dguardq_die9 = 14208;
constexpr int ad_dguardq_die10 = 14209;
constexpr int ad_dguardq_die11 = 14210;
constexpr int ad_dguardq_die12 = 14211;
constexpr int ad_dguardq_dieb1 = 14212;
constexpr int ad_dguardq_dieb2 = 14213;
constexpr int ad_dguardq_dieb3 = 14214;
constexpr int ad_dguardq_dieb4 = 14215;
constexpr int ad_dguardq_dieb5 = 14216;
constexpr int ad_dguardq_dieb6 = 14217;
constexpr int ad_dguardq_dieb7 = 14218;
constexpr int ad_dguardq_dieb8 = 14219;
constexpr int ad_dguardq_dieb9 = 14220;
constexpr int ad_dguardq_die = 14221;
constexpr int ad_dguardq_sword_sound = 14222;
constexpr int ad_monster_death_guard = 14223;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dguard_death1_wav {68969}; // "dguard/death1.wav"
constexpr game::StrImm dguard_death2_wav {68970}; // "dguard/death2.wav"
constexpr game::StrImm dguard_fire_wav {68959}; // "dguard/fire.wav"
constexpr game::StrImm dguard_hit_wav {67646}; // "dguard/hit.wav"
constexpr game::StrImm dguard_idle_wav {68962}; // "dguard/idle.wav"
constexpr game::StrImm dguard_pain1_wav {68967}; // "dguard/pain1.wav"
constexpr game::StrImm dguard_pain2_wav {68968}; // "dguard/pain2.wav"
constexpr game::StrImm dguard_sight1_wav {68963}; // "dguard/sight1.wav"
constexpr game::StrImm dguard_sight2_wav {68964}; // "dguard/sight2.wav"
constexpr game::StrImm dguard_sight3_wav {68965}; // "dguard/sight3.wav"
constexpr game::StrImm dguard_sight4_wav {68966}; // "dguard/sight4.wav"
constexpr game::StrImm dguard_slash_wav {68958}; // "dguard/slash.wav"
constexpr game::StrImm dguard_slhit_wav {68955}; // "dguard/slhit.wav"
constexpr game::StrImm dguard_slmiss1_wav {68956}; // "dguard/slmiss1.wav"
constexpr game::StrImm dguard_slmiss2_wav {68957}; // "dguard/slmiss2.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dguardq_mdl {68961}; // "progs/h_dguardq.mdl"
constexpr game::StrImm progs_mon_dguardq_mdl {68960}; // "progs/mon_dguardq.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm was_slaughtered_by_a_death_guard {68971}; // " was slaughtered by a Death Guard\n"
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

// ad/ad_mon_dguardquoth.qc:85
void ad_dguardq_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand1);
	// void() ad_dguardq_stand1 =[ $stand1, ad_dguardq_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_dguardq_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:86
void ad_dguardq_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand2);
	// void() ad_dguardq_stand2 =[ $stand2, ad_dguardq_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dguardq_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:87
void ad_dguardq_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand3);
	// void() ad_dguardq_stand3 =[ $stand3, ad_dguardq_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dguardq_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:88
void ad_dguardq_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand4);
	// void() ad_dguardq_stand4 =[ $stand4, ad_dguardq_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dguardq_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:89
void ad_dguardq_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand5);
	// void() ad_dguardq_stand5 =[ $stand5, ad_dguardq_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dguardq_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:90
void ad_dguardq_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand6);
	// void() ad_dguardq_stand6 =[ $stand6, ad_dguardq_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dguardq_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:91
void ad_dguardq_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand7);
	// void() ad_dguardq_stand7 =[ $stand7, ad_dguardq_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dguardq_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:92
void ad_dguardq_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand8);
	// void() ad_dguardq_stand8 =[ $stand8, ad_dguardq_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dguardq_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:93
void ad_dguardq_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_stand9);
	// void() ad_dguardq_stand9 =[ $stand9, ad_dguardq_stand1 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dguardq_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dguardquoth.qc:96
void ad_dguardq_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk1);
	// void() ad_dguardq_walk1 =[ $walk1,  ad_dguardq_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().state (9.0f, G->ad_dguardq_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:97
void ad_dguardq_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk2);
	// void() ad_dguardq_walk2 =[ $walk2,  ad_dguardq_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (10.0f, G->ad_dguardq_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dguardquoth.qc:98
void ad_dguardq_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk3);
	// void() ad_dguardq_walk3 =[ $walk3,  ad_dguardq_walk4 ] {ad_ai_walk(5);};
	game::self ().state (11.0f, G->ad_dguardq_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dguardquoth.qc:99
void ad_dguardq_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk4);
	// void() ad_dguardq_walk4 =[ $walk4,  ad_dguardq_walk5 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_dguardq_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguardquoth.qc:100
void ad_dguardq_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk5);
	// void() ad_dguardq_walk5 =[ $walk5,  ad_dguardq_walk6 ] {ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_dguardq_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguardquoth.qc:101
void ad_dguardq_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk6);
	// void() ad_dguardq_walk6 =[ $walk6,  ad_dguardq_walk7 ] {ad_ai_walk(2);};
	game::self ().state (14.0f, G->ad_dguardq_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:102
void ad_dguardq_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk7);
	// void() ad_dguardq_walk7 =[ $walk7,  ad_dguardq_walk8 ] {ad_ai_walk(2);};
	game::self ().state (15.0f, G->ad_dguardq_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:103
void ad_dguardq_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk8);
	// void() ad_dguardq_walk8 =[ $walk8,  ad_dguardq_walk9 ] {ad_ai_walk(3);};
	game::self ().state (16.0f, G->ad_dguardq_walk9);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:104
void ad_dguardq_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk9);
	// void() ad_dguardq_walk9 =[ $walk9,  ad_dguardq_walk10 ] {ad_ai_walk(3);};
	game::self ().state (17.0f, G->ad_dguardq_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:105
void ad_dguardq_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk10);
	// void() ad_dguardq_walk10 =[ $walk10, ad_dguardq_walk11 ] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_dguardq_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguardquoth.qc:106
void ad_dguardq_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk11);
	// void() ad_dguardq_walk11 =[ $walk11, ad_dguardq_walk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (19.0f, G->ad_dguardq_walk12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:107
void ad_dguardq_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk12);
	// void() ad_dguardq_walk12 =[ $walk12, ad_dguardq_walk13 ] {ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_dguardq_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguardquoth.qc:108
void ad_dguardq_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk13);
	// void() ad_dguardq_walk13 =[ $walk13, ad_dguardq_walk14 ] {ad_ai_walk(6);};
	game::self ().state (21.0f, G->ad_dguardq_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dguardquoth.qc:109
void ad_dguardq_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk14);
	// void() ad_dguardq_walk14 =[ $walk14, ad_dguardq_walk15 ] {ad_ai_walk(2);};
	game::self ().state (22.0f, G->ad_dguardq_walk15);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:110
void ad_dguardq_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk15);
	// void() ad_dguardq_walk15 =[ $walk15, ad_dguardq_walk16 ] {ad_ai_walk(2);};
	game::self ().state (23.0f, G->ad_dguardq_walk16);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:111
void ad_dguardq_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk16);
	// void() ad_dguardq_walk16 =[ $walk16, ad_dguardq_walk17 ] {ad_ai_walk(4);};
	game::self ().state (24.0f, G->ad_dguardq_walk17);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dguardquoth.qc:112
void ad_dguardq_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk17);
	// void() ad_dguardq_walk17 =[ $walk17, ad_dguardq_walk18 ] {ad_ai_walk(3);};
	game::self ().state (25.0f, G->ad_dguardq_walk18);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:113
void ad_dguardq_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk18);
	// void() ad_dguardq_walk18 =[ $walk18, ad_dguardq_walk19 ] {ad_ai_walk(3);};
	game::self ().state (26.0f, G->ad_dguardq_walk19);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:114
void ad_dguardq_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk19);
	// void() ad_dguardq_walk19 =[ $walk19, ad_dguardq_walk20 ] {ad_ai_walk(3);};
	game::self ().state (27.0f, G->ad_dguardq_walk20);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dguardquoth.qc:115
void ad_dguardq_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_walk20);
	// void() ad_dguardq_walk20 =[ $walk20, ad_dguardq_walk1 ] {ad_ai_walk(2);};
	game::self ().state (28.0f, G->ad_dguardq_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguardquoth.qc:118
void ad_dguardq_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run1);
	// void() ad_dguardq_run1 =[ $run1, ad_dguardq_run2 ] {ad_monster_idle_sound();ad_ai_run(20);};
	game::self ().state (29.0f, G->ad_dguardq_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dguardquoth.qc:119
void ad_dguardq_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run2);
	// void() ad_dguardq_run2 =[ $run2, ad_dguardq_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (30.0f, G->ad_dguardq_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dguardquoth.qc:120
void ad_dguardq_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run3);
	// void() ad_dguardq_run3 =[ $run3, ad_dguardq_run4 ] {ad_ai_run(18);};
	game::self ().state (31.0f, G->ad_dguardq_run4);
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_dguardquoth.qc:121
void ad_dguardq_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run4);
	// void() ad_dguardq_run4 =[ $run4, ad_dguardq_run5 ] {ad_ai_run(16);};
	game::self ().state (32.0f, G->ad_dguardq_run5);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dguardquoth.qc:122
void ad_dguardq_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run5);
	// void() ad_dguardq_run5 =[ $run5, ad_dguardq_run6 ] {ad_ai_run(14);};
	game::self ().state (33.0f, G->ad_dguardq_run6);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_dguardquoth.qc:123
void ad_dguardq_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run6);
	// void() ad_dguardq_run6 =[ $run6, ad_dguardq_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (34.0f, G->ad_dguardq_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dguardquoth.qc:124
void ad_dguardq_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run7);
	// void() ad_dguardq_run7 =[ $run7, ad_dguardq_run8 ] {ad_ai_run(21);};
	game::self ().state (35.0f, G->ad_dguardq_run8);
	qc::ad_ai_run (21.0f);
}

// ad/ad_mon_dguardquoth.qc:125
void ad_dguardq_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_run8);
	// void() ad_dguardq_run8 =[ $run8, ad_dguardq_run1 ] {ad_ai_run(13);};
	game::self ().state (36.0f, G->ad_dguardq_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_dguardquoth.qc:130
void ad_dguardq_smashforward (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smashforward);
	// void() ad_dguardq_smashforward = { ad_ai_face(); ad_ai_forward(1); };
	qc::ad_ai_face (self);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_dguardquoth.qc:134
void ad_dguardq_meleesmash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_meleesmash);
	float ad_melee_dmg, t0;
	// ad_melee_dmg = 30;
	ad_melee_dmg = 30.0f;
	// ad_ai_damagebreakable(ad_melee_dmg * 3);
	qc::ad_ai_damagebreakable (ad_melee_dmg * 3.0f);
	// if (VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDGUARDQ,ad_FALSE), ad_FALSE, ad_FALSE) && ad_CanDamage (self.enemy, self)) { // AD support: reach and melee arc
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (557661, 3, qct::VR_MeleeBlow);
	t0 = F (OFS_RETURN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (self.enemy.health < ad_melee_dmg) ad_melee_dmg = ad_melee_dmg * 3;
		if (E (E (G->self)->enemy)->health < ad_melee_dmg)
		{
			ad_melee_dmg = ad_melee_dmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_melee_dmg, ad_DAMARMOR);
		qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_melee_dmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom () * 100.0f;
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), t0);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom () * 100.0f;
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), t0);
		// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
		}
		// sound(self, ad_CHAN_WEAPON, "dguard/slhit.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::dguard_slhit_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// sound(self, ad_CHAN_WEAPON, "dguard/slmiss1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::dguard_slmiss1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound(self, ad_CHAN_WEAPON, "dguard/slmiss2.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::dguard_slmiss2_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dguardquoth.qc:166
void ad_dguardq_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash1);
	// void() ad_dguardq_smash1 =[ $magica1, ad_dguardq_smash2 ] {
	self.state (79.0f, G->ad_dguardq_smash2);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	self.set (&qfields::ad_attack_state, G->TRUE_);
	// sound(self, ad_CHAN_VOICE, "dguard/slash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dguard_slash_wav, 1.0f, G->TRUE_);
	// ad_dguardq_smashforward();
	qc::ad_dguardq_smashforward (self);
	// };
}

// ad/ad_mon_dguardquoth.qc:172
void ad_dguardq_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash2);
	// void() ad_dguardq_smash2 =[ $magica2, ad_dguardq_smash3 ] {ad_dguardq_smashforward();};
	game::self ().state (80.0f, G->ad_dguardq_smash3);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:173
void ad_dguardq_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash3);
	// void() ad_dguardq_smash3 =[ $magica3, ad_dguardq_smash4 ] {ad_dguardq_smashforward();};
	game::self ().state (81.0f, G->ad_dguardq_smash4);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:174
void ad_dguardq_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash4);
	// void() ad_dguardq_smash4 =[ $magica4, ad_dguardq_smash5 ] {ad_dguardq_smashforward();};
	game::self ().state (82.0f, G->ad_dguardq_smash5);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:175
void ad_dguardq_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash5);
	// void() ad_dguardq_smash5 =[ $magica5, ad_dguardq_smash6 ] {ad_dguardq_smashforward();};
	game::self ().state (83.0f, G->ad_dguardq_smash6);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:176
void ad_dguardq_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash6);
	// void() ad_dguardq_smash6 =[ $magica6, ad_dguardq_smash7 ] {ad_dguardq_smashforward();};
	game::self ().state (84.0f, G->ad_dguardq_smash7);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:177
void ad_dguardq_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash7);
	// void() ad_dguardq_smash7 =[ $magica7, ad_dguardq_smash8 ] {ad_dguardq_smashforward();};
	game::self ().state (85.0f, G->ad_dguardq_smash8);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:178
void ad_dguardq_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash8);
	// void() ad_dguardq_smash8 =[ $magica8, ad_dguardq_smash9 ] {ad_dguardq_smashforward();};
	game::self ().state (86.0f, G->ad_dguardq_smash9);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:179
void ad_dguardq_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash9);
	// void() ad_dguardq_smash9 =[ $magica9, ad_dguardq_smash10 ] {ad_dguardq_smashforward();};
	game::self ().state (87.0f, G->ad_dguardq_smash10);
	qc::ad_dguardq_smashforward (game::self ());
}

// ad/ad_mon_dguardquoth.qc:180
void ad_dguardq_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash10);
	// void() ad_dguardq_smash10 =[ $magica10, ad_dguardq_smash11 ] {
	game::self ().state (88.0f, G->ad_dguardq_smash11);
	// ad_dguardq_smashforward();
	qc::ad_dguardq_smashforward (game::self ());
	// ad_dguardq_meleesmash();
	qc::ad_dguardq_meleesmash ();
	// };
}

// ad/ad_mon_dguardquoth.qc:184
void ad_dguardq_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash11);
	// void() ad_dguardq_smash11 =[ $magica11, ad_dguardq_smash12 ] {};
	game::self ().state (89.0f, G->ad_dguardq_smash12);
}

// ad/ad_mon_dguardquoth.qc:185
void ad_dguardq_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash12);
	// void() ad_dguardq_smash12 =[ $magica12, ad_dguardq_smash13 ] {};
	game::self ().state (90.0f, G->ad_dguardq_smash13);
}

// ad/ad_mon_dguardquoth.qc:186
void ad_dguardq_smash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash13);
	// void() ad_dguardq_smash13 =[ $magica13, ad_dguardq_smash14 ] {};
	game::self ().state (91.0f, G->ad_dguardq_smash14);
}

// ad/ad_mon_dguardquoth.qc:187
void ad_dguardq_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smash14);
	// void() ad_dguardq_smash14 =[ $magica14, ad_dguardq_run1 ] {ad_ai_face();};
	self.state (92.0f, G->ad_dguardq_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dguardquoth.qc:192
void ad_dguardq_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b1);
	// void() ad_dguardq_char_b1 = [ $char_b1, ad_dguardq_char_b2 ] {ad_ai_charge(24); ad_ai_melee();};
	game::self ().state (106.0f, G->ad_dguardq_char_b2);
	qc::ad_ai_charge (game::self (), 24.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:193
void ad_dguardq_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b2);
	// void() ad_dguardq_char_b2 = [ $char_b2, ad_dguardq_char_b3 ] {ad_dguardq_sword_sound(); ad_ai_charge(29); ad_ai_melee();};
	game::self ().state (107.0f, G->ad_dguardq_char_b3);
	qc::ad_dguardq_sword_sound (game::self ());
	qc::ad_ai_charge (game::self (), 29.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:194
void ad_dguardq_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b3);
	// void() ad_dguardq_char_b3 = [ $char_b3, ad_dguardq_char_b4 ] {ad_ai_charge(22); ad_ai_melee();};
	game::self ().state (108.0f, G->ad_dguardq_char_b4);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:195
void ad_dguardq_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b4);
	// void() ad_dguardq_char_b4 = [ $char_b4, ad_dguardq_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (109.0f, G->ad_dguardq_char_b5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:196
void ad_dguardq_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b5);
	// void() ad_dguardq_char_b5 = [ $char_b5, ad_dguardq_char_b6 ] {ad_ai_charge(18); ad_ai_melee();};
	game::self ().state (110.0f, G->ad_dguardq_char_b6);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:197
void ad_dguardq_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_char_b6);
	// void() ad_dguardq_char_b6 = [ $char_b6, ad_dguardq_run1 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (111.0f, G->ad_dguardq_run1);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:203
void ad_dguardq_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_fireball);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_dguardq_fireball, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dguardq_fireball, G->TRUE_) != 0.0f;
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
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 -16', ad_FALSE) ) {
	I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
	t0 = qc::ad_visxray (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, -16.0f), G->cVR_OffHand);
	if (!QI (t0))
	{
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = self.ad_attack_track - '0 0 16';
	ad_dir = self->ad_attack_track - glm::vec3 (0.0f, 0.0f, 16.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_DGQFB + (ad_skill * ad_SPEED_DGQFBSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_DGQFB + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_DGUARDQ, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_DGUARDQ, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dguardquoth.qc:231
void ad_dguardq_magicb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb1);
	glm::vec3 v0;
	// void() ad_dguardq_magicb1 =[ $magicb1, ad_dguardq_magicb2 ] {
	self.state (93.0f, G->ad_dguardq_magicb2);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound(self, ad_CHAN_WEAPON, "dguard/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dguard_fire_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dguardquoth.qc:235
void ad_dguardq_magicb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb2);
	// void() ad_dguardq_magicb2 =[ $magicb2, ad_dguardq_magicb3 ] {ad_ai_trackenemy();};
	self.state (94.0f, G->ad_dguardq_magicb3);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:236
void ad_dguardq_magicb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb3);
	// void() ad_dguardq_magicb3 =[ $magicb3, ad_dguardq_magicb4 ] {ad_ai_trackenemy();};
	self.state (95.0f, G->ad_dguardq_magicb4);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:237
void ad_dguardq_magicb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb4);
	// void() ad_dguardq_magicb4 =[ $magicb4, ad_dguardq_magicb5 ] {ad_ai_trackenemy();};
	self.state (96.0f, G->ad_dguardq_magicb5);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:238
void ad_dguardq_magicb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb5);
	// void() ad_dguardq_magicb5 =[ $magicb5, ad_dguardq_magicb6 ] {ad_ai_trackenemy();};
	self.state (97.0f, G->ad_dguardq_magicb6);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:239
void ad_dguardq_magicb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb6);
	// void() ad_dguardq_magicb6 =[ $magicb6, ad_dguardq_magicb7 ] {ad_ai_trackenemy();};
	self.state (98.0f, G->ad_dguardq_magicb7);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:240
void ad_dguardq_magicb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb7);
	// void() ad_dguardq_magicb7 =[ $magicb7, ad_dguardq_magicb8 ] {ad_ai_trackenemy();};
	self.state (99.0f, G->ad_dguardq_magicb8);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:241
void ad_dguardq_magicb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb8);
	// void() ad_dguardq_magicb8 =[ $magicb8, ad_dguardq_magicb9 ] {ad_ai_trackenemy();};
	self.state (100.0f, G->ad_dguardq_magicb9);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dguardquoth.qc:242
void ad_dguardq_magicb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb9);
	// void() ad_dguardq_magicb9 =[ $magicb9, ad_dguardq_magicb10] {
	self.state (101.0f, G->ad_dguardq_magicb10);
	// ad_ai_trackenemy();ad_dguardq_fireball();};
	qc::ad_ai_trackenemy (self);
	qc::ad_dguardq_fireball (self);
}

// ad/ad_mon_dguardquoth.qc:244
void ad_dguardq_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb10);
	// void() ad_dguardq_magicb10 =[ $magicb10, ad_dguardq_magicb11] {};
	game::self ().state (102.0f, G->ad_dguardq_magicb11);
}

// ad/ad_mon_dguardquoth.qc:245
void ad_dguardq_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb11);
	// void() ad_dguardq_magicb11 =[ $magicb11, ad_dguardq_magicb12] {};
	game::self ().state (103.0f, G->ad_dguardq_magicb12);
}

// ad/ad_mon_dguardquoth.qc:246
void ad_dguardq_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb12);
	// void() ad_dguardq_magicb12 =[ $magicb12, ad_dguardq_magicb13] {};
	game::self ().state (104.0f, G->ad_dguardq_magicb13);
}

// ad/ad_mon_dguardquoth.qc:247
void ad_dguardq_magicb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_magicb13);
	// void() ad_dguardq_magicb13 =[ $magicb13, ad_dguardq_run1] {ad_ai_face();};
	self.state (105.0f, G->ad_dguardq_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dguardquoth.qc:250
void ad_dguardq_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain1);
	// void() ad_dguardq_pain1 =[ $pain1,  ad_dguardq_pain2 ] {};
	game::self ().state (37.0f, G->ad_dguardq_pain2);
}

// ad/ad_mon_dguardquoth.qc:251
void ad_dguardq_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain2);
	// void() ad_dguardq_pain2 =[ $pain2,  ad_dguardq_pain3 ] {};
	game::self ().state (38.0f, G->ad_dguardq_pain3);
}

// ad/ad_mon_dguardquoth.qc:252
void ad_dguardq_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain3);
	// void() ad_dguardq_pain3 =[ $pain3,  ad_dguardq_pain4 ] {};
	game::self ().state (39.0f, G->ad_dguardq_pain4);
}

// ad/ad_mon_dguardquoth.qc:253
void ad_dguardq_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain4);
	// void() ad_dguardq_pain4 =[ $pain4,  ad_dguardq_pain5 ] {};
	game::self ().state (40.0f, G->ad_dguardq_pain5);
}

// ad/ad_mon_dguardquoth.qc:254
void ad_dguardq_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain5);
	// void() ad_dguardq_pain5 =[ $pain5,  ad_dguardq_run1 ] {};
	game::self ().state (41.0f, G->ad_dguardq_run1);
}

// ad/ad_mon_dguardquoth.qc:258
void ad_dguardq_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_dguardq_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_dguardq_pain1 ();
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
			// ad_dguardq_pain1 ();
			qc::ad_dguardq_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_dguardquoth.qc:278
void ad_dguardq_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die1);
	// void() ad_dguardq_die1 =[ $death1, ad_dguardq_die2 ] {ad_ai_forward(10);};
	self.state (42.0f, G->ad_dguardq_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dguardquoth.qc:279
void ad_dguardq_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die2);
	// void() ad_dguardq_die2 =[ $death2, ad_dguardq_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (43.0f, G->ad_dguardq_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dguardquoth.qc:280
void ad_dguardq_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die3);
	// void() ad_dguardq_die3 =[ $death3, ad_dguardq_die4 ] {ad_monster_check_gib();
	game::self ().state (44.0f, G->ad_dguardq_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguardquoth.qc:282
void ad_dguardq_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die4);
	// void() ad_dguardq_die4 =[ $death4, ad_dguardq_die5 ] {};
	game::self ().state (45.0f, G->ad_dguardq_die5);
}

// ad/ad_mon_dguardquoth.qc:283
void ad_dguardq_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die5);
	// void() ad_dguardq_die5 =[ $death5, ad_dguardq_die6 ] {};
	game::self ().state (46.0f, G->ad_dguardq_die6);
}

// ad/ad_mon_dguardquoth.qc:284
void ad_dguardq_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die6);
	// void() ad_dguardq_die6 =[ $death6, ad_dguardq_die7 ] {};
	game::self ().state (47.0f, G->ad_dguardq_die7);
}

// ad/ad_mon_dguardquoth.qc:285
void ad_dguardq_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die7);
	// void() ad_dguardq_die7 =[ $death7, ad_dguardq_die8 ] {};
	game::self ().state (48.0f, G->ad_dguardq_die8);
}

// ad/ad_mon_dguardquoth.qc:286
void ad_dguardq_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die8);
	// void() ad_dguardq_die8 =[ $death8, ad_dguardq_die9 ] {ad_ai_forward(10);};
	self.state (49.0f, G->ad_dguardq_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dguardquoth.qc:287
void ad_dguardq_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die9);
	// void() ad_dguardq_die9 =[ $death9, ad_dguardq_die10 ] {ad_ai_forward(11);};
	self.state (50.0f, G->ad_dguardq_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dguardquoth.qc:288
void ad_dguardq_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die10);
	// void() ad_dguardq_die10 =[ $death10, ad_dguardq_die11 ] {};
	game::self ().state (51.0f, G->ad_dguardq_die11);
}

// ad/ad_mon_dguardquoth.qc:289
void ad_dguardq_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die11);
	// void() ad_dguardq_die11 =[ $death11, ad_dguardq_die12 ] {ad_monster_death_postcheck();};
	self.state (52.0f, G->ad_dguardq_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguardquoth.qc:290
void ad_dguardq_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die12);
	// void() ad_dguardq_die12 =[ $death12, ad_dguardq_die12 ] {ad_monster_deadbody_check();};
	self.state (53.0f, G->ad_dguardq_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguardquoth.qc:293
void ad_dguardq_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb1);
	// void() ad_dguardq_dieb1 =[ $deathb1, ad_dguardq_dieb2 ] {};
	game::self ().state (54.0f, G->ad_dguardq_dieb2);
}

// ad/ad_mon_dguardquoth.qc:294
void ad_dguardq_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb2);
	// void() ad_dguardq_dieb2 =[ $deathb2, ad_dguardq_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (55.0f, G->ad_dguardq_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dguardquoth.qc:295
void ad_dguardq_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb3);
	// void() ad_dguardq_dieb3 =[ $deathb3, ad_dguardq_dieb4 ] {ad_monster_check_gib();
	game::self ().state (56.0f, G->ad_dguardq_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dguardquoth.qc:297
void ad_dguardq_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb4);
	// void() ad_dguardq_dieb4 =[ $deathb4, ad_dguardq_dieb5 ] {};
	game::self ().state (57.0f, G->ad_dguardq_dieb5);
}

// ad/ad_mon_dguardquoth.qc:298
void ad_dguardq_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb5);
	// void() ad_dguardq_dieb5 =[ $deathb5, ad_dguardq_dieb6 ] {};
	game::self ().state (58.0f, G->ad_dguardq_dieb6);
}

// ad/ad_mon_dguardquoth.qc:299
void ad_dguardq_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb6);
	// void() ad_dguardq_dieb6 =[ $deathb6, ad_dguardq_dieb7 ] {};
	game::self ().state (59.0f, G->ad_dguardq_dieb7);
}

// ad/ad_mon_dguardquoth.qc:300
void ad_dguardq_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb7);
	// void() ad_dguardq_dieb7 =[ $deathb7, ad_dguardq_dieb8 ] {};
	game::self ().state (60.0f, G->ad_dguardq_dieb8);
}

// ad/ad_mon_dguardquoth.qc:301
void ad_dguardq_dieb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb8);
	// void() ad_dguardq_dieb8 =[ $deathb8, ad_dguardq_dieb9 ] {ad_monster_death_postcheck();};
	self.state (61.0f, G->ad_dguardq_dieb9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dguardquoth.qc:302
void ad_dguardq_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_dieb9);
	// void() ad_dguardq_dieb9 =[ $deathb9, ad_dguardq_dieb9 ] {ad_monster_deadbody_check();};
	self.state (62.0f, G->ad_dguardq_dieb9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dguardquoth.qc:306
void ad_dguardq_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dguardq_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dguardq_die1 (game::self ());
			// };
			return;
		}
		// else ad_dguardq_dieb1 ();     // Backward - standard
		qc::ad_dguardq_dieb1 ();
	}
	// };
}

// ad/ad_mon_dguardquoth.qc:320
void ad_dguardq_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_sword_sound);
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

// ad/ad_mon_dguardquoth.qc:332
void ad_monster_death_guard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_guard);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dguardq.mdl";   // dguard.mdl (quoth)
	self.set (&qfields::mdl, qstr::progs_mon_dguardq_mdl);
	// self.ad_headmdl = "progs/h_dguardq.mdl";  // h_dguard.mdl (quoth)
	self.set (&qfields::ad_headmdl, qstr::progs_h_dguardq_mdl);
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_DGUARDQ);  // fireball.mdl (quoth)
	bi::precache_model (Str (G->ad_MODEL_PROJ_DGUARDQ));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "dguard/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::dguard_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_count = 4;
	self.set (&qfields::ad_sight_count, 4.0f);
	// self.ad_sight_sound = "dguard/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::dguard_sight1_wav);
	// self.ad_sight_sound2 = "dguard/sight2.wav";
	self.set (&qfields::ad_sight_sound2, qstr::dguard_sight2_wav);
	// self.ad_sight_sound3 = "dguard/sight3.wav";
	self.set (&qfields::ad_sight_sound3, qstr::dguard_sight3_wav);
	// self.ad_sight_sound4 = "dguard/sight4.wav";
	self.set (&qfields::ad_sight_sound4, qstr::dguard_sight4_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (self->ad_sight_sound2);
	// precache_sound (self.ad_sight_sound3);
	bi::precache_sound (self->ad_sight_sound3);
	// precache_sound (self.ad_sight_sound4);
	bi::precache_sound (self->ad_sight_sound4);
	// self.ad_pain_sound = "dguard/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::dguard_pain1_wav);
	// self.ad_pain_sound2 = "dguard/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::dguard_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_death_sound = "dguard/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::dguard_death1_wav);
	// self.ad_death_sound2 = "dguard/death2.wav";
	self.set (&qfields::ad_death_sound2, qstr::dguard_death2_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// precache_sound ("dguard/fire.wav");
	bi::precache_sound (qstr::dguard_fire_wav);
	// precache_sound ("dguard/hit.wav");
	bi::precache_sound (qstr::dguard_hit_wav);
	// precache_sound ("dguard/slash.wav");
	bi::precache_sound (qstr::dguard_slash_wav);
	// precache_sound ("dguard/slhit.wav");
	bi::precache_sound (qstr::dguard_slhit_wav);
	// precache_sound ("dguard/slmiss1.wav");
	bi::precache_sound (qstr::dguard_slmiss1_wav);
	// precache_sound ("dguard/slmiss2.wav");
	bi::precache_sound (qstr::dguard_slmiss2_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 125;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 125.0f);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	self.set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	self.set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_timeout = 1.25;    // Higher than a knight
	self.set (&qfields::ad_pain_timeout, 1.25f);
	// self.ad_pain_longanim = ad_TRUE;    // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;   // Lighter than Hell Knight
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_attack_offset = '20 0 24';   // End of sword
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 24.0f));
	// self.ad_poisonous = ad_FALSE;     // No support for this
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was slaughtered by a Death Guard\n";
	self.set (&qfields::ad_deathstring, qstr::was_slaughtered_by_a_death_guard);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DGuardQCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DGuardQCheckAttack);
	// self.ad_th_stand = ad_dguardq_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_dguardq_stand1);
	// self.ad_th_walk = ad_dguardq_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_dguardq_walk1);
	// self.ad_th_run = ad_dguardq_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_dguardq_run1);
	// self.ad_th_melee = ad_dguardq_smash1;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_dguardq_smash1);
	// self.ad_th_charge = ad_dguardq_char_b1; // Charge attack
	self.set (&qfields::ad_th_charge, G->ad_dguardq_char_b1);
	// self.ad_th_missile = ad_dguardq_magicb1; // Fireball
	self.set (&qfields::ad_th_missile, G->ad_dguardq_magicb1);
	// self.ad_th_pain = ad_dguardq_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_dguardq_pain);
	// self.ad_th_die = ad_dguardq_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_dguardq_die);
	// self.ad_classtype = ad_CT_MONDGUARDQ;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDGUARDQ);
	// self.ad_classgroup = ad_CG_DKNIGHT;  // Classic tincan!
	self.set (&qfields::ad_classgroup, G->ad_CG_DKNIGHT);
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
void ad_dguardq_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand1 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand2 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand3 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand4 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand5 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand6 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand7 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand8 ();
	QCPP_DONEG ();
}
void ad_dguardq_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_stand9 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk1 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk2 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk3 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk4 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk5 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk6 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk7 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk8 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk9 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk10 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk11 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk12 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk13 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk14 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk15 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk16 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk17 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk18 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk19 ();
	QCPP_DONEG ();
}
void ad_dguardq_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_walk20 ();
	QCPP_DONEG ();
}
void ad_dguardq_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run1 ();
	QCPP_DONEG ();
}
void ad_dguardq_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run2 ();
	QCPP_DONEG ();
}
void ad_dguardq_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run3 ();
	QCPP_DONEG ();
}
void ad_dguardq_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run4 ();
	QCPP_DONEG ();
}
void ad_dguardq_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run5 ();
	QCPP_DONEG ();
}
void ad_dguardq_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run6 ();
	QCPP_DONEG ();
}
void ad_dguardq_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run7 ();
	QCPP_DONEG ();
}
void ad_dguardq_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_run8 ();
	QCPP_DONEG ();
}
void ad_dguardq_smashforward ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smashforward (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_meleesmash ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_meleesmash ();
	QCPP_DONEG ();
}
void ad_dguardq_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash2 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash3 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash4 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash5 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash6 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash7 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash8 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash9 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash10 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash11 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash12 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash13 ();
	QCPP_DONEG ();
}
void ad_dguardq_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_char_b1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b1 ();
	QCPP_DONEG ();
}
void ad_dguardq_char_b2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b2 ();
	QCPP_DONEG ();
}
void ad_dguardq_char_b3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b3 ();
	QCPP_DONEG ();
}
void ad_dguardq_char_b4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b4 ();
	QCPP_DONEG ();
}
void ad_dguardq_char_b5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b5 ();
	QCPP_DONEG ();
}
void ad_dguardq_char_b6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_char_b6 ();
	QCPP_DONEG ();
}
void ad_dguardq_fireball ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_fireball (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb2 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb3 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb4 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb5 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb6 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb7 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_magicb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb10 ();
	QCPP_DONEG ();
}
void ad_dguardq_magicb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb11 ();
	QCPP_DONEG ();
}
void ad_dguardq_magicb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb12 ();
	QCPP_DONEG ();
}
void ad_dguardq_magicb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_magicb13 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain1 ();
	QCPP_DONEG ();
}
void ad_dguardq_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain2 ();
	QCPP_DONEG ();
}
void ad_dguardq_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain3 ();
	QCPP_DONEG ();
}
void ad_dguardq_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain4 ();
	QCPP_DONEG ();
}
void ad_dguardq_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain5 ();
	QCPP_DONEG ();
}
void ad_dguardq_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dguardq_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die2 ();
	QCPP_DONEG ();
}
void ad_dguardq_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die3 ();
	QCPP_DONEG ();
}
void ad_dguardq_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die4 ();
	QCPP_DONEG ();
}
void ad_dguardq_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die5 ();
	QCPP_DONEG ();
}
void ad_dguardq_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die6 ();
	QCPP_DONEG ();
}
void ad_dguardq_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die7 ();
	QCPP_DONEG ();
}
void ad_dguardq_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die10 ();
	QCPP_DONEG ();
}
void ad_dguardq_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb1 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb2 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb3 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb4 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb5 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb6 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb7 ();
	QCPP_DONEG ();
}
void ad_dguardq_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb8 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die ();
	QCPP_DONEG ();
}
void ad_dguardq_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_death_guard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_death_guard ();
	QCPP_DONEG ();
}
} // namespace qct
