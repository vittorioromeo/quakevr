// ad_mon_ogre.cpp -- the game code of QuakeC's ad/ad_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_ogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_ogre.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ogre_stand1 = 12051;
constexpr int ad_ogre_stand2 = 12052;
constexpr int ad_ogre_stand3 = 12053;
constexpr int ad_ogre_stand4 = 12054;
constexpr int ad_ogre_stand5 = 12055;
constexpr int ad_ogre_stand6 = 12056;
constexpr int ad_ogre_stand7 = 12057;
constexpr int ad_ogre_stand8 = 12058;
constexpr int ad_ogre_stand9 = 12059;
constexpr int ad_ogre_walk1 = 12060;
constexpr int ad_ogre_walk2 = 12061;
constexpr int ad_ogre_walk3 = 12062;
constexpr int ad_ogre_walk4 = 12063;
constexpr int ad_ogre_walk5 = 12064;
constexpr int ad_ogre_walk6 = 12065;
constexpr int ad_ogre_walk7 = 12066;
constexpr int ad_ogre_walk8 = 12067;
constexpr int ad_ogre_walk9 = 12068;
constexpr int ad_ogre_walk10 = 12069;
constexpr int ad_ogre_walk11 = 12070;
constexpr int ad_ogre_walk12 = 12071;
constexpr int ad_ogre_walk13 = 12072;
constexpr int ad_ogre_walk14 = 12073;
constexpr int ad_ogre_walk15 = 12074;
constexpr int ad_ogre_walk16 = 12075;
constexpr int ad_ogre_run1 = 12076;
constexpr int ad_ogre_run2 = 12077;
constexpr int ad_ogre_run3 = 12078;
constexpr int ad_ogre_run4 = 12079;
constexpr int ad_ogre_run5 = 12080;
constexpr int ad_ogre_run6 = 12081;
constexpr int ad_ogre_run7 = 12082;
constexpr int ad_ogre_run8 = 12083;
constexpr int ad_chainsaw = 12084;
constexpr int ad_ogre_swing1 = 12085;
constexpr int ad_ogre_swing2 = 12086;
constexpr int ad_ogre_swing3 = 12087;
constexpr int ad_ogre_swing4 = 12088;
constexpr int ad_ogre_swing5 = 12089;
constexpr int ad_ogre_swing6 = 12090;
constexpr int ad_ogre_swing7 = 12091;
constexpr int ad_ogre_swing8 = 12092;
constexpr int ad_ogre_swing9 = 12093;
constexpr int ad_ogre_swing10 = 12094;
constexpr int ad_ogre_swing11 = 12095;
constexpr int ad_ogre_swing12 = 12096;
constexpr int ad_ogre_swing13 = 12097;
constexpr int ad_ogre_swing14 = 12098;
constexpr int ad_ogre_smash1 = 12099;
constexpr int ad_ogre_smash2 = 12100;
constexpr int ad_ogre_smash3 = 12101;
constexpr int ad_ogre_smash4 = 12102;
constexpr int ad_ogre_smash5 = 12103;
constexpr int ad_ogre_smash6 = 12104;
constexpr int ad_ogre_smash7 = 12105;
constexpr int ad_ogre_smash8 = 12106;
constexpr int ad_ogre_smash9 = 12107;
constexpr int ad_ogre_smash10 = 12108;
constexpr int ad_ogre_smash11 = 12109;
constexpr int ad_ogre_smash12 = 12110;
constexpr int ad_ogre_smash13 = 12111;
constexpr int ad_ogre_smash14 = 12112;
constexpr int ad_ogre_melee = 12113;
constexpr int ad_OgreFireNails = 12114;
constexpr int ad_ogre_shoot1 = 12115;
constexpr int ad_ogre_shoot2 = 12116;
constexpr int ad_ogre_shoot3 = 12117;
constexpr int ad_ogre_shoot4 = 12118;
constexpr int ad_ogre_shoot5 = 12119;
constexpr int ad_ogre_shoot6 = 12120;
constexpr int ad_ogre_shoot7 = 12121;
constexpr int ad_ogre_nail1 = 12122;
constexpr int ad_ogre_nail2 = 12123;
constexpr int ad_ogre_nail3 = 12124;
constexpr int ad_ogre_nail4 = 12125;
constexpr int ad_ogre_nail5 = 12126;
constexpr int ad_ogre_nail6 = 12127;
constexpr int ad_ogre_nail7 = 12128;
constexpr int ad_ogre_pain1 = 12129;
constexpr int ad_ogre_pain2 = 12130;
constexpr int ad_ogre_pain3 = 12131;
constexpr int ad_ogre_pain4 = 12132;
constexpr int ad_ogre_pain5 = 12133;
constexpr int ad_ogre_painb1 = 12134;
constexpr int ad_ogre_painb2 = 12135;
constexpr int ad_ogre_painb3 = 12136;
constexpr int ad_ogre_painc1 = 12137;
constexpr int ad_ogre_painc2 = 12138;
constexpr int ad_ogre_painc3 = 12139;
constexpr int ad_ogre_painc4 = 12140;
constexpr int ad_ogre_painc5 = 12141;
constexpr int ad_ogre_painc6 = 12142;
constexpr int ad_ogre_paind1 = 12143;
constexpr int ad_ogre_paind2 = 12144;
constexpr int ad_ogre_paind3 = 12145;
constexpr int ad_ogre_paind4 = 12146;
constexpr int ad_ogre_paind5 = 12147;
constexpr int ad_ogre_paind6 = 12148;
constexpr int ad_ogre_paind7 = 12149;
constexpr int ad_ogre_paind8 = 12150;
constexpr int ad_ogre_paind9 = 12151;
constexpr int ad_ogre_paind10 = 12152;
constexpr int ad_ogre_paind11 = 12153;
constexpr int ad_ogre_paind12 = 12154;
constexpr int ad_ogre_paind13 = 12155;
constexpr int ad_ogre_paind14 = 12156;
constexpr int ad_ogre_paind15 = 12157;
constexpr int ad_ogre_paind16 = 12158;
constexpr int ad_ogre_paine1 = 12159;
constexpr int ad_ogre_paine2 = 12160;
constexpr int ad_ogre_paine3 = 12161;
constexpr int ad_ogre_paine4 = 12162;
constexpr int ad_ogre_paine5 = 12163;
constexpr int ad_ogre_paine6 = 12164;
constexpr int ad_ogre_paine7 = 12165;
constexpr int ad_ogre_paine8 = 12166;
constexpr int ad_ogre_paine9 = 12167;
constexpr int ad_ogre_paine10 = 12168;
constexpr int ad_ogre_paine11 = 12169;
constexpr int ad_ogre_paine12 = 12170;
constexpr int ad_ogre_paine13 = 12171;
constexpr int ad_ogre_paine14 = 12172;
constexpr int ad_ogre_paine15 = 12173;
constexpr int ad_ogre_pain = 12174;
constexpr int ad_ogre_die1 = 12175;
constexpr int ad_ogre_die2 = 12176;
constexpr int ad_ogre_die3 = 12177;
constexpr int ad_ogre_die4 = 12178;
constexpr int ad_ogre_die5 = 12179;
constexpr int ad_ogre_die6 = 12180;
constexpr int ad_ogre_die7 = 12181;
constexpr int ad_ogre_die8 = 12182;
constexpr int ad_ogre_die9 = 12183;
constexpr int ad_ogre_die10 = 12184;
constexpr int ad_ogre_die11 = 12185;
constexpr int ad_ogre_die12 = 12186;
constexpr int ad_ogre_die13 = 12187;
constexpr int ad_ogre_die14 = 12188;
constexpr int ad_ogre_bdie1 = 12189;
constexpr int ad_ogre_bdie2 = 12190;
constexpr int ad_ogre_bdie3 = 12191;
constexpr int ad_ogre_bdie4 = 12192;
constexpr int ad_ogre_bdie5 = 12193;
constexpr int ad_ogre_bdie6 = 12194;
constexpr int ad_ogre_bdie7 = 12195;
constexpr int ad_ogre_bdie8 = 12196;
constexpr int ad_ogre_bdie9 = 12197;
constexpr int ad_ogre_bdie10 = 12198;
constexpr int ad_ogre_die = 12199;
constexpr int ad_ogre_wakeup1 = 12200;
constexpr int ad_ogre_wakeup2 = 12201;
constexpr int ad_ogre_wakeup3 = 12202;
constexpr int ad_ogre_wakeup4 = 12203;
constexpr int ad_ogre_wakeup5 = 12204;
constexpr int ad_ogre_wakeup6 = 12205;
constexpr int ad_ogre_wakeup7 = 12206;
constexpr int ad_ogre_wakeup8 = 12207;
constexpr int ad_ogre_wakeup9 = 12208;
constexpr int ad_ogre_fishd6 = 12209;
constexpr int ad_ogre_fishd7 = 12210;
constexpr int ad_ogre_fishd8 = 12211;
constexpr int ad_ogre_fishd9 = 12212;
constexpr int ad_ogre_fishd10 = 12213;
constexpr int ad_ogre_fishd11 = 12214;
constexpr int ad_ogre_fishd12 = 12215;
constexpr int ad_ogre_fishd13 = 12216;
constexpr int ad_ogre_fishd14 = 12217;
constexpr int ad_ogre_fishd15 = 12218;
constexpr int ad_ogre_fishd16 = 12219;
constexpr int ad_ogre_fishwakeup = 12220;
constexpr int ad_monster_ogre_precache = 12221;
constexpr int ad_monster_ogre = 12222;
constexpr int ad_monster_ogre_marksman = 12223;
constexpr int ad_monster_ogre_flak = 12224;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_nail_fire_wav {68739}; // "ogre/nail_fire.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_ogre_mdl {68740}; // "progs/mon_ogre.mdl"
constexpr game::StrImm progs_w_chainsaw_mdl {68741}; // "progs/w_chainsaw.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm was_destroyed_by_an_ogre_nl {56660}; // " was destroyed by an Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_ogre.qc:51
void ad_ogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand1);
	// void() ad_ogre_stand1 =[ $stand1, ad_ogre_stand2 ] {ad_ai_stand();};
	game::self ().state (0.0f, G->ad_ogre_stand2);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:52
void ad_ogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand2);
	// void() ad_ogre_stand2 =[ $stand2, ad_ogre_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_ogre_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:53
void ad_ogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand3);
	// void() ad_ogre_stand3 =[ $stand3, ad_ogre_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_ogre_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:54
void ad_ogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand4);
	// void() ad_ogre_stand4 =[ $stand4, ad_ogre_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_ogre_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:55
void ad_ogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand5);
	// void() ad_ogre_stand5 =[ $stand5, ad_ogre_stand6 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (4.0f, G->ad_ogre_stand6);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:56
void ad_ogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand6);
	// void() ad_ogre_stand6 =[ $stand6, ad_ogre_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_ogre_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:57
void ad_ogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand7);
	// void() ad_ogre_stand7 =[ $stand7, ad_ogre_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_ogre_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:58
void ad_ogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand8);
	// void() ad_ogre_stand8 =[ $stand8, ad_ogre_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_ogre_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:59
void ad_ogre_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_stand9);
	// void() ad_ogre_stand9 =[ $stand9, ad_ogre_stand1 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_ogre_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_ogre.qc:62
void ad_ogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk1);
	// void() ad_ogre_walk1 =[ $walk1,  ad_ogre_walk2 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (9.0f, G->ad_ogre_walk2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:63
void ad_ogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk2);
	// void() ad_ogre_walk2 =[ $walk2,  ad_ogre_walk3 ] {ad_ai_walk(2);};
	game::self ().state (10.0f, G->ad_ogre_walk3);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:64
void ad_ogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk3);
	// void() ad_ogre_walk3 =[ $walk3,  ad_ogre_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().state (11.0f, G->ad_ogre_walk4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:65
void ad_ogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk4);
	// void() ad_ogre_walk4 =[ $walk4,  ad_ogre_walk5 ] {ad_ai_walk(2);};
	game::self ().state (12.0f, G->ad_ogre_walk5);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:66
void ad_ogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk5);
	// void() ad_ogre_walk5 =[ $walk5,  ad_ogre_walk6 ] {ad_ai_walk(2);};
	game::self ().state (13.0f, G->ad_ogre_walk6);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:67
void ad_ogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk6);
	bool t0;
	// void() ad_ogre_walk6 =[ $walk6,  ad_ogre_walk7 ] {ad_ai_walk(5);
	game::self ().state (14.0f, G->ad_ogre_walk7);
	qc::ad_ai_walk (5.0f);
	// if (random() < 0.1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// ad/ad_mon_ogre.qc:69
void ad_ogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk7);
	// void() ad_ogre_walk7 =[ $walk7,  ad_ogre_walk8 ] {ad_ai_walk(3);};
	game::self ().state (15.0f, G->ad_ogre_walk8);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:70
void ad_ogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk8);
	// void() ad_ogre_walk8 =[ $walk8,  ad_ogre_walk9 ] {ad_ai_walk(2);};
	game::self ().state (16.0f, G->ad_ogre_walk9);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:71
void ad_ogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk9);
	// void() ad_ogre_walk9 =[ $walk9,  ad_ogre_walk10 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (17.0f, G->ad_ogre_walk10);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:72
void ad_ogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk10);
	// void() ad_ogre_walk10 =[ $walk10, ad_ogre_walk11 ] {ad_ai_walk(1);};
	game::self ().state (18.0f, G->ad_ogre_walk11);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_ogre.qc:73
void ad_ogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk11);
	// void() ad_ogre_walk11 =[ $walk11, ad_ogre_walk12 ] {ad_ai_walk(2);};
	game::self ().state (19.0f, G->ad_ogre_walk12);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_ogre.qc:74
void ad_ogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk12);
	// void() ad_ogre_walk12 =[ $walk12, ad_ogre_walk13 ] {ad_ai_walk(3);};
	game::self ().state (20.0f, G->ad_ogre_walk13);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:75
void ad_ogre_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk13);
	// void() ad_ogre_walk13 =[ $walk13, ad_ogre_walk14 ] {ad_ai_walk(3);};
	game::self ().state (21.0f, G->ad_ogre_walk14);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:76
void ad_ogre_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk14);
	// void() ad_ogre_walk14 =[ $walk14, ad_ogre_walk15 ] {ad_ai_walk(3);};
	game::self ().state (22.0f, G->ad_ogre_walk15);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:77
void ad_ogre_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk15);
	// void() ad_ogre_walk15 =[ $walk15, ad_ogre_walk16 ] {ad_ai_walk(3);};
	game::self ().state (23.0f, G->ad_ogre_walk16);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_ogre.qc:78
void ad_ogre_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_walk16);
	// void() ad_ogre_walk16 =[ $walk16, ad_ogre_walk1 ] {ad_ai_walk(4);};
	game::self ().state (24.0f, G->ad_ogre_walk1);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_ogre.qc:81
void ad_ogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run1);
	// void() ad_ogre_run1 =[ $run1,  ad_ogre_run2 ] {ad_monster_idle_sound(); ad_ai_run(9);};
	game::self ().state (25.0f, G->ad_ogre_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (9.0f);
}

// ad/ad_mon_ogre.qc:82
void ad_ogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run2);
	// void() ad_ogre_run2 =[ $run2,  ad_ogre_run3 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	game::self ().state (26.0f, G->ad_ogre_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_ogre.qc:83
void ad_ogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run3);
	// void() ad_ogre_run3 =[ $run3,  ad_ogre_run4 ] {ad_ai_run(8);};
	game::self ().state (27.0f, G->ad_ogre_run4);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_ogre.qc:84
void ad_ogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run4);
	// void() ad_ogre_run4 =[ $run4,  ad_ogre_run5 ] {ad_ai_run(22);};
	game::self ().state (28.0f, G->ad_ogre_run5);
	qc::ad_ai_run (22.0f);
}

// ad/ad_mon_ogre.qc:85
void ad_ogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run5);
	// void() ad_ogre_run5 =[ $run5,  ad_ogre_run6 ] {ad_ai_run(16);};
	game::self ().state (29.0f, G->ad_ogre_run6);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_ogre.qc:86
void ad_ogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run6);
	// void() ad_ogre_run6 =[ $run6,  ad_ogre_run7 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(4);};
	game::self ().state (30.0f, G->ad_ogre_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_ogre.qc:87
void ad_ogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run7);
	// void() ad_ogre_run7 =[ $run7,  ad_ogre_run8 ] {ad_ai_run(13);};
	game::self ().state (31.0f, G->ad_ogre_run8);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_ogre.qc:88
void ad_ogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_run8);
	// void() ad_ogre_run8 =[ $run8,  ad_ogre_run1 ] {ad_ai_run(24);};
	game::self ().state (32.0f, G->ad_ogre_run1);
	qc::ad_ai_run (24.0f);
}

// ad/ad_mon_ogre.qc:94
void ad_chainsaw (float ad_side, float ad_dmgmultipler)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_chainsaw);
	float ad_ldmg;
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
	// ad_ai_damagebreakable(20);       // Damage any breakables
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange,ad_FALSE), !vr_melee_ahead, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.q
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, G->cVR_OffHand);
	t0 = QI (qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (!G->vr_melee_ahead), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * (4*ad_dmgmultipler);
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * (4.0f * ad_dmgmultipler);
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_ogre.qc:118
void ad_ogre_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing1);
	// void() ad_ogre_swing1 =[ $swing1,  ad_ogre_swing2 ] {ad_ai_charge(11);};
	self.state (33.0f, G->ad_ogre_swing2);
	qc::ad_ai_charge (self, 11.0f);
}

// ad/ad_mon_ogre.qc:119
void ad_ogre_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing2);
	// void() ad_ogre_swing2 =[ $swing2,  ad_ogre_swing3 ] {ad_ai_charge(1);};
	self.state (34.0f, G->ad_ogre_swing3);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_ogre.qc:120
void ad_ogre_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing3);
	// void() ad_ogre_swing3 =[ $swing3,  ad_ogre_swing4 ] {ad_ai_charge(4);};
	self.state (35.0f, G->ad_ogre_swing4);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_ogre.qc:121
void ad_ogre_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing4);
	// void() ad_ogre_swing4 =[ $swing4,  ad_ogre_swing5 ] {ad_ai_charge(13);};
	self.state (36.0f, G->ad_ogre_swing5);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_ogre.qc:122
void ad_ogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing5);
	float t0, t1;
	// void() ad_ogre_swing5 =[ $swing5,  ad_ogre_swing6 ] {ad_monster_footstep(ad_FALSE);
	game::self ().state (37.0f, G->ad_ogre_swing6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// ad_ai_charge(9); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	qc::ad_ai_charge (game::self (), 9.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542273, t0);
}

// ad/ad_mon_ogre.qc:124
void ad_ogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing6);
	float t0, t1;
	// void() ad_ogre_swing6 =[ $swing6,  ad_ogre_swing7 ] {ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (38.0f, G->ad_ogre_swing7);
	qc::ad_chainsaw (200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542284, t0);
}

// ad/ad_mon_ogre.qc:125
void ad_ogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing7);
	float t0, t1;
	// void() ad_ogre_swing7 =[ $swing7,  ad_ogre_swing8 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (39.0f, G->ad_ogre_swing8);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542295, t0);
}

// ad/ad_mon_ogre.qc:126
void ad_ogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing8);
	float t0, t1;
	// void() ad_ogre_swing8 =[ $swing8,  ad_ogre_swing9 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (40.0f, G->ad_ogre_swing9);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542306, t0);
}

// ad/ad_mon_ogre.qc:127
void ad_ogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing9);
	float t0, t1;
	// void() ad_ogre_swing9 =[ $swing9,  ad_ogre_swing10 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (41.0f, G->ad_ogre_swing10);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542317, t0);
}

// ad/ad_mon_ogre.qc:128
void ad_ogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing10);
	float t0, t1;
	// void() ad_ogre_swing10 =[ $swing10,  ad_ogre_swing11 ] {ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (42.0f, G->ad_ogre_swing11);
	qc::ad_chainsaw (-200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542328, t0);
}

// ad/ad_mon_ogre.qc:129
void ad_ogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing11);
	float t0, t1;
	// void() ad_ogre_swing11 =[ $swing11,  ad_ogre_swing12 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (43.0f, G->ad_ogre_swing12);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542339, t0);
}

// ad/ad_mon_ogre.qc:130
void ad_ogre_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing12);
	// void() ad_ogre_swing12 =[ $swing12,  ad_ogre_swing13 ] {ad_ai_charge(3);};
	self.state (44.0f, G->ad_ogre_swing13);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_ogre.qc:131
void ad_ogre_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing13);
	// void() ad_ogre_swing13 =[ $swing13,  ad_ogre_swing14 ] {ad_ai_charge(8);};
	self.state (45.0f, G->ad_ogre_swing14);
	qc::ad_ai_charge (self, 8.0f);
}

// ad/ad_mon_ogre.qc:132
void ad_ogre_swing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_swing14);
	// void() ad_ogre_swing14 =[ $swing14,  ad_ogre_run1 ] {ad_ai_charge(9);};
	self.state (46.0f, G->ad_ogre_run1);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_ogre.qc:135
void ad_ogre_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash1);
	// void() ad_ogre_smash1 =[ $smash1,  ad_ogre_smash2 ] {ad_ai_charge(6);};
	self.state (47.0f, G->ad_ogre_smash2);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_ogre.qc:136
void ad_ogre_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash2);
	// void() ad_ogre_smash2 =[ $smash2,  ad_ogre_smash3 ] {ad_ai_charge(0);};
	self.state (48.0f, G->ad_ogre_smash3);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_ogre.qc:137
void ad_ogre_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash3);
	// void() ad_ogre_smash3 =[ $smash3,  ad_ogre_smash4 ] {ad_ai_charge(0);};
	self.state (49.0f, G->ad_ogre_smash4);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_ogre.qc:138
void ad_ogre_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash4);
	// void() ad_ogre_smash4 =[ $smash4,  ad_ogre_smash5 ] {ad_ai_charge(1);};
	self.state (50.0f, G->ad_ogre_smash5);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_ogre.qc:139
void ad_ogre_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash5);
	// void() ad_ogre_smash5 =[ $smash5,  ad_ogre_smash6 ] {ad_ai_charge(4);};
	self.state (51.0f, G->ad_ogre_smash6);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_ogre.qc:140
void ad_ogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash6);
	bool t0;
	// void() ad_ogre_smash6 =[ $smash6,  ad_ogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	game::self ().state (52.0f, G->ad_ogre_smash7);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:141
void ad_ogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash7);
	bool t0;
	// void() ad_ogre_smash7 =[ $smash7,  ad_ogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	game::self ().state (53.0f, G->ad_ogre_smash8);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:142
void ad_ogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash8);
	bool t0;
	// void() ad_ogre_smash8 =[ $smash8,  ad_ogre_smash9 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(10); else ad_ai_charge(10); vr_melee_ahead = ad_TRUE; ad_chai
	game::self ().state (54.0f, G->ad_ogre_smash9);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 10.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 10.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:143
void ad_ogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash9);
	bool t0;
	// void() ad_ogre_smash9 =[ $smash9,  ad_ogre_smash10 ] {ad_monster_footstep(ad_FALSE); if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(13); else ad_ai_charge(13); v
	game::self ().state (55.0f, G->ad_ogre_smash10);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 13.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 13.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:144
void ad_ogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash10);
	// void() ad_ogre_smash10 =[ $smash10,  ad_ogre_smash11 ] {vr_melee_ahead = ad_TRUE; ad_chainsaw(1,1); vr_melee_ahead = ad_FALSE;}; // AD support: melee arc: the s
	game::self ().state (56.0f, G->ad_ogre_smash11);
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (1.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:145
void ad_ogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash11);
	float t0, t1;
	// void() ad_ogre_smash11 =[ $smash11,  ad_ogre_smash12 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(2); else ad_ai_charge(2); vr_melee_ahead = ad_TRUE; ad_cha
	game::self ().state (57.0f, G->ad_ogre_smash12);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (QI (t0))
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 2.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 2.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_ogre.qc:147
void ad_ogre_smash12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash12);
	// void() ad_ogre_smash12 =[ $smash12,  ad_ogre_smash13 ] {ad_ai_charge(0);};
	self.state (58.0f, G->ad_ogre_smash13);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_ogre.qc:148
void ad_ogre_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash13);
	// void() ad_ogre_smash13 =[ $smash13,  ad_ogre_smash14 ] {ad_ai_charge(4);};
	self.state (59.0f, G->ad_ogre_smash14);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_ogre.qc:149
void ad_ogre_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_smash14);
	// void() ad_ogre_smash14 =[ $smash14,  ad_ogre_run1 ] {ad_ai_charge(12);};
	self.state (60.0f, G->ad_ogre_run1);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_ogre.qc:153
void ad_ogre_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_melee);
	bool t0;
	// sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// if (random() > 0.5) ad_ogre_smash1 ();
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		qc::ad_ogre_smash1 (self);
		// };
		return;
	}
	// else ad_ogre_swing1 ();
	qc::ad_ogre_swing1 (self);
	// };
}

// ad/ad_mon_ogre.qc:164
void ad_OgreFireNails (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreFireNails);
	float ad_loopvar, t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_OgreFireNails, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_OgreFireNails, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_loopvar = 0;
	ad_loopvar = 0.0f;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NAILOGREPROJ + (ad_skill * ad_SPEED_NAILOGRESKILL);
	const float baseSpeed = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
	self.set (&qfields::ad_attack_speed, baseSpeed * projectile::nailScale);
	// sound(self, ad_CHAN_WEAPON, "ogre/nail_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_nail_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// while (ad_loopvar < self.ad_attack_count) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopvar < self->ad_attack_count))
			break;
		// ad_vec = (ad_crandom()*20)*v_right + (ad_crandom()*20)*v_up;
		t0 = qc::ad_crandom () * 20.0f;
		v0 = t0 * G->v_right;
		t0 = qc::ad_crandom () * 20.0f;
		ad_vec = v0 + (t0 * G->v_up);
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
		// ad_loopvar = ad_loopvar + 1;
		ad_loopvar = ad_loopvar + 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_ogre.qc:195
void ad_ogre_shoot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot1);
	// void() ad_ogre_shoot1 =[ $shoot1, ad_ogre_shoot2 ] {
	self.state (61.0f, G->ad_ogre_shoot2);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound();
	qc::ad_MonsterGrenadeSound (self);
	// self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:201
void ad_ogre_shoot2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot2);
	// void() ad_ogre_shoot2 =[ $shoot2, ad_ogre_shoot3 ] {
	self.state (62.0f, G->ad_ogre_shoot3);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:205
void ad_ogre_shoot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot3);
	// void() ad_ogre_shoot3 =[ $shoot2, ad_ogre_shoot4 ] {
	self.state (62.0f, G->ad_ogre_shoot4);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:209
void ad_ogre_shoot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot4);
	float t0;
	// void() ad_ogre_shoot4 =[ $shoot3, ad_ogre_shoot5 ] {
	self.state (63.0f, G->ad_ogre_shoot5);
	// if (VR_AimCone_Wait(ad_ogre_shoot4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_ogre_shoot4, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);
	qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin);
	// };
}

// ad/ad_mon_ogre.qc:215
void ad_ogre_shoot5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot5);
	// void() ad_ogre_shoot5 =[ $shoot4, ad_ogre_shoot6 ] {};
	game::self ().state (64.0f, G->ad_ogre_shoot6);
}

// ad/ad_mon_ogre.qc:216
void ad_ogre_shoot6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot6);
	// void() ad_ogre_shoot6 =[ $shoot5, ad_ogre_shoot7 ] {};
	game::self ().state (65.0f, G->ad_ogre_shoot7);
}

// ad/ad_mon_ogre.qc:217
void ad_ogre_shoot7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_shoot7);
	// void() ad_ogre_shoot7 =[ $shoot6, ad_ogre_run1 ] {ad_ai_face();};
	self.state (66.0f, G->ad_ogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_ogre.qc:220
void ad_ogre_nail1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail1);
	// void() ad_ogre_nail1 =[ $shoot1, ad_ogre_nail2 ] {ad_ai_face();};
	self.state (61.0f, G->ad_ogre_nail2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_ogre.qc:221
void ad_ogre_nail2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail2);
	// void() ad_ogre_nail2 =[ $shoot2, ad_ogre_nail3 ] {ad_ai_face();};
	self.state (62.0f, G->ad_ogre_nail3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_ogre.qc:222
void ad_ogre_nail3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail3);
	// void() ad_ogre_nail3 =[ $shoot2, ad_ogre_nail4 ] {ad_ai_face();};
	self.state (62.0f, G->ad_ogre_nail4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_ogre.qc:223
void ad_ogre_nail4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail4);
	// void() ad_ogre_nail4 =[ $shoot3, ad_ogre_nail5 ] {ad_ai_face();ad_OgreFireNails();};
	self.state (63.0f, G->ad_ogre_nail5);
	qc::ad_ai_face (self);
	qc::ad_OgreFireNails (self);
}

// ad/ad_mon_ogre.qc:224
void ad_ogre_nail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail5);
	// void() ad_ogre_nail5 =[ $shoot4, ad_ogre_nail6 ] {};
	game::self ().state (64.0f, G->ad_ogre_nail6);
}

// ad/ad_mon_ogre.qc:225
void ad_ogre_nail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail6);
	// void() ad_ogre_nail6 =[ $shoot5, ad_ogre_nail7 ] {};
	game::self ().state (65.0f, G->ad_ogre_nail7);
}

// ad/ad_mon_ogre.qc:226
void ad_ogre_nail7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_nail7);
	// void() ad_ogre_nail7 =[ $shoot6, ad_ogre_run1  ] {ad_ai_face();};
	self.state (66.0f, G->ad_ogre_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_ogre.qc:231
void ad_ogre_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain1);
	// void() ad_ogre_pain1 =[ $pain1,  ad_ogre_pain2 ] {};
	game::self ().state (67.0f, G->ad_ogre_pain2);
}

// ad/ad_mon_ogre.qc:232
void ad_ogre_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain2);
	// void() ad_ogre_pain2 =[ $pain2,  ad_ogre_pain3 ] {};
	game::self ().state (68.0f, G->ad_ogre_pain3);
}

// ad/ad_mon_ogre.qc:233
void ad_ogre_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain3);
	// void() ad_ogre_pain3 =[ $pain3,  ad_ogre_pain4 ] {};
	game::self ().state (69.0f, G->ad_ogre_pain4);
}

// ad/ad_mon_ogre.qc:234
void ad_ogre_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain4);
	// void() ad_ogre_pain4 =[ $pain4,  ad_ogre_pain5 ] {};
	game::self ().state (70.0f, G->ad_ogre_pain5);
}

// ad/ad_mon_ogre.qc:235
void ad_ogre_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain5);
	// void() ad_ogre_pain5 =[ $pain5,  ad_ogre_run1 ] {};
	game::self ().state (71.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:238
void ad_ogre_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painb1);
	// void() ad_ogre_painb1 =[ $painb1, ad_ogre_painb2 ] {};
	game::self ().state (72.0f, G->ad_ogre_painb2);
}

// ad/ad_mon_ogre.qc:239
void ad_ogre_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painb2);
	// void() ad_ogre_painb2 =[ $painb2, ad_ogre_painb3 ] {};
	game::self ().state (73.0f, G->ad_ogre_painb3);
}

// ad/ad_mon_ogre.qc:240
void ad_ogre_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painb3);
	// void() ad_ogre_painb3 =[ $painb3, ad_ogre_run1 ] {};
	game::self ().state (74.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:243
void ad_ogre_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc1);
	// void() ad_ogre_painc1 =[ $painc1, ad_ogre_painc2 ] {};
	game::self ().state (75.0f, G->ad_ogre_painc2);
}

// ad/ad_mon_ogre.qc:244
void ad_ogre_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc2);
	// void() ad_ogre_painc2 =[ $painc2, ad_ogre_painc3 ] {};
	game::self ().state (76.0f, G->ad_ogre_painc3);
}

// ad/ad_mon_ogre.qc:245
void ad_ogre_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc3);
	// void() ad_ogre_painc3 =[ $painc3, ad_ogre_painc4 ] {};
	game::self ().state (77.0f, G->ad_ogre_painc4);
}

// ad/ad_mon_ogre.qc:246
void ad_ogre_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc4);
	// void() ad_ogre_painc4 =[ $painc4, ad_ogre_painc5 ] {};
	game::self ().state (78.0f, G->ad_ogre_painc5);
}

// ad/ad_mon_ogre.qc:247
void ad_ogre_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc5);
	// void() ad_ogre_painc5 =[ $painc5, ad_ogre_painc6 ] {};
	game::self ().state (79.0f, G->ad_ogre_painc6);
}

// ad/ad_mon_ogre.qc:248
void ad_ogre_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_painc6);
	// void() ad_ogre_painc6 =[ $painc6, ad_ogre_run1 ] {};
	game::self ().state (80.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:251
void ad_ogre_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind1);
	// void() ad_ogre_paind1 =[ $paind1, ad_ogre_paind2 ] {};
	game::self ().state (81.0f, G->ad_ogre_paind2);
}

// ad/ad_mon_ogre.qc:252
void ad_ogre_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind2);
	// void() ad_ogre_paind2 =[ $paind2, ad_ogre_paind3 ] {ad_ai_pain(10);};
	game::self ().state (82.0f, G->ad_ogre_paind3);
	qc::ad_ai_pain (game::self (), 10.0f);
}

// ad/ad_mon_ogre.qc:253
void ad_ogre_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind3);
	// void() ad_ogre_paind3 =[ $paind3, ad_ogre_paind4 ] {ad_ai_pain(9);};
	game::self ().state (83.0f, G->ad_ogre_paind4);
	qc::ad_ai_pain (game::self (), 9.0f);
}

// ad/ad_mon_ogre.qc:254
void ad_ogre_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind4);
	// void() ad_ogre_paind4 =[ $paind4, ad_ogre_paind5 ] {ad_monster_footstep(ad_FALSE);ad_ai_pain(4);};
	self.state (84.0f, G->ad_ogre_paind5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_pain (self, 4.0f);
}

// ad/ad_mon_ogre.qc:255
void ad_ogre_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind5);
	// void() ad_ogre_paind5 =[ $paind5, ad_ogre_paind6 ] {};
	game::self ().state (85.0f, G->ad_ogre_paind6);
}

// ad/ad_mon_ogre.qc:256
void ad_ogre_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind6);
	// void() ad_ogre_paind6 =[ $paind6, ad_ogre_paind7 ] {};
	game::self ().state (86.0f, G->ad_ogre_paind7);
}

// ad/ad_mon_ogre.qc:257
void ad_ogre_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind7);
	// void() ad_ogre_paind7 =[ $paind7, ad_ogre_paind8 ] {};
	game::self ().state (87.0f, G->ad_ogre_paind8);
}

// ad/ad_mon_ogre.qc:258
void ad_ogre_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind8);
	// void() ad_ogre_paind8 =[ $paind8, ad_ogre_paind9 ] {};
	game::self ().state (88.0f, G->ad_ogre_paind9);
}

// ad/ad_mon_ogre.qc:259
void ad_ogre_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind9);
	// void() ad_ogre_paind9 =[ $paind9, ad_ogre_paind10 ] {};
	game::self ().state (89.0f, G->ad_ogre_paind10);
}

// ad/ad_mon_ogre.qc:260
void ad_ogre_paind10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind10);
	// void() ad_ogre_paind10=[ $paind10, ad_ogre_paind11 ] {ad_monster_footstep(ad_FALSE);};
	self.state (90.0f, G->ad_ogre_paind11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_ogre.qc:261
void ad_ogre_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind11);
	// void() ad_ogre_paind11=[ $paind11, ad_ogre_paind12 ] {};
	game::self ().state (91.0f, G->ad_ogre_paind12);
}

// ad/ad_mon_ogre.qc:262
void ad_ogre_paind12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind12);
	// void() ad_ogre_paind12=[ $paind12, ad_ogre_paind13 ] {ad_monster_footstep(ad_FALSE);};
	self.state (92.0f, G->ad_ogre_paind13);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_ogre.qc:263
void ad_ogre_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind13);
	// void() ad_ogre_paind13=[ $paind13, ad_ogre_paind14 ] {};
	game::self ().state (93.0f, G->ad_ogre_paind14);
}

// ad/ad_mon_ogre.qc:264
void ad_ogre_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind14);
	// void() ad_ogre_paind14=[ $paind14, ad_ogre_paind15 ] {};
	game::self ().state (94.0f, G->ad_ogre_paind15);
}

// ad/ad_mon_ogre.qc:265
void ad_ogre_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind15);
	// void() ad_ogre_paind15=[ $paind15, ad_ogre_paind16 ] {};
	game::self ().state (95.0f, G->ad_ogre_paind16);
}

// ad/ad_mon_ogre.qc:266
void ad_ogre_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paind16);
	// void() ad_ogre_paind16=[ $paind16, ad_ogre_run1 ] {};
	game::self ().state (96.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:269
void ad_ogre_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine1);
	// void() ad_ogre_paine1 =[ $paine1, ad_ogre_paine2 ] {};
	game::self ().state (97.0f, G->ad_ogre_paine2);
}

// ad/ad_mon_ogre.qc:270
void ad_ogre_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine2);
	// void() ad_ogre_paine2 =[ $paine2, ad_ogre_paine3 ] {ad_ai_pain(10);};
	game::self ().state (98.0f, G->ad_ogre_paine3);
	qc::ad_ai_pain (game::self (), 10.0f);
}

// ad/ad_mon_ogre.qc:271
void ad_ogre_paine3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine3);
	// void() ad_ogre_paine3 =[ $paine3, ad_ogre_paine4 ] {ad_monster_footstep(ad_FALSE);ad_ai_pain(9);};
	self.state (99.0f, G->ad_ogre_paine4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_pain (self, 9.0f);
}

// ad/ad_mon_ogre.qc:272
void ad_ogre_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine4);
	// void() ad_ogre_paine4 =[ $paine4, ad_ogre_paine5 ] {ad_ai_pain(4);};
	game::self ().state (100.0f, G->ad_ogre_paine5);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_ogre.qc:273
void ad_ogre_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine5);
	// void() ad_ogre_paine5 =[ $paine5, ad_ogre_paine6 ] {};
	game::self ().state (101.0f, G->ad_ogre_paine6);
}

// ad/ad_mon_ogre.qc:274
void ad_ogre_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine6);
	// void() ad_ogre_paine6 =[ $paine6, ad_ogre_paine7 ] {};
	game::self ().state (102.0f, G->ad_ogre_paine7);
}

// ad/ad_mon_ogre.qc:275
void ad_ogre_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine7);
	// void() ad_ogre_paine7 =[ $paine7, ad_ogre_paine8 ] {};
	game::self ().state (103.0f, G->ad_ogre_paine8);
}

// ad/ad_mon_ogre.qc:276
void ad_ogre_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine8);
	// void() ad_ogre_paine8 =[ $paine8, ad_ogre_paine9 ] {};
	game::self ().state (104.0f, G->ad_ogre_paine9);
}

// ad/ad_mon_ogre.qc:277
void ad_ogre_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine9);
	// void() ad_ogre_paine9 =[ $paine9, ad_ogre_paine10 ] {};
	game::self ().state (105.0f, G->ad_ogre_paine10);
}

// ad/ad_mon_ogre.qc:278
void ad_ogre_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine10);
	// void() ad_ogre_paine10=[ $paine10, ad_ogre_paine11 ] {};
	game::self ().state (106.0f, G->ad_ogre_paine11);
}

// ad/ad_mon_ogre.qc:279
void ad_ogre_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine11);
	// void() ad_ogre_paine11=[ $paine11, ad_ogre_paine12 ] {};
	game::self ().state (107.0f, G->ad_ogre_paine12);
}

// ad/ad_mon_ogre.qc:280
void ad_ogre_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine12);
	// void() ad_ogre_paine12=[ $paine12, ad_ogre_paine13 ] {};
	game::self ().state (108.0f, G->ad_ogre_paine13);
}

// ad/ad_mon_ogre.qc:281
void ad_ogre_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine13);
	// void() ad_ogre_paine13=[ $paine13, ad_ogre_paine14 ] {};
	game::self ().state (109.0f, G->ad_ogre_paine14);
}

// ad/ad_mon_ogre.qc:282
void ad_ogre_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine14);
	// void() ad_ogre_paine14=[ $paine14, ad_ogre_paine15 ] {};
	game::self ().state (110.0f, G->ad_ogre_paine15);
}

// ad/ad_mon_ogre.qc:283
void ad_ogre_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_paine15);
	// void() ad_ogre_paine15=[ $paine15, ad_ogre_run1 ] {};
	game::self ().state (111.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:287
void ad_ogre_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain);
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
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.25) ad_ogre_pain1 ();
			if (self->lip < 0.25f)
			{
				qc::ad_ogre_pain1 ();
				// else if (self.lip < 0.5) ad_ogre_painb1 ();
			}
			else if (self->lip < 0.5f)
			{
				qc::ad_ogre_painb1 ();
				// else if (self.lip < 0.75) ad_ogre_painc1 ();
			}
			else if (self->lip < 0.75f)
			{
				qc::ad_ogre_painc1 ();
				// else if (self.lip < 0.88) {
			}
			else if (self->lip < 0.879999995f)
			{
				// ad_ogre_paind1 ();
				qc::ad_ogre_paind1 ();
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// else {
				// ad_ogre_paine1 ();
			}
			else
			{
				qc::ad_ogre_paine1 ();
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.6;
				self.set (&qfields::ad_pain_finished, G->time + 1.60000002f);
				// ad_ogre_paind1 (); // Fall to ground
				qc::ad_ogre_paind1 ();
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.5;
			self.set (&qfields::ad_pain_finished, G->time + 1.5f);
			// ad_ogre_paine1 (); // Stagger backwards
			qc::ad_ogre_paine1 ();
		}
		// };
	}
}

// ad/ad_mon_ogre.qc:329
void ad_ogre_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die1);
	// void() ad_ogre_die1 =[ $death1, ad_ogre_die2 ] {};
	game::self ().state (112.0f, G->ad_ogre_die2);
}

// ad/ad_mon_ogre.qc:330
void ad_ogre_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die2);
	// void() ad_ogre_die2 =[ $death2, ad_ogre_die3 ] {ad_monster_check_gib();};
	game::self ().state (113.0f, G->ad_ogre_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_ogre.qc:331
void ad_ogre_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die3);
	// void() ad_ogre_die3 =[ $death3, ad_ogre_die4 ] {ad_monster_check_gib();
	game::self ().state (114.0f, G->ad_ogre_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_ogre.qc:333
void ad_ogre_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die4);
	// void() ad_ogre_die4 =[ $death4, ad_ogre_die5 ] {};
	game::self ().state (115.0f, G->ad_ogre_die5);
}

// ad/ad_mon_ogre.qc:334
void ad_ogre_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die5);
	// void() ad_ogre_die5 =[ $death5, ad_ogre_die6 ] {};
	game::self ().state (116.0f, G->ad_ogre_die6);
}

// ad/ad_mon_ogre.qc:335
void ad_ogre_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die6);
	// void() ad_ogre_die6 =[ $death6, ad_ogre_die7 ] {};
	game::self ().state (117.0f, G->ad_ogre_die7);
}

// ad/ad_mon_ogre.qc:336
void ad_ogre_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die7);
	// void() ad_ogre_die7 =[ $death7, ad_ogre_die8 ] {};
	game::self ().state (118.0f, G->ad_ogre_die8);
}

// ad/ad_mon_ogre.qc:337
void ad_ogre_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die8);
	// void() ad_ogre_die8 =[ $death8, ad_ogre_die9 ] {};
	game::self ().state (119.0f, G->ad_ogre_die9);
}

// ad/ad_mon_ogre.qc:338
void ad_ogre_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die9);
	// void() ad_ogre_die9 =[ $death9, ad_ogre_die10 ] {};
	game::self ().state (120.0f, G->ad_ogre_die10);
}

// ad/ad_mon_ogre.qc:339
void ad_ogre_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die10);
	// void() ad_ogre_die10 =[ $death10, ad_ogre_die11 ] {};
	game::self ().state (121.0f, G->ad_ogre_die11);
}

// ad/ad_mon_ogre.qc:340
void ad_ogre_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die11);
	// void() ad_ogre_die11 =[ $death11, ad_ogre_die12 ] {};
	game::self ().state (122.0f, G->ad_ogre_die12);
}

// ad/ad_mon_ogre.qc:341
void ad_ogre_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die12);
	// void() ad_ogre_die12 =[ $death12, ad_ogre_die13 ] {};
	game::self ().state (123.0f, G->ad_ogre_die13);
}

// ad/ad_mon_ogre.qc:342
void ad_ogre_die13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die13);
	// void() ad_ogre_die13 =[ $death13, ad_ogre_die14 ] {ad_monster_death_postcheck();};
	self.state (124.0f, G->ad_ogre_die14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_ogre.qc:343
void ad_ogre_die14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die14);
	// void() ad_ogre_die14 =[ $death14, ad_ogre_die14 ] {ad_monster_deadbody_check();};
	self.state (125.0f, G->ad_ogre_die14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_ogre.qc:346
void ad_ogre_bdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie1);
	// void() ad_ogre_bdie1 =[ $bdeath1, ad_ogre_bdie2 ] {};
	game::self ().state (126.0f, G->ad_ogre_bdie2);
}

// ad/ad_mon_ogre.qc:347
void ad_ogre_bdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie2);
	// void() ad_ogre_bdie2 =[ $bdeath2, ad_ogre_bdie3 ] {ad_monster_check_gib();ad_ai_forward(5);};
	game::self ().state (127.0f, G->ad_ogre_bdie3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 5.0f);
}

// ad/ad_mon_ogre.qc:348
void ad_ogre_bdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie3);
	// void() ad_ogre_bdie3 =[ $bdeath3, ad_ogre_bdie4 ] {ad_monster_check_gib();
	game::self ().state (128.0f, G->ad_ogre_bdie4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_ogre.qc:350
void ad_ogre_bdie4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie4);
	// void() ad_ogre_bdie4 =[ $bdeath4, ad_ogre_bdie5 ] {ad_ai_forward(1);};
	self.state (129.0f, G->ad_ogre_bdie5);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_ogre.qc:351
void ad_ogre_bdie5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie5);
	// void() ad_ogre_bdie5 =[ $bdeath5, ad_ogre_bdie6 ] {ad_ai_forward(3);};
	self.state (130.0f, G->ad_ogre_bdie6);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_ogre.qc:352
void ad_ogre_bdie6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie6);
	// void() ad_ogre_bdie6 =[ $bdeath6, ad_ogre_bdie7 ] {ad_ai_forward(7);};
	self.state (131.0f, G->ad_ogre_bdie7);
	qc::ad_ai_forward (self, 7.0f);
}

// ad/ad_mon_ogre.qc:353
void ad_ogre_bdie7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie7);
	// void() ad_ogre_bdie7 =[ $bdeath7, ad_ogre_bdie8 ] {ad_ai_forward(25);};
	self.state (132.0f, G->ad_ogre_bdie8);
	qc::ad_ai_forward (self, 25.0f);
}

// ad/ad_mon_ogre.qc:354
void ad_ogre_bdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie8);
	// void() ad_ogre_bdie8 =[ $bdeath8, ad_ogre_bdie9 ] {};
	game::self ().state (133.0f, G->ad_ogre_bdie9);
}

// ad/ad_mon_ogre.qc:355
void ad_ogre_bdie9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie9);
	// void() ad_ogre_bdie9 =[ $bdeath9, ad_ogre_bdie10 ] {ad_monster_death_postcheck();};
	self.state (134.0f, G->ad_ogre_bdie10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_ogre.qc:356
void ad_ogre_bdie10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_bdie10);
	// void() ad_ogre_bdie10 =[ $bdeath10, ad_ogre_bdie10 ] {ad_monster_deadbody_check();};
	self.state (135.0f, G->ad_ogre_bdie10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_ogre.qc:360
void ad_ogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.5) ad_ogre_die1();
		if (E (G->self)->lip < 0.5f)
		{
			qc::ad_ogre_die1 ();
			// };
			return;
		}
		// else ad_ogre_bdie1();
		qc::ad_ogre_bdie1 ();
	}
	// };
}

// ad/ad_mon_ogre.qc:377
void ad_ogre_wakeup1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup1);
	// void() ad_ogre_wakeup1 =[ $smash7, ad_ogre_wakeup2] {ad_monster_sightsound();};
	self.state (53.0f, G->ad_ogre_wakeup2);
	qc::ad_monster_sightsound (self);
}

// ad/ad_mon_ogre.qc:378
void ad_ogre_wakeup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup2);
	// void() ad_ogre_wakeup2 =[ $smash6, ad_ogre_wakeup3] {};
	game::self ().state (52.0f, G->ad_ogre_wakeup3);
}

// ad/ad_mon_ogre.qc:379
void ad_ogre_wakeup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup3);
	// void() ad_ogre_wakeup3 =[ $smash8, ad_ogre_wakeup4] {};
	game::self ().state (54.0f, G->ad_ogre_wakeup4);
}

// ad/ad_mon_ogre.qc:380
void ad_ogre_wakeup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup4);
	// void() ad_ogre_wakeup4 =[ $smash9, ad_ogre_wakeup5 ] {};
	game::self ().state (55.0f, G->ad_ogre_wakeup5);
}

// ad/ad_mon_ogre.qc:381
void ad_ogre_wakeup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup5);
	// void() ad_ogre_wakeup5 =[ $smash10, ad_ogre_wakeup6 ] {};
	game::self ().state (56.0f, G->ad_ogre_wakeup6);
}

// ad/ad_mon_ogre.qc:382
void ad_ogre_wakeup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup6);
	// void() ad_ogre_wakeup6 =[ $smash11, ad_ogre_wakeup7 ] {};
	game::self ().state (57.0f, G->ad_ogre_wakeup7);
}

// ad/ad_mon_ogre.qc:383
void ad_ogre_wakeup7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup7);
	// void() ad_ogre_wakeup7 =[ $smash12, ad_ogre_wakeup8 ] {};
	game::self ().state (58.0f, G->ad_ogre_wakeup8);
}

// ad/ad_mon_ogre.qc:384
void ad_ogre_wakeup8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup8);
	// void() ad_ogre_wakeup8 =[ $smash13, ad_ogre_wakeup9 ] {};
	game::self ().state (59.0f, G->ad_ogre_wakeup9);
}

// ad/ad_mon_ogre.qc:385
void ad_ogre_wakeup9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_wakeup9);
	// void() ad_ogre_wakeup9 =[ $smash14, ad_ogre_run1 ] {};
	game::self ().state (60.0f, G->ad_ogre_run1);
}

// ad/ad_mon_ogre.qc:390
void ad_ogre_fishd6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd6);
	// void() ad_ogre_fishd6 =[ $paind6, ad_ogre_fishd7 ] {};
	game::self ().state (86.0f, G->ad_ogre_fishd7);
}

// ad/ad_mon_ogre.qc:391
void ad_ogre_fishd7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd7);
	// void() ad_ogre_fishd7 =[ $paind7, ad_ogre_fishd8 ] {};
	game::self ().state (87.0f, G->ad_ogre_fishd8);
}

// ad/ad_mon_ogre.qc:392
void ad_ogre_fishd8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd8);
	// void() ad_ogre_fishd8 =[ $paind8, ad_ogre_fishd9 ] {};
	game::self ().state (88.0f, G->ad_ogre_fishd9);
}

// ad/ad_mon_ogre.qc:393
void ad_ogre_fishd9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd9);
	// void() ad_ogre_fishd9 =[ $paind9, ad_ogre_fishd10 ] {};
	game::self ().state (89.0f, G->ad_ogre_fishd10);
}

// ad/ad_mon_ogre.qc:394
void ad_ogre_fishd10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd10);
	// void() ad_ogre_fishd10=[ $paind10, ad_ogre_fishd11 ] {ad_monster_footstep(ad_FALSE);};
	self.state (90.0f, G->ad_ogre_fishd11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_ogre.qc:395
void ad_ogre_fishd11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd11);
	// void() ad_ogre_fishd11=[ $paind11, ad_ogre_fishd12 ] {};
	game::self ().state (91.0f, G->ad_ogre_fishd12);
}

// ad/ad_mon_ogre.qc:396
void ad_ogre_fishd12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd12);
	// void() ad_ogre_fishd12=[ $paind12, ad_ogre_fishd13 ] {ad_monster_footstep(ad_FALSE);};
	self.state (92.0f, G->ad_ogre_fishd13);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_ogre.qc:397
void ad_ogre_fishd13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd13);
	// void() ad_ogre_fishd13=[ $paind13, ad_ogre_fishd14 ] {};
	game::self ().state (93.0f, G->ad_ogre_fishd14);
}

// ad/ad_mon_ogre.qc:398
void ad_ogre_fishd14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd14);
	// void() ad_ogre_fishd14=[ $paind14, ad_ogre_fishd15 ] {};
	game::self ().state (94.0f, G->ad_ogre_fishd15);
}

// ad/ad_mon_ogre.qc:399
void ad_ogre_fishd15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd15);
	// void() ad_ogre_fishd15=[ $paind15, ad_ogre_fishd16 ] {};
	game::self ().state (95.0f, G->ad_ogre_fishd16);
}

// ad/ad_mon_ogre.qc:400
void ad_ogre_fishd16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishd16);
	// void() ad_ogre_fishd16=[ $paind16, ad_ogre_run1 ] {
	self.state (96.0f, G->ad_ogre_run1);
	// self.flags = self.flags | ad_FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = ad_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_noradiusdmg = ad_FALSE;
	self.set (&qfields::ad_noradiusdmg, 0.0f);
	// self.use = ad_monster_use;
	self.set (&qfields::use, G->ad_monster_use);
	// self.ad_pain_flinch = 200;
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_timeout = 3;
	self.set (&qfields::ad_pain_timeout, 3.0f);
	// self.ad_th_stand = ad_ogre_stand1;
	self.set (&qfields::ad_th_stand, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	self.set (&qfields::ad_th_walk, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	self.set (&qfields::ad_th_run, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	self.set (&qfields::ad_th_melee, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	self.set (&qfields::ad_th_pain, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	self.set (&qfields::ad_th_die, G->ad_ogre_die);
	// };
}

// ad/ad_mon_ogre.qc:424
void ad_ogre_fishwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishwakeup);
	const Ent self = game::self ();
	// self.use = ad_SUB_Null; // Stop re-triggering
	self.set (&qfields::use, G->ad_SUB_Null);
	// ad_monster_sightsound(); // Classic wakeup sound
	qc::ad_monster_sightsound (self);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
	}
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// ad_trigger_strs(self.ad_target2, self);
		qc::ad_trigger_strs (self->ad_target2, G->self);
		// self.ad_target2 = "";
		self.set (&qfields::ad_target2, qstr::empty);
	}
	// setmodel(self, self.mdl);
	bi::setmodel (G->self, self->mdl);
	// self.frame = $paind6; // Has to be set after model change
	self.set (&qfields::frame, 86.0f);
	// setorigin(self, self.pos1);
	bi::setorigin (G->self, self->pos1);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// ad_ogre_fishd6();
	qc::ad_ogre_fishd6 ();
	// };
}

// ad/ad_mon_ogre.qc:458
void ad_monster_ogre_precache (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_precache);
	int t0;
	// self.mdl = "progs/mon_ogre.mdl";  // ID + Rogue Ogre
	self.set (&qfields::mdl, qstr::progs_mon_ogre_mdl);
	// self.ad_headmdl = "progs/h_ogre.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_ogre_mdl);
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl"; // Chainsaw
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_chainsaw_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl"; // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl"; // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl"; // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("ogre/ogdrag.wav");
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// precache_sound ("ogre/ogsawatk.wav");
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_NGRED);
		bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
		// precache_sound("ogre/nail_fire.wav");
		bi::precache_sound (qstr::ogre_nail_fire_wav);
		// if (self.ad_attack_count < 1) self.ad_attack_count = 5;
		if (self->ad_attack_count < 1.0f)
		{
			self.set (&qfields::ad_attack_count, 5.0f);
		}
		// if (self.ad_poisonous) {
	}
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// };
}

// ad/ad_mon_ogre.qc:514
void ad_monster_ogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre);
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
	if (qc::VR_HUM_Replace ((static_cast<int> (E (G->self)->spawnflags) & 2) != 0 ? armed::ogreFlak : armed::ogreAd) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapons (vr_agogre: vr_humrepl.cpp)
	}
	// ad_monster_ogre_precache();
	qc::ad_monster_ogre_precache (game::self ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (ad_CheckZeroVector(self.ad_idmins)) self.ad_idmins = ad_VEC_HULL2_MIN;
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_idmins) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	}
	// if (ad_CheckZeroVector(self.ad_idmaxs)) self.ad_idmaxs = ad_VEC_HULL2_MAX;
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_idmaxs) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	game::self ().set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain flinch
	game::self ().set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	game::self ().set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_no_zaware = ad_TRUE;    // Always NOT zware
	game::self ().set (&qfields::ad_no_zaware, G->TRUE_);
	// self.ad_attack_offset = '24 0 20';  // Run + Gun vector
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_deathstring = " was destroyed by an Ogre\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_destroyed_by_an_ogre_nl);
	// if (self.health < 1) self.health = ad_HP_MONOGRE;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.spawnflags & ad_MON_OGRE_GREEN) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_OGRE_GRNUPG;
		game::self ().set (&qfields::health, E (G->self)->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_ogre_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	game::self ().set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	game::self ().set (&qfields::ad_th_die, G->ad_ogre_die);
	// self.ad_th_wakeup = ad_ogre_wakeup1;
	game::self ().set (&qfields::ad_th_wakeup, G->ad_ogre_wakeup1);
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ammo_nails < 0) self.ammo_nails = 0;
		if (E (G->self)->ammo_nails < 0.0f)
		{
			game::self ().set (&qfields::ammo_nails, 0.0f);
			// else if (self.ammo_nails == 0) self.ammo_nails = 5;
		}
		else if (E (G->self)->ammo_nails == 0.0f)
		{
			game::self ().set (&qfields::ammo_nails, 5.0f);
		}
		// self.ad_th_missile = ad_ogre_nail1;
		game::self ().set (&qfields::ad_th_missile, G->ad_ogre_nail1);
		// else {
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	else
	{
		if (E (G->self)->ammo_rockets < 0.0f)
		{
			game::self ().set (&qfields::ammo_rockets, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
		}
		else if (E (G->self)->ammo_rockets == 0.0f)
		{
			game::self ().set (&qfields::ammo_rockets, 2.0f);
		}
		// self.ad_th_missile = ad_ogre_shoot1;
		game::self ().set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
		// self.ad_classtype = ad_CT_MONOGRE;  // Old style ogre
	}
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONOGRE);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_ogre.qc:581
void ad_monster_ogre_marksman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_marksman);
	// void() ad_monster_ogre_marksman = { ad_monster_ogre (); };
	qc::ad_monster_ogre ();
}

// ad/ad_mon_ogre.qc:585
void ad_monster_ogre_flak ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_flak);
	// self.spawnflags = self.spawnflags | ad_MON_OGRE_NAIL;
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	// ad_monster_ogre ();
	qc::ad_monster_ogre ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ogre_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand1 ();
	QCPP_DONEG ();
}
void ad_ogre_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand2 ();
	QCPP_DONEG ();
}
void ad_ogre_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand3 ();
	QCPP_DONEG ();
}
void ad_ogre_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand4 ();
	QCPP_DONEG ();
}
void ad_ogre_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand5 ();
	QCPP_DONEG ();
}
void ad_ogre_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand6 ();
	QCPP_DONEG ();
}
void ad_ogre_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand7 ();
	QCPP_DONEG ();
}
void ad_ogre_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand8 ();
	QCPP_DONEG ();
}
void ad_ogre_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_stand9 ();
	QCPP_DONEG ();
}
void ad_ogre_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk1 ();
	QCPP_DONEG ();
}
void ad_ogre_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk2 ();
	QCPP_DONEG ();
}
void ad_ogre_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk3 ();
	QCPP_DONEG ();
}
void ad_ogre_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk4 ();
	QCPP_DONEG ();
}
void ad_ogre_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk5 ();
	QCPP_DONEG ();
}
void ad_ogre_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk6 ();
	QCPP_DONEG ();
}
void ad_ogre_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk7 ();
	QCPP_DONEG ();
}
void ad_ogre_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk8 ();
	QCPP_DONEG ();
}
void ad_ogre_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk9 ();
	QCPP_DONEG ();
}
void ad_ogre_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk10 ();
	QCPP_DONEG ();
}
void ad_ogre_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk11 ();
	QCPP_DONEG ();
}
void ad_ogre_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk12 ();
	QCPP_DONEG ();
}
void ad_ogre_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk13 ();
	QCPP_DONEG ();
}
void ad_ogre_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk14 ();
	QCPP_DONEG ();
}
void ad_ogre_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk15 ();
	QCPP_DONEG ();
}
void ad_ogre_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_walk16 ();
	QCPP_DONEG ();
}
void ad_ogre_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run1 ();
	QCPP_DONEG ();
}
void ad_ogre_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run2 ();
	QCPP_DONEG ();
}
void ad_ogre_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run3 ();
	QCPP_DONEG ();
}
void ad_ogre_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run4 ();
	QCPP_DONEG ();
}
void ad_ogre_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run5 ();
	QCPP_DONEG ();
}
void ad_ogre_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run6 ();
	QCPP_DONEG ();
}
void ad_ogre_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run7 ();
	QCPP_DONEG ();
}
void ad_ogre_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_run8 ();
	QCPP_DONEG ();
}
void ad_chainsaw ()
{
	float* const qg = qcvm->globals;
	qc::ad_chainsaw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ogre_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing1 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing2 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing3 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing5 ();
	QCPP_DONEG ();
}
void ad_ogre_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing6 ();
	QCPP_DONEG ();
}
void ad_ogre_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing7 ();
	QCPP_DONEG ();
}
void ad_ogre_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing8 ();
	QCPP_DONEG ();
}
void ad_ogre_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing9 ();
	QCPP_DONEG ();
}
void ad_ogre_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing10 ();
	QCPP_DONEG ();
}
void ad_ogre_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing11 ();
	QCPP_DONEG ();
}
void ad_ogre_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing12 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing13 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_swing14 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash6 ();
	QCPP_DONEG ();
}
void ad_ogre_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash7 ();
	QCPP_DONEG ();
}
void ad_ogre_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash8 ();
	QCPP_DONEG ();
}
void ad_ogre_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash9 ();
	QCPP_DONEG ();
}
void ad_ogre_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash10 ();
	QCPP_DONEG ();
}
void ad_ogre_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash11 ();
	QCPP_DONEG ();
}
void ad_ogre_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash12 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash13 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_melee (game::self ());
	QCPP_DONEG ();
}
void ad_OgreFireNails ()
{
	float* const qg = qcvm->globals;
	qc::ad_OgreFireNails (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_shoot1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot1 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_shoot2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot2 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_shoot3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot3 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_shoot4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_shoot5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot5 ();
	QCPP_DONEG ();
}
void ad_ogre_shoot6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot6 ();
	QCPP_DONEG ();
}
void ad_ogre_shoot7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_shoot7 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail1 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail2 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_nail3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail3 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_nail4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_nail5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail5 ();
	QCPP_DONEG ();
}
void ad_ogre_nail6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail6 ();
	QCPP_DONEG ();
}
void ad_ogre_nail7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_nail7 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain1 ();
	QCPP_DONEG ();
}
void ad_ogre_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain2 ();
	QCPP_DONEG ();
}
void ad_ogre_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain3 ();
	QCPP_DONEG ();
}
void ad_ogre_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain4 ();
	QCPP_DONEG ();
}
void ad_ogre_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain5 ();
	QCPP_DONEG ();
}
void ad_ogre_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painb1 ();
	QCPP_DONEG ();
}
void ad_ogre_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painb2 ();
	QCPP_DONEG ();
}
void ad_ogre_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painb3 ();
	QCPP_DONEG ();
}
void ad_ogre_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc1 ();
	QCPP_DONEG ();
}
void ad_ogre_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc2 ();
	QCPP_DONEG ();
}
void ad_ogre_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc3 ();
	QCPP_DONEG ();
}
void ad_ogre_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc4 ();
	QCPP_DONEG ();
}
void ad_ogre_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc5 ();
	QCPP_DONEG ();
}
void ad_ogre_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_painc6 ();
	QCPP_DONEG ();
}
void ad_ogre_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind1 ();
	QCPP_DONEG ();
}
void ad_ogre_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind2 ();
	QCPP_DONEG ();
}
void ad_ogre_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind3 ();
	QCPP_DONEG ();
}
void ad_ogre_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind5 ();
	QCPP_DONEG ();
}
void ad_ogre_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind6 ();
	QCPP_DONEG ();
}
void ad_ogre_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind7 ();
	QCPP_DONEG ();
}
void ad_ogre_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind8 ();
	QCPP_DONEG ();
}
void ad_ogre_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind9 ();
	QCPP_DONEG ();
}
void ad_ogre_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind10 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind11 ();
	QCPP_DONEG ();
}
void ad_ogre_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind12 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind13 ();
	QCPP_DONEG ();
}
void ad_ogre_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind14 ();
	QCPP_DONEG ();
}
void ad_ogre_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind15 ();
	QCPP_DONEG ();
}
void ad_ogre_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paind16 ();
	QCPP_DONEG ();
}
void ad_ogre_paine1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine1 ();
	QCPP_DONEG ();
}
void ad_ogre_paine2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine2 ();
	QCPP_DONEG ();
}
void ad_ogre_paine3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine3 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_paine4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine4 ();
	QCPP_DONEG ();
}
void ad_ogre_paine5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine5 ();
	QCPP_DONEG ();
}
void ad_ogre_paine6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine6 ();
	QCPP_DONEG ();
}
void ad_ogre_paine7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine7 ();
	QCPP_DONEG ();
}
void ad_ogre_paine8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine8 ();
	QCPP_DONEG ();
}
void ad_ogre_paine9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine9 ();
	QCPP_DONEG ();
}
void ad_ogre_paine10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine10 ();
	QCPP_DONEG ();
}
void ad_ogre_paine11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine11 ();
	QCPP_DONEG ();
}
void ad_ogre_paine12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine12 ();
	QCPP_DONEG ();
}
void ad_ogre_paine13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine13 ();
	QCPP_DONEG ();
}
void ad_ogre_paine14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine14 ();
	QCPP_DONEG ();
}
void ad_ogre_paine15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_paine15 ();
	QCPP_DONEG ();
}
void ad_ogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_ogre_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die1 ();
	QCPP_DONEG ();
}
void ad_ogre_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die2 ();
	QCPP_DONEG ();
}
void ad_ogre_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die3 ();
	QCPP_DONEG ();
}
void ad_ogre_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die4 ();
	QCPP_DONEG ();
}
void ad_ogre_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die5 ();
	QCPP_DONEG ();
}
void ad_ogre_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die6 ();
	QCPP_DONEG ();
}
void ad_ogre_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die7 ();
	QCPP_DONEG ();
}
void ad_ogre_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die8 ();
	QCPP_DONEG ();
}
void ad_ogre_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die9 ();
	QCPP_DONEG ();
}
void ad_ogre_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die10 ();
	QCPP_DONEG ();
}
void ad_ogre_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die11 ();
	QCPP_DONEG ();
}
void ad_ogre_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die12 ();
	QCPP_DONEG ();
}
void ad_ogre_die13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die13 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_die14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die14 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie1 ();
	QCPP_DONEG ();
}
void ad_ogre_bdie2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie2 ();
	QCPP_DONEG ();
}
void ad_ogre_bdie3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie3 ();
	QCPP_DONEG ();
}
void ad_ogre_bdie4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie4 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie5 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie6 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie7 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie8 ();
	QCPP_DONEG ();
}
void ad_ogre_bdie9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie9 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_bdie10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_bdie10 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup1 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_wakeup2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup2 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup3 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup4 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup5 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup6 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup7 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup8 ();
	QCPP_DONEG ();
}
void ad_ogre_wakeup9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_wakeup9 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd6 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd7 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd8 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd9 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd10 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_fishd11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd11 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd12 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_fishd13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd13 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd14 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd15 ();
	QCPP_DONEG ();
}
void ad_ogre_fishd16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishd16 (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_fishwakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishwakeup ();
	QCPP_DONEG ();
}
void ad_monster_ogre_precache ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_precache (game::self ());
	QCPP_DONEG ();
}
void ad_monster_ogre ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre ();
	QCPP_DONEG ();
}
void ad_monster_ogre_marksman ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_marksman ();
	QCPP_DONEG ();
}
void ad_monster_ogre_flak ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_flak ();
	QCPP_DONEG ();
}
} // namespace qct
