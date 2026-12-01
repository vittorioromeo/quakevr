// ad_mon_knight.cpp -- the game code of QuakeC's ad/ad_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_knight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_knight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_knight_idlea1 = 11888;
constexpr int ad_knight_idlea2 = 11889;
constexpr int ad_knight_idlea3 = 11890;
constexpr int ad_knight_idlea4 = 11891;
constexpr int ad_knight_idlea5 = 11892;
constexpr int ad_knight_idlea6 = 11893;
constexpr int ad_knight_idlea7 = 11894;
constexpr int ad_knight_idlea8 = 11895;
constexpr int ad_knight_idlea9 = 11896;
constexpr int ad_knight_idlea10 = 11897;
constexpr int ad_knight_idlea11 = 11898;
constexpr int ad_knight_idlea12 = 11899;
constexpr int ad_knight_idlea13 = 11900;
constexpr int ad_knight_idlea14 = 11901;
constexpr int ad_knight_idlea15 = 11902;
constexpr int ad_knight_idlea16 = 11903;
constexpr int ad_knight_idleb1 = 11904;
constexpr int ad_knight_idleb2 = 11905;
constexpr int ad_knight_idleb3 = 11906;
constexpr int ad_knight_idleb4 = 11907;
constexpr int ad_knight_idleb5 = 11908;
constexpr int ad_knight_idleb6 = 11909;
constexpr int ad_knight_idleb7 = 11910;
constexpr int ad_knight_idleb8 = 11911;
constexpr int ad_knight_idleb9 = 11912;
constexpr int ad_knight_idleb10 = 11913;
constexpr int ad_knight_idleb11 = 11914;
constexpr int ad_knight_idleb12 = 11915;
constexpr int ad_knight_idleb13 = 11916;
constexpr int ad_knight_idleb14 = 11917;
constexpr int ad_knight_kneelup1 = 11918;
constexpr int ad_knight_kneelup2 = 11919;
constexpr int ad_knight_kneelup3 = 11920;
constexpr int ad_knight_kneelup4 = 11921;
constexpr int ad_knight_kneelup5 = 11922;
constexpr int ad_knight_kneelup6 = 11923;
constexpr int ad_knight_kneelup7 = 11924;
constexpr int ad_knight_kneelup8 = 11925;
constexpr int ad_knight_kneelup9 = 11926;
constexpr int ad_knight_kneelup10 = 11927;
constexpr int ad_knight_kneelup11 = 11928;
constexpr int ad_knight_runup1 = 11929;
constexpr int ad_knight_runup2 = 11930;
constexpr int ad_knight_runup3 = 11931;
constexpr int ad_knight_runup4 = 11932;
constexpr int ad_knight_runup5 = 11933;
constexpr int ad_knight_runup6 = 11934;
constexpr int ad_knight_runup7 = 11935;
constexpr int ad_knight_runup8 = 11936;
constexpr int ad_knight_kneel1 = 11937;
constexpr int ad_knight_kneel2 = 11938;
constexpr int ad_knight_kneel3 = 11939;
constexpr int ad_knight_kneel4 = 11940;
constexpr int ad_knight_kneel5 = 11941;
constexpr int ad_knight_kneel6 = 11942;
constexpr int ad_knight_kneeldn1 = 11943;
constexpr int ad_knight_kneeldn2 = 11944;
constexpr int ad_knight_kneeldn3 = 11945;
constexpr int ad_knight_kneeldn4 = 11946;
constexpr int ad_knight_kneeldn5 = 11947;
constexpr int ad_knight_kneeldn6 = 11948;
constexpr int ad_knight_kneeldn7 = 11949;
constexpr int ad_knight_kneeldn8 = 11950;
constexpr int ad_knight_kneeldn9 = 11951;
constexpr int ad_knight_attn1 = 11952;
constexpr int ad_knight_attn2 = 11953;
constexpr int ad_knight_attn3 = 11954;
constexpr int ad_knight_attn4 = 11955;
constexpr int ad_knight_stand1 = 11956;
constexpr int ad_knight_stand2 = 11957;
constexpr int ad_knight_stand3 = 11958;
constexpr int ad_knight_stand4 = 11959;
constexpr int ad_knight_stand5 = 11960;
constexpr int ad_knight_stand6 = 11961;
constexpr int ad_knight_stand7 = 11962;
constexpr int ad_knight_stand8 = 11963;
constexpr int ad_knight_stand9 = 11964;
constexpr int ad_knight_walk1 = 11965;
constexpr int ad_knight_walk2 = 11966;
constexpr int ad_knight_walk3 = 11967;
constexpr int ad_knight_walk4 = 11968;
constexpr int ad_knight_walk5 = 11969;
constexpr int ad_knight_walk6 = 11970;
constexpr int ad_knight_walk7 = 11971;
constexpr int ad_knight_walk8 = 11972;
constexpr int ad_knight_walk9 = 11973;
constexpr int ad_knight_walk10 = 11974;
constexpr int ad_knight_walk11 = 11975;
constexpr int ad_knight_walk12 = 11976;
constexpr int ad_knight_walk13 = 11977;
constexpr int ad_knight_walk14 = 11978;
constexpr int ad_knight_run1 = 11979;
constexpr int ad_knight_run2 = 11980;
constexpr int ad_knight_run3 = 11981;
constexpr int ad_knight_run4 = 11982;
constexpr int ad_knight_run5 = 11983;
constexpr int ad_knight_run6 = 11984;
constexpr int ad_knight_run7 = 11985;
constexpr int ad_knight_run8 = 11986;
constexpr int ad_knight_runatk1 = 11987;
constexpr int ad_knight_runatk2 = 11988;
constexpr int ad_knight_runatk3 = 11989;
constexpr int ad_knight_runatk4 = 11990;
constexpr int ad_knight_runatk5 = 11991;
constexpr int ad_knight_runatk6 = 11992;
constexpr int ad_knight_runatk7 = 11993;
constexpr int ad_knight_runatk8 = 11994;
constexpr int ad_knight_runatk9 = 11995;
constexpr int ad_knight_runatk10 = 11996;
constexpr int ad_knight_runatk11 = 11997;
constexpr int ad_knight_atk1 = 11998;
constexpr int ad_knight_atk2 = 11999;
constexpr int ad_knight_atk3 = 12000;
constexpr int ad_knight_atk4 = 12001;
constexpr int ad_knight_atk5 = 12002;
constexpr int ad_knight_atk6 = 12003;
constexpr int ad_knight_atk7 = 12004;
constexpr int ad_knight_atk8 = 12005;
constexpr int ad_knight_atk9 = 12006;
constexpr int ad_knight_atk10 = 12007;
constexpr int ad_knight_melee = 12008;
constexpr int ad_knight_pain1 = 12009;
constexpr int ad_knight_pain2 = 12010;
constexpr int ad_knight_pain3 = 12011;
constexpr int ad_knight_painb1 = 12012;
constexpr int ad_knight_painb2 = 12013;
constexpr int ad_knight_painb3 = 12014;
constexpr int ad_knight_painb4 = 12015;
constexpr int ad_knight_painb5 = 12016;
constexpr int ad_knight_painb6 = 12017;
constexpr int ad_knight_painb7 = 12018;
constexpr int ad_knight_painb8 = 12019;
constexpr int ad_knight_painb9 = 12020;
constexpr int ad_knight_painb10 = 12021;
constexpr int ad_knight_painb11 = 12022;
constexpr int ad_knight_pain = 12023;
constexpr int ad_knight_die1 = 12024;
constexpr int ad_knight_die2 = 12025;
constexpr int ad_knight_die3 = 12026;
constexpr int ad_knight_die4 = 12027;
constexpr int ad_knight_die5 = 12028;
constexpr int ad_knight_die6 = 12029;
constexpr int ad_knight_die7 = 12030;
constexpr int ad_knight_die8 = 12031;
constexpr int ad_knight_die9 = 12032;
constexpr int ad_knight_die10 = 12033;
constexpr int ad_knight_dieb1 = 12034;
constexpr int ad_knight_dieb2 = 12035;
constexpr int ad_knight_dieb3 = 12036;
constexpr int ad_knight_dieb4 = 12037;
constexpr int ad_knight_dieb5 = 12038;
constexpr int ad_knight_dieb6 = 12039;
constexpr int ad_knight_dieb7 = 12040;
constexpr int ad_knight_dieb8 = 12041;
constexpr int ad_knight_dieb9 = 12042;
constexpr int ad_knight_dieb10 = 12043;
constexpr int ad_knight_dieb11 = 12044;
constexpr int ad_knight_die = 12045;
constexpr int ad_knight_sword_sound = 12046;
constexpr int ad_knight_aistates = 12047;
constexpr int ad_knight_wakeup = 12048;
constexpr int ad_knight_statue = 12049;
constexpr int ad_monster_knight = 12050;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_mon_knight_mdl {68573}; // "progs/mon_knight.mdl"
constexpr game::StrImm progs_w_knightsword_mdl {68737}; // "progs/w_knightsword.mdl"
constexpr game::StrImm statue_comidle_wav {68721}; // "statue/comidle.wav"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_hurt_wav {68723}; // "statue/hurt.wav"
constexpr game::StrImm statue_idle1_wav {68719}; // "statue/idle1.wav"
constexpr game::StrImm statue_idle2_wav {68720}; // "statue/idle2.wav"
constexpr game::StrImm statue_sight_wav {68722}; // "statue/sight.wav"
constexpr game::StrImm was_slashed_by_a_knight_nl {56600}; // " was slashed by a Knight\n"
constexpr game::StrImm was_smashed_by_a_stone_knight {68738}; // " was smashed by a Stone Knight\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_knight.qc:84
void ad_knight_idlea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea1);
	// void() ad_knight_idlea1 =[ $idlea1, ad_knight_idlea2 ] {
	game::self ().state (87.0f, G->ad_knight_idlea2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_LOOKLEFT; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:87
void ad_knight_idlea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea2);
	// void() ad_knight_idlea2 =[ $idlea2, ad_knight_idlea3 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_knight_idlea3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:88
void ad_knight_idlea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea3);
	// void() ad_knight_idlea3 =[ $idlea3, ad_knight_idlea4 ] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_knight_idlea4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:89
void ad_knight_idlea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea4);
	// void() ad_knight_idlea4 =[ $idlea4, ad_knight_idlea5 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_knight_idlea5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:90
void ad_knight_idlea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea5);
	// void() ad_knight_idlea5 =[ $idlea5, ad_knight_idlea6 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_knight_idlea6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:91
void ad_knight_idlea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea6);
	// void() ad_knight_idlea6 =[ $idlea6, ad_knight_idlea7 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_knight_idlea7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:92
void ad_knight_idlea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea7);
	// void() ad_knight_idlea7 =[ $idlea7, ad_knight_idlea8 ] {ad_ai_stand();};
	game::self ().state (93.0f, G->ad_knight_idlea8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:93
void ad_knight_idlea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea8);
	// void() ad_knight_idlea8 =[ $idlea8, ad_knight_idlea9 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_knight_idlea9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:94
void ad_knight_idlea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea9);
	// void() ad_knight_idlea9 =[ $idlea9, ad_knight_idlea10 ] {ad_ai_stand();};
	game::self ().state (95.0f, G->ad_knight_idlea10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:95
void ad_knight_idlea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea10);
	// void() ad_knight_idlea10 =[ $idlea10, ad_knight_idlea11 ] {ad_ai_stand();};
	game::self ().state (96.0f, G->ad_knight_idlea11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:96
void ad_knight_idlea11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea11);
	// void() ad_knight_idlea11 =[ $idlea11, ad_knight_idlea12 ] {ad_ai_stand();};
	game::self ().state (97.0f, G->ad_knight_idlea12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:97
void ad_knight_idlea12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea12);
	// void() ad_knight_idlea12 =[ $idlea12, ad_knight_idlea13 ] {ad_ai_stand();};
	game::self ().state (98.0f, G->ad_knight_idlea13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:98
void ad_knight_idlea13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea13);
	// void() ad_knight_idlea13 =[ $idlea13, ad_knight_idlea14 ] {ad_ai_stand();};
	game::self ().state (99.0f, G->ad_knight_idlea14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:99
void ad_knight_idlea14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea14);
	// void() ad_knight_idlea14 =[ $idlea14, ad_knight_idlea15 ] {ad_ai_stand();};
	game::self ().state (100.0f, G->ad_knight_idlea15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:100
void ad_knight_idlea15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea15);
	// void() ad_knight_idlea15 =[ $idlea15, ad_knight_idlea16 ] {ad_ai_stand();};
	game::self ().state (101.0f, G->ad_knight_idlea16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:101
void ad_knight_idlea16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idlea16);
	// void() ad_knight_idlea16 =[ $idlea16, ad_knight_stand1 ] {ad_ai_stand();};
	game::self ().state (102.0f, G->ad_knight_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:105
void ad_knight_idleb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb1);
	// void() ad_knight_idleb1 =[ $idleb1, ad_knight_idleb2 ] {
	game::self ().state (103.0f, G->ad_knight_idleb2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_LOOKRIGHT; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:108
void ad_knight_idleb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb2);
	// void() ad_knight_idleb2 =[ $idleb2, ad_knight_idleb3 ] {ad_ai_stand();};
	game::self ().state (104.0f, G->ad_knight_idleb3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:109
void ad_knight_idleb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb3);
	// void() ad_knight_idleb3 =[ $idleb3, ad_knight_idleb4 ] {ad_ai_stand();};
	game::self ().state (105.0f, G->ad_knight_idleb4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:110
void ad_knight_idleb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb4);
	// void() ad_knight_idleb4 =[ $idleb4, ad_knight_idleb5 ] {ad_ai_stand();};
	game::self ().state (106.0f, G->ad_knight_idleb5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:111
void ad_knight_idleb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb5);
	// void() ad_knight_idleb5 =[ $idleb5, ad_knight_idleb6 ] {ad_ai_stand();};
	game::self ().state (107.0f, G->ad_knight_idleb6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:112
void ad_knight_idleb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb6);
	// void() ad_knight_idleb6 =[ $idleb6, ad_knight_idleb7 ] {ad_ai_stand();};
	game::self ().state (108.0f, G->ad_knight_idleb7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:113
void ad_knight_idleb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb7);
	// void() ad_knight_idleb7 =[ $idleb7, ad_knight_idleb8 ] {ad_ai_stand();};
	game::self ().state (109.0f, G->ad_knight_idleb8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:114
void ad_knight_idleb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb8);
	// void() ad_knight_idleb8 =[ $idleb8, ad_knight_idleb9 ] {ad_ai_stand();};
	game::self ().state (110.0f, G->ad_knight_idleb9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:115
void ad_knight_idleb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb9);
	// void() ad_knight_idleb9 =[ $idleb9, ad_knight_idleb10 ] {ad_ai_stand();};
	game::self ().state (111.0f, G->ad_knight_idleb10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:116
void ad_knight_idleb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb10);
	// void() ad_knight_idleb10 =[ $idleb10, ad_knight_idleb11 ] {ad_ai_stand();};
	game::self ().state (112.0f, G->ad_knight_idleb11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:117
void ad_knight_idleb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb11);
	// void() ad_knight_idleb11 =[ $idleb11, ad_knight_idleb12 ] {ad_ai_stand();};
	game::self ().state (113.0f, G->ad_knight_idleb12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:118
void ad_knight_idleb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb12);
	// void() ad_knight_idleb12 =[ $idleb12, ad_knight_idleb13 ] {ad_ai_stand();};
	game::self ().state (114.0f, G->ad_knight_idleb13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:119
void ad_knight_idleb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb13);
	// void() ad_knight_idleb13 =[ $idleb13, ad_knight_idleb14 ] {ad_ai_stand();};
	game::self ().state (115.0f, G->ad_knight_idleb14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:120
void ad_knight_idleb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_idleb14);
	// void() ad_knight_idleb14 =[ $idleb14, ad_knight_stand1 ] {ad_ai_stand();};
	game::self ().state (116.0f, G->ad_knight_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:124
void ad_knight_kneelup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup1);
	// void() ad_knight_kneelup1 =[ $kneelup1, ad_knight_kneelup2 ] {
	game::self ().state (144.0f, G->ad_knight_kneelup2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_STANDING; ad_ai_stand(); ad_monster_idle_sound();};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
}

// ad/ad_mon_knight.qc:127
void ad_knight_kneelup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup2);
	// void() ad_knight_kneelup2 =[ $kneelup2, ad_knight_kneelup3 ] {ad_ai_stand();};
	game::self ().state (145.0f, G->ad_knight_kneelup3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:128
void ad_knight_kneelup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup3);
	// void() ad_knight_kneelup3 =[ $kneelup3, ad_knight_kneelup4 ] {ad_ai_stand();};
	game::self ().state (146.0f, G->ad_knight_kneelup4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:129
void ad_knight_kneelup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup4);
	// void() ad_knight_kneelup4 =[ $kneelup4, ad_knight_kneelup5 ] {ad_ai_stand();};
	game::self ().state (147.0f, G->ad_knight_kneelup5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:130
void ad_knight_kneelup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup5);
	// void() ad_knight_kneelup5 =[ $kneelup5, ad_knight_kneelup6 ] {ad_ai_stand();};
	game::self ().state (148.0f, G->ad_knight_kneelup6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:131
void ad_knight_kneelup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup6);
	// void() ad_knight_kneelup6 =[ $kneelup6, ad_knight_kneelup7 ] {ad_ai_stand();};
	game::self ().state (149.0f, G->ad_knight_kneelup7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:132
void ad_knight_kneelup7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup7);
	// void() ad_knight_kneelup7 =[ $kneelup7, ad_knight_kneelup8 ] {ad_ai_stand();};
	game::self ().state (150.0f, G->ad_knight_kneelup8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:133
void ad_knight_kneelup8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup8);
	// void() ad_knight_kneelup8 =[ $kneelup8, ad_knight_kneelup9 ] {ad_ai_stand();};
	game::self ().state (151.0f, G->ad_knight_kneelup9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:134
void ad_knight_kneelup9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup9);
	// void() ad_knight_kneelup9 =[ $kneelup9, ad_knight_kneelup10] {ad_ai_stand();};
	game::self ().state (152.0f, G->ad_knight_kneelup10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:135
void ad_knight_kneelup10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup10);
	// void() ad_knight_kneelup10=[ $kneelup10, ad_knight_kneelup11] {ad_ai_stand();};
	game::self ().state (153.0f, G->ad_knight_kneelup11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:136
void ad_knight_kneelup11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneelup11);
	// void() ad_knight_kneelup11=[ $kneelup11, ad_knight_stand1 ] {ad_ai_stand();};
	game::self ().state (154.0f, G->ad_knight_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:141
void ad_knight_runup1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup1);
	// void() ad_knight_runup1 =[ $kneelrun1, ad_knight_runup2 ] {
	self.state (155.0f, G->ad_knight_runup2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	self.set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_STANDING; ad_monster_idle_sound();};
	self.set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_knight.qc:144
void ad_knight_runup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup2);
	// void() ad_knight_runup2 =[ $kneelrun2, ad_knight_runup3 ] {};
	game::self ().state (156.0f, G->ad_knight_runup3);
}

// ad/ad_mon_knight.qc:145
void ad_knight_runup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup3);
	// void() ad_knight_runup3 =[ $kneelrun3, ad_knight_runup4 ] {};
	game::self ().state (157.0f, G->ad_knight_runup4);
}

// ad/ad_mon_knight.qc:146
void ad_knight_runup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup4);
	// void() ad_knight_runup4 =[ $kneelrun4, ad_knight_runup5 ] {};
	game::self ().state (158.0f, G->ad_knight_runup5);
}

// ad/ad_mon_knight.qc:147
void ad_knight_runup5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup5);
	// void() ad_knight_runup5 =[ $kneelrun5, ad_knight_runup6 ] {ad_ai_face();};
	self.state (159.0f, G->ad_knight_runup6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_knight.qc:148
void ad_knight_runup6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup6);
	// void() ad_knight_runup6 =[ $kneelrun6, ad_knight_runup7 ] {ad_ai_face();};
	self.state (160.0f, G->ad_knight_runup7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_knight.qc:149
void ad_knight_runup7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup7);
	// void() ad_knight_runup7 =[ $kneelrun7, ad_knight_runup8 ] {ad_ai_face();};
	self.state (161.0f, G->ad_knight_runup8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_knight.qc:150
void ad_knight_runup8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runup8);
	// void() ad_knight_runup8 =[ $kneelrun8, ad_knight_run1 ] {ad_ai_run(0);};
	game::self ().state (162.0f, G->ad_knight_run1);
	qc::ad_ai_run (0.0f);
}

// ad/ad_mon_knight.qc:154
void ad_knight_kneel1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel1);
	// void() ad_knight_kneel1 =[ $kneel1, ad_knight_kneel2 ] {
	game::self ().state (138.0f, G->ad_knight_kneel2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_KNEELING; ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:157
void ad_knight_kneel2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel2);
	// void() ad_knight_kneel2 =[ $kneel2, ad_knight_kneel3 ] {ad_ai_stand();};
	game::self ().state (139.0f, G->ad_knight_kneel3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:158
void ad_knight_kneel3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel3);
	// void() ad_knight_kneel3 =[ $kneel3, ad_knight_kneel4 ] {ad_ai_stand();};
	game::self ().state (140.0f, G->ad_knight_kneel4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:159
void ad_knight_kneel4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel4);
	// void() ad_knight_kneel4 =[ $kneel4, ad_knight_kneel5 ] {ad_ai_stand();};
	game::self ().state (141.0f, G->ad_knight_kneel5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:160
void ad_knight_kneel5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel5);
	// void() ad_knight_kneel5 =[ $kneel5, ad_knight_kneel6 ] {ad_ai_stand();};
	game::self ().state (142.0f, G->ad_knight_kneel6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:161
void ad_knight_kneel6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneel6);
	// void() ad_knight_kneel6 =[ $kneel6, ad_knight_kneel1 ] {ad_ai_stand();};
	game::self ().state (143.0f, G->ad_knight_kneel1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:165
void ad_knight_kneeldn1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn1);
	// void() ad_knight_kneeldn1 =[ $kneeldn1, ad_knight_kneeldn2 ] {
	game::self ().state (129.0f, G->ad_knight_kneeldn2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_KNEELING; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:168
void ad_knight_kneeldn2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn2);
	// void() ad_knight_kneeldn2 =[ $kneeldn2, ad_knight_kneeldn3 ] {ad_ai_stand();};
	game::self ().state (130.0f, G->ad_knight_kneeldn3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:169
void ad_knight_kneeldn3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn3);
	// void() ad_knight_kneeldn3 =[ $kneeldn3, ad_knight_kneeldn4 ] {ad_ai_stand();};
	game::self ().state (131.0f, G->ad_knight_kneeldn4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:170
void ad_knight_kneeldn4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn4);
	// void() ad_knight_kneeldn4 =[ $kneeldn4, ad_knight_kneeldn5 ] {ad_ai_stand();};
	game::self ().state (132.0f, G->ad_knight_kneeldn5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:171
void ad_knight_kneeldn5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn5);
	// void() ad_knight_kneeldn5 =[ $kneeldn5, ad_knight_kneeldn6 ] {ad_ai_stand();};
	game::self ().state (133.0f, G->ad_knight_kneeldn6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:172
void ad_knight_kneeldn6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn6);
	// void() ad_knight_kneeldn6 =[ $kneeldn6, ad_knight_kneeldn7 ] {ad_ai_stand();};
	game::self ().state (134.0f, G->ad_knight_kneeldn7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:173
void ad_knight_kneeldn7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn7);
	// void() ad_knight_kneeldn7 =[ $kneeldn7, ad_knight_kneeldn8 ] {ad_ai_stand();};
	game::self ().state (135.0f, G->ad_knight_kneeldn8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:174
void ad_knight_kneeldn8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn8);
	// void() ad_knight_kneeldn8 =[ $kneeldn8, ad_knight_kneeldn9 ] {ad_ai_stand();};
	game::self ().state (136.0f, G->ad_knight_kneeldn9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:175
void ad_knight_kneeldn9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_kneeldn9);
	// void() ad_knight_kneeldn9 =[ $kneeldn9, ad_knight_kneel1 ] {ad_ai_stand();};
	game::self ().state (137.0f, G->ad_knight_kneel1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:179
void ad_knight_attn1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_attn1);
	// void() ad_knight_attn1 =[ $attn1,  ad_knight_attn2 ] {
	game::self ().state (121.0f, G->ad_knight_attn2);
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_ATTENTION; ad_ai_stand(); ad_monster_idle_sound();};
	game::self ().set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
}

// ad/ad_mon_knight.qc:182
void ad_knight_attn2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_attn2);
	// void() ad_knight_attn2 =[ $attn2,  ad_knight_attn3 ] {ad_ai_stand();};
	game::self ().state (122.0f, G->ad_knight_attn3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:183
void ad_knight_attn3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_attn3);
	// void() ad_knight_attn3 =[ $attn3,  ad_knight_attn4 ] {ad_ai_stand();};
	game::self ().state (123.0f, G->ad_knight_attn4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:184
void ad_knight_attn4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_attn4);
	// void() ad_knight_attn4 =[ $attn4,  ad_knight_attn1 ] {ad_ai_stand();};
	game::self ().state (124.0f, G->ad_knight_attn1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:187
void ad_knight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand1);
	// void() ad_knight_stand1 =[ $stand1, ad_knight_stand2 ] {
	game::self ().state (0.0f, G->ad_knight_stand2);
	// if (self.ad_startingpose == ad_KNIGHT_KNEELING) ad_knight_kneel1();
	if (E (G->self)->ad_startingpose == G->AID_LAVA_NAILS_)
	{
		qc::ad_knight_kneel1 ();
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_ATTENTION) ad_knight_attn1();
	if (E (G->self)->ad_startingpose == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		qc::ad_knight_attn1 ();
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_LOOKLEFT) ad_knight_idlea1();
	if (E (G->self)->ad_startingpose == G->VR_ATT_DAGGER_)
	{
		qc::ad_knight_idlea1 ();
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_LOOKRIGHT) ad_knight_idleb1();
	if (E (G->self)->ad_startingpose == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_knight_idleb1 ();
		// };
		return;
	}
	// self.ad_startingpose = self.ad_idlebusy = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// ad_ai_stand(); ad_monster_idle_sound();
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
	// };
}

// ad/ad_mon_knight.qc:198
void ad_knight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand2);
	// void() ad_knight_stand2 =[ $stand2, ad_knight_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_knight_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:199
void ad_knight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand3);
	// void() ad_knight_stand3 =[ $stand3, ad_knight_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_knight_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:200
void ad_knight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand4);
	// void() ad_knight_stand4 =[ $stand4, ad_knight_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_knight_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:201
void ad_knight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand5);
	// void() ad_knight_stand5 =[ $stand5, ad_knight_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_knight_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:202
void ad_knight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand6);
	// void() ad_knight_stand6 =[ $stand6, ad_knight_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_knight_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:203
void ad_knight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand7);
	// void() ad_knight_stand7 =[ $stand7, ad_knight_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_knight_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:204
void ad_knight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand8);
	// void() ad_knight_stand8 =[ $stand8, ad_knight_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_knight_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:205
void ad_knight_stand9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_stand9);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_knight_stand9 =[ $stand9, ad_knight_stand1 ] {
	game::self ().state (8.0f, G->ad_knight_stand1);
	// self.ad_idlebusy = ad_KNIGHT_STANDING;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time) {
	F (OFS_RETURN) = qbi::random ();
	t0 = QI (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = self->ad_weaponswitch < G->time;
	}
	if (QF (t0) && t1)
	{
		// self.ad_weaponswitch = time + 1 + random()*3;
		t0 = QI (G->time + 1.0f);
		t1 = qbi::random () * 3.0f;
		t0 = QI (QF (t0) + t1);
		self.set (&qfields::ad_weaponswitch, QF (t0));
		// self.ad_idlebusy = ad_TRUE;
		self.set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// if (self.lefty == 1) self.think = ad_knight_idlea1; // Look left
		if (self->lefty == 1.0f)
		{
			self.set (&qfields::think, G->ad_knight_idlea1);
			// };
			return;
		}
		// else self.think = ad_knight_idleb1;     // Look right
		self.set (&qfields::think, G->ad_knight_idleb1);
	}
	// };
}

// ad/ad_mon_knight.qc:220
void ad_knight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk1);
	// void() ad_knight_walk1 =[ $walk1,  ad_knight_walk2 ] {
	game::self ().state (52.0f, G->ad_knight_walk2);
	// ad_monster_footstep(ad_FALSE); ad_monster_idle_sound(); ad_ai_walk(3);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:222
void ad_knight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk2);
	// void() ad_knight_walk2 =[ $walk2,  ad_knight_walk3 ] {ad_ai_walk(2);};
	game::self ().state (53.0f, G->ad_knight_walk3);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_knight.qc:223
void ad_knight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk3);
	// void() ad_knight_walk3 =[ $walk3,  ad_knight_walk4 ] {ad_ai_walk(3);};
	game::self ().state (54.0f, G->ad_knight_walk4);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:224
void ad_knight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk4);
	// void() ad_knight_walk4 =[ $walk4,  ad_knight_walk5 ] {ad_ai_walk(4);};
	game::self ().state (55.0f, G->ad_knight_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_knight.qc:225
void ad_knight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk5);
	// void() ad_knight_walk5 =[ $walk5,  ad_knight_walk6 ] {ad_ai_walk(3);};
	game::self ().state (56.0f, G->ad_knight_walk6);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:226
void ad_knight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk6);
	// void() ad_knight_walk6 =[ $walk6,  ad_knight_walk7 ] {ad_ai_walk(3);};
	game::self ().state (57.0f, G->ad_knight_walk7);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:227
void ad_knight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk7);
	// void() ad_knight_walk7 =[ $walk7,  ad_knight_walk8 ] {ad_ai_walk(3);};
	game::self ().state (58.0f, G->ad_knight_walk8);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:228
void ad_knight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk8);
	// void() ad_knight_walk8 =[ $walk8,  ad_knight_walk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (59.0f, G->ad_knight_walk9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_knight.qc:229
void ad_knight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk9);
	// void() ad_knight_walk9 =[ $walk9,  ad_knight_walk10 ] {ad_ai_walk(3);};
	game::self ().state (60.0f, G->ad_knight_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:230
void ad_knight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk10);
	// void() ad_knight_walk10 =[ $walk10, ad_knight_walk11 ] {ad_ai_walk(3);};
	game::self ().state (61.0f, G->ad_knight_walk11);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:231
void ad_knight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk11);
	// void() ad_knight_walk11 =[ $walk11, ad_knight_walk12 ] {ad_ai_walk(2);};
	game::self ().state (62.0f, G->ad_knight_walk12);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_knight.qc:232
void ad_knight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk12);
	// void() ad_knight_walk12 =[ $walk12, ad_knight_walk13 ] {ad_ai_walk(3);};
	game::self ().state (63.0f, G->ad_knight_walk13);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:233
void ad_knight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk13);
	// void() ad_knight_walk13 =[ $walk13, ad_knight_walk14 ] {ad_ai_walk(4);};
	game::self ().state (64.0f, G->ad_knight_walk14);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_knight.qc:234
void ad_knight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_walk14);
	// void() ad_knight_walk14 =[ $walk14, ad_knight_walk1 ] {ad_ai_walk(3);};
	game::self ().state (65.0f, G->ad_knight_walk1);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:237
void ad_knight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run1);
	// void() ad_knight_run1 =[ $runb1,  ad_knight_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	game::self ().state (9.0f, G->ad_knight_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_knight.qc:238
void ad_knight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run2);
	// void() ad_knight_run2 =[ $runb2,  ad_knight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	game::self ().state (10.0f, G->ad_knight_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_knight.qc:239
void ad_knight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run3);
	// void() ad_knight_run3 =[ $runb3,  ad_knight_run4 ] {ad_ai_run(13);};
	game::self ().state (11.0f, G->ad_knight_run4);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_knight.qc:240
void ad_knight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run4);
	// void() ad_knight_run4 =[ $runb4,  ad_knight_run5 ] {ad_ai_run(7);};
	game::self ().state (12.0f, G->ad_knight_run5);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_knight.qc:241
void ad_knight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run5);
	// void() ad_knight_run5 =[ $runb5,  ad_knight_run6 ] {ad_ai_run(16);};
	game::self ().state (13.0f, G->ad_knight_run6);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_knight.qc:242
void ad_knight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run6);
	// void() ad_knight_run6 =[ $runb6,  ad_knight_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	game::self ().state (14.0f, G->ad_knight_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_knight.qc:243
void ad_knight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run7);
	// void() ad_knight_run7 =[ $runb7,  ad_knight_run8 ] {ad_ai_run(14);};
	game::self ().state (15.0f, G->ad_knight_run8);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_knight.qc:244
void ad_knight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_run8);
	// void() ad_knight_run8 =[ $runb8,  ad_knight_run1 ] {ad_ai_run(6);};
	game::self ().state (16.0f, G->ad_knight_run1);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_knight.qc:247
void ad_knight_runatk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk1);
	// void() ad_knight_runatk1 =[ $runattack1,  ad_knight_runatk2 ] { ad_ai_charge(20); };
	self.state (17.0f, G->ad_knight_runatk2);
	qc::ad_ai_charge (self, 20.0f);
}

// ad/ad_mon_knight.qc:248
void ad_knight_runatk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk2);
	// void() ad_knight_runatk2 =[ $runattack2, ad_knight_runatk3 ] {ad_ai_charge_side();};
	self.state (18.0f, G->ad_knight_runatk3);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_knight.qc:249
void ad_knight_runatk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk3);
	// void() ad_knight_runatk3 =[ $runattack3, ad_knight_runatk4 ] {ad_ai_charge_side();};
	self.state (19.0f, G->ad_knight_runatk4);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_knight.qc:250
void ad_knight_runatk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk4);
	// void() ad_knight_runatk4 =[ $runattack4, ad_knight_runatk5 ] {ad_knight_sword_sound(); ad_ai_charge_side();};
	self.state (20.0f, G->ad_knight_runatk5);
	qc::ad_knight_sword_sound (self);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_knight.qc:251
void ad_knight_runatk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk5);
	// void() ad_knight_runatk5 =[ $runattack5, ad_knight_runatk6 ] {ad_ai_melee_side();};
	game::self ().state (21.0f, G->ad_knight_runatk6);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_knight.qc:252
void ad_knight_runatk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk6);
	// void() ad_knight_runatk6 =[ $runattack6, ad_knight_runatk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	game::self ().state (22.0f, G->ad_knight_runatk7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_knight.qc:253
void ad_knight_runatk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk7);
	// void() ad_knight_runatk7 =[ $runattack7, ad_knight_runatk8 ] {ad_ai_melee_side();};
	game::self ().state (23.0f, G->ad_knight_runatk8);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_knight.qc:254
void ad_knight_runatk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk8);
	// void() ad_knight_runatk8 =[ $runattack8, ad_knight_runatk9 ] {ad_ai_melee_side();};
	game::self ().state (24.0f, G->ad_knight_runatk9);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_knight.qc:255
void ad_knight_runatk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk9);
	// void() ad_knight_runatk9 =[ $runattack9, ad_knight_runatk10 ] {ad_ai_melee_side();};
	game::self ().state (25.0f, G->ad_knight_runatk10);
	qc::ad_ai_melee_side ();
}

// ad/ad_mon_knight.qc:256
void ad_knight_runatk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk10);
	// void() ad_knight_runatk10 =[ $runattack10, ad_knight_runatk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	self.state (26.0f, G->ad_knight_runatk11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge_side (self);
}

// ad/ad_mon_knight.qc:257
void ad_knight_runatk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_runatk11);
	// void() ad_knight_runatk11 =[ $runattack11, ad_knight_run1 ] {ad_ai_charge(10);};
	self.state (27.0f, G->ad_knight_run1);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_knight.qc:260
void ad_knight_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk1);
	// void() ad_knight_atk1 =[ $attackb1,  ad_knight_atk2 ] {ad_ai_charge(0);};
	self.state (42.0f, G->ad_knight_atk2);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_knight.qc:261
void ad_knight_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk2);
	// void() ad_knight_atk2 =[ $attackb2,  ad_knight_atk3 ] {ad_ai_charge(7);};
	self.state (43.0f, G->ad_knight_atk3);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_knight.qc:262
void ad_knight_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk3);
	// void() ad_knight_atk3 =[ $attackb3,  ad_knight_atk4 ] {ad_ai_charge(4);};
	self.state (44.0f, G->ad_knight_atk4);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_knight.qc:263
void ad_knight_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk4);
	// void() ad_knight_atk4 =[ $attackb4,  ad_knight_atk5 ] {ad_knight_sword_sound(); ad_ai_charge(0);};
	self.state (45.0f, G->ad_knight_atk5);
	qc::ad_knight_sword_sound (self);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_knight.qc:264
void ad_knight_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk5);
	// void() ad_knight_atk5 =[ $attackb5,  ad_knight_atk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	self.state (46.0f, G->ad_knight_atk6);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_knight.qc:265
void ad_knight_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk6);
	// void() ad_knight_atk6 =[ $attackb6,  ad_knight_atk7 ] {ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (47.0f, G->ad_knight_atk7);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_knight.qc:266
void ad_knight_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk7);
	// void() ad_knight_atk7 =[ $attackb7,  ad_knight_atk8 ] {ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (48.0f, G->ad_knight_atk8);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_knight.qc:267
void ad_knight_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk8);
	// void() ad_knight_atk8 =[ $attackb8,  ad_knight_atk9 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (49.0f, G->ad_knight_atk9);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_knight.qc:268
void ad_knight_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk9);
	// void() ad_knight_atk9 =[ $attackb9,  ad_knight_atk10] {ad_ai_charge(1);};
	self.state (50.0f, G->ad_knight_atk10);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_knight.qc:269
void ad_knight_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_atk10);
	// void() ad_knight_atk10=[ $attackb10,  ad_knight_run1 ] {ad_ai_charge(5);};
	self.state (51.0f, G->ad_knight_run1);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_knight.qc:273
void ad_knight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_melee);
	bool t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) ad_knight_atk1 ();
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		qc::ad_knight_atk1 (self);
		// };
		return;
	}
	// else ad_knight_runatk1 ();
	qc::ad_knight_runatk1 (self);
	// };
}

// ad/ad_mon_knight.qc:279
void ad_knight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_pain1);
	// void() ad_knight_pain1 =[ $pain1,  ad_knight_pain2 ] {};
	game::self ().state (28.0f, G->ad_knight_pain2);
}

// ad/ad_mon_knight.qc:280
void ad_knight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_pain2);
	// void() ad_knight_pain2 =[ $pain2,  ad_knight_pain3 ] {};
	game::self ().state (29.0f, G->ad_knight_pain3);
}

// ad/ad_mon_knight.qc:281
void ad_knight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_pain3);
	// void() ad_knight_pain3 =[ $pain3,  ad_knight_run1 ] {};
	game::self ().state (30.0f, G->ad_knight_run1);
}

// ad/ad_mon_knight.qc:283
void ad_knight_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb1);
	// void() ad_knight_painb1 =[ $painb1, ad_knight_painb2 ] {ad_ai_painforward(0);};
	self.state (31.0f, G->ad_knight_painb2);
	qc::ad_ai_painforward (self, 0.0f);
}

// ad/ad_mon_knight.qc:284
void ad_knight_painb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb2);
	// void() ad_knight_painb2 =[ $painb2, ad_knight_painb3 ] {ad_ai_painforward(3);};
	self.state (32.0f, G->ad_knight_painb3);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_knight.qc:285
void ad_knight_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb3);
	// void() ad_knight_painb3 =[ $painb3, ad_knight_painb4 ] {};
	game::self ().state (33.0f, G->ad_knight_painb4);
}

// ad/ad_mon_knight.qc:286
void ad_knight_painb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb4);
	// void() ad_knight_painb4 =[ $painb4, ad_knight_painb5 ] {ad_monster_footstep(ad_FALSE);};
	self.state (34.0f, G->ad_knight_painb5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_knight.qc:287
void ad_knight_painb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb5);
	// void() ad_knight_painb5 =[ $painb5, ad_knight_painb6 ] {ad_ai_painforward(2);};
	self.state (35.0f, G->ad_knight_painb6);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_knight.qc:288
void ad_knight_painb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb6);
	// void() ad_knight_painb6 =[ $painb6, ad_knight_painb7 ] {ad_ai_painforward(4);};
	self.state (36.0f, G->ad_knight_painb7);
	qc::ad_ai_painforward (self, 4.0f);
}

// ad/ad_mon_knight.qc:289
void ad_knight_painb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb7);
	// void() ad_knight_painb7 =[ $painb7, ad_knight_painb8 ] {ad_ai_painforward(2);};
	self.state (37.0f, G->ad_knight_painb8);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_knight.qc:290
void ad_knight_painb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb8);
	// void() ad_knight_painb8 =[ $painb8, ad_knight_painb9 ] {ad_ai_painforward(5);ad_monster_footstep(ad_FALSE);};
	self.state (38.0f, G->ad_knight_painb9);
	qc::ad_ai_painforward (self, 5.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_knight.qc:291
void ad_knight_painb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb9);
	// void() ad_knight_painb9 =[ $painb9, ad_knight_painb10 ] {ad_ai_painforward(5);};
	self.state (39.0f, G->ad_knight_painb10);
	qc::ad_ai_painforward (self, 5.0f);
}

// ad/ad_mon_knight.qc:292
void ad_knight_painb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb10);
	// void() ad_knight_painb10 =[ $painb10, ad_knight_painb11 ] {ad_ai_painforward(0);};
	self.state (40.0f, G->ad_knight_painb11);
	qc::ad_ai_painforward (self, 0.0f);
}

// ad/ad_mon_knight.qc:293
void ad_knight_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_painb11);
	// void() ad_knight_painb11 =[ $painb11, ad_knight_run1 ] {};
	game::self ().state (41.0f, G->ad_knight_run1);
}

// ad/ad_mon_knight.qc:297
void ad_knight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_pain);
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
			// if (random() < 0.85) ad_knight_pain1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_knight_pain1 ();
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;  // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_knight_painb1 ();     // Cool stumble, hand over mouth
			qc::ad_knight_painb1 (self);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// ad_knight_painb1 ();
			qc::ad_knight_painb1 (self);
		}
		// };
	}
}

// ad/ad_mon_knight.qc:322
void ad_knight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die1);
	// void() ad_knight_die1 =[ $death1, ad_knight_die2] {};
	game::self ().state (66.0f, G->ad_knight_die2);
}

// ad/ad_mon_knight.qc:323
void ad_knight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die2);
	// void() ad_knight_die2 =[ $death2, ad_knight_die3] {ad_monster_check_gib();};
	game::self ().state (67.0f, G->ad_knight_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_knight.qc:324
void ad_knight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die3);
	// void() ad_knight_die3 =[ $death3, ad_knight_die4] {ad_monster_check_gib();
	game::self ().state (68.0f, G->ad_knight_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_knight.qc:326
void ad_knight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die4);
	// void() ad_knight_die4 =[ $death4, ad_knight_die5] {};
	game::self ().state (69.0f, G->ad_knight_die5);
}

// ad/ad_mon_knight.qc:327
void ad_knight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die5);
	// void() ad_knight_die5 =[ $death5, ad_knight_die6] {};
	game::self ().state (70.0f, G->ad_knight_die6);
}

// ad/ad_mon_knight.qc:328
void ad_knight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die6);
	// void() ad_knight_die6 =[ $death6, ad_knight_die7] {};
	game::self ().state (71.0f, G->ad_knight_die7);
}

// ad/ad_mon_knight.qc:329
void ad_knight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die7);
	// void() ad_knight_die7 =[ $death7, ad_knight_die8] {};
	game::self ().state (72.0f, G->ad_knight_die8);
}

// ad/ad_mon_knight.qc:330
void ad_knight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die8);
	// void() ad_knight_die8 =[ $death8, ad_knight_die9] {};
	game::self ().state (73.0f, G->ad_knight_die9);
}

// ad/ad_mon_knight.qc:331
void ad_knight_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die9);
	// void() ad_knight_die9 =[ $death9, ad_knight_die10] {ad_monster_death_postcheck();};
	self.state (74.0f, G->ad_knight_die10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_knight.qc:332
void ad_knight_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die10);
	// void() ad_knight_die10 =[ $death10, ad_knight_die10] {ad_monster_deadbody_check();};
	self.state (75.0f, G->ad_knight_die10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_knight.qc:335
void ad_knight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb1);
	// void() ad_knight_dieb1 =[ $deathb1, ad_knight_dieb2] {};
	game::self ().state (76.0f, G->ad_knight_dieb2);
}

// ad/ad_mon_knight.qc:336
void ad_knight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb2);
	// void() ad_knight_dieb2 =[ $deathb2, ad_knight_dieb3] {ad_monster_check_gib();};
	game::self ().state (77.0f, G->ad_knight_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_knight.qc:337
void ad_knight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb3);
	// void() ad_knight_dieb3 =[ $deathb3, ad_knight_dieb4] {ad_monster_check_gib();
	game::self ().state (78.0f, G->ad_knight_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_knight.qc:339
void ad_knight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb4);
	// void() ad_knight_dieb4 =[ $deathb4, ad_knight_dieb5] {};
	game::self ().state (79.0f, G->ad_knight_dieb5);
}

// ad/ad_mon_knight.qc:340
void ad_knight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb5);
	// void() ad_knight_dieb5 =[ $deathb5, ad_knight_dieb6] {};
	game::self ().state (80.0f, G->ad_knight_dieb6);
}

// ad/ad_mon_knight.qc:341
void ad_knight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb6);
	// void() ad_knight_dieb6 =[ $deathb6, ad_knight_dieb7] {};
	game::self ().state (81.0f, G->ad_knight_dieb7);
}

// ad/ad_mon_knight.qc:342
void ad_knight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb7);
	// void() ad_knight_dieb7 =[ $deathb7, ad_knight_dieb8] {};
	game::self ().state (82.0f, G->ad_knight_dieb8);
}

// ad/ad_mon_knight.qc:343
void ad_knight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb8);
	// void() ad_knight_dieb8 =[ $deathb8, ad_knight_dieb9] {};
	game::self ().state (83.0f, G->ad_knight_dieb9);
}

// ad/ad_mon_knight.qc:344
void ad_knight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb9);
	// void() ad_knight_dieb9 =[ $deathb9, ad_knight_dieb10] {};
	game::self ().state (84.0f, G->ad_knight_dieb10);
}

// ad/ad_mon_knight.qc:345
void ad_knight_dieb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb10);
	// void() ad_knight_dieb10 =[ $deathb10, ad_knight_dieb11] {ad_monster_death_postcheck();};
	self.state (85.0f, G->ad_knight_dieb11);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_knight.qc:346
void ad_knight_dieb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_dieb11);
	// void() ad_knight_dieb11 =[ $deathb11, ad_knight_dieb11] {ad_monster_deadbody_check();};
	self.state (86.0f, G->ad_knight_dieb11);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_knight.qc:350
void ad_knight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_knight_die1 ();  // Forward
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_knight_die1 ();
			// };
			return;
		}
		// else ad_knight_dieb1 ();     // Backward
		qc::ad_knight_dieb1 ();
	}
	// };
}

// ad/ad_mon_knight.qc:364
void ad_knight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_sword_sound);
	bool t0;
	// if (random() > 0.5) sound (self, ad_CHAN_WEAPON, "knight/sword2.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		qc::sound (self, G->TRUE_, qstr::knight_sword2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "knight/sword1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::knight_sword1_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_knight.qc:371
void ad_knight_aistates (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_aistates);
	// self.ad_th_stand = ad_knight_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_knight_stand1);
	// self.ad_th_walk = ad_knight_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_knight_walk1);
	// self.ad_th_run = ad_knight_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_knight_run1);
	// self.ad_th_melee = ad_knight_melee;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_knight_melee);
	// self.ad_th_pain = ad_knight_pain;   // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_knight_pain);
	// self.ad_th_die = ad_knight_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_knight_die);
	// };
}

// ad/ad_mon_knight.qc:382
void ad_knight_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_wakeup);
	// if (self.health < 0) return;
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
	// ad_knight_aistates();     // Restore AI state functions
	qc::ad_knight_aistates (self);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_knight.qc:396
void ad_knight_statue (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_statue);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_targ_angle, ad_new_frame, t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// if (random() < ad_MON_IDLE_SOUND && self.pos1_z > 1) {
	F (OFS_RETURN) = qbi::random ();
	t0 = F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_;
	if (QI (t0))
	{
		t1 = self->pos1.z > 1.0f;
	}
	if (t0 && t1)
	{
		// ad_new_frame = ad_TRUE;
		ad_new_frame = G->TRUE_;
		// self.ad_oldenemy = checkclient();
		self.set (&qfields::ad_oldenemy, bi::checkclient ());
		// if (self.ad_oldenemy.flags & ad_FL_CLIENT) {
		if ((float)((int)E (self->ad_oldenemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_targ_angle  = ad_viewangle(self.origin, self.ad_oldenemy.origin, 0, ad_TRUE, self.ad_oldenemy.v_angle_y);
			ad_targ_angle = qc::ad_viewangle (self->origin,
			                                  E (self->ad_oldenemy)->origin,
			                                  0.0f,
			                                  G->TRUE_,
			                                  E (self->ad_oldenemy)->v_angle.y);
			// if (ad_targ_angle < 135 || ad_targ_angle > 225) ad_new_frame = ad_FALSE;
			if ((ad_targ_angle < 135.0f) || (ad_targ_angle > 225.0f))
			{
				ad_new_frame = G->cVR_OffHand;
			}
			// self.lip = self.pos1_x + rint(random()*self.pos1_z);
		}
		t0 = self->pos1.x;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + qbi::rint (F (OFS_RETURN) * self->pos1.z);
		self.set (&qfields::lip, t0);
		// if (ad_new_frame) {
		if (ad_new_frame != 0.0f)
		{
			// sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_sound, 1.0f, G->TRUE_);
			// self.frame = self.lip;
			self.set (&qfields::frame, self->lip);
		}
		// self.think = ad_knight_statue;
	}
	self.set (&qfields::think, G->ad_knight_statue);
	// self.nextthink = time + 5 + random()*5;
	t0 = G->time + 5.0f;
	t1 = qbi::random () * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_mon_knight.qc:424
void ad_monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_knight);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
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
	// self.mdl = "progs/mon_knight.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_knight_mdl);
	// self.ad_headmdl = "progs/h_knight.mdl";  // Large head
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_knight_mdl);
	// self.ad_gib1mdl = "progs/w_knightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_knightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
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
		// self.ad_idle_sound = "knight/idle.wav";
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::knight_idle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// self.ad_sight_sound = "knight/ksight.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::knight_ksight_wav);
		// self.ad_pain_sound = "knight/khurt.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
		// self.ad_death_sound = "knight/kdeath.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::knight_kdeath_wav);
		// if (self.ad_poisonous) {
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs ();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// if (!self.ad_exactskin) self.ad_exactskin = 3; // Swampy skin
			if (!QI (E (G->self)->ad_exactskin))
			{
				game::self ().set (&qfields::ad_exactskin, 3.0f);
			}
			// precache_sound (self.ad_sight_sound);
		}
	}
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = ad_HP_MONKNIGHT;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_PROP_BREAK_HEALTH_);
	}
	// self.ad_gibhealth = -40;    // Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // Light pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Can do long stagger animation
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Light soldier feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.skin = 0;      // Always reset (use exactskin)
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_th_die = ad_knight_die;   // Face meets floor
	game::self ().set (&qfields::ad_th_die, G->ad_knight_die);
	// self.ad_deathstring = " was slashed by a Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_slashed_by_a_knight_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, G->TRUE_);
		// if (!self.ad_exactskin) self.ad_exactskin = 4; // Stone skin
		if (!QI (E (G->self)->ad_exactskin))
		{
			game::self ().set (&qfields::ad_exactskin, 4.0f);
		}
		// self.ad_pain_flinch = 40;   // Doubled
		game::self ().set (&qfields::ad_pain_flinch, 40.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// self.ad_pain_timeout = 2;   // HK pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// self.ad_steptype = ad_FS_TYPEHEAVY; // heavy stone feet!
		game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Knight\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_stone_knight);
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_knight_aistates();   // setup AI state functions
			qc::ad_knight_aistates (game::self ());
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			game::self ().set (&qfields::ad_th_stand, G->ad_knight_statue);
			// self.ad_think1 = ad_knight_wakeup; // Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, G->ad_knight_wakeup);
			// if (!self.pos1_x) {
			if (!QI (E (G->self)->pos1.x))
			{
				// self.pos1_x = $attackb1; // Default pose (attacking)
				QSETF (G->self, fld::pos1_x, 542001, 42.0f);
				// self.pos1_y = $attackb10;
				QSETF (G->self, fld::pos1_y, 542003, 51.0f);
			}
			// if (self.frame > 0) {
			if (E (G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E (G->self)->frame;
				QSETF (G->self, fld::pos1_y, 542009, t0);
				QSETF (G->self, fld::pos1_x, 542011, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F (OFS_RETURN) = qbi::fabs (E (G->self)->pos1.y - E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1_z, 542017, F (OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// else {
			// if (self.ad_exactskin < 0) self.ad_randomskin = 4;
		}
	}
	else
	{
		if (E (G->self)->ad_exactskin < 0.0f)
		{
			game::self ().set (&qfields::ad_randomskin, 4.0f);
		}
		// if (!self.ad_exactskin && world.ad_knight_defskin > 0)
		t0 = !E (G->self)->ad_exactskin;
		if (QI (t0))
		{
			t1 = QI (E (G->world)->ad_knight_defskin > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// self.ad_exactskin = world.ad_knight_defskin;
			game::self ().set (&qfields::ad_exactskin, E (G->world)->ad_knight_defskin);
		}
		// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
		// self.ad_classgroup = ad_CG_KNIGHT; // Classic tincan!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_KNIGHT);
		// ad_knight_aistates();    // setup AI state functions
		qc::ad_knight_aistates (game::self ());
		// self.ad_classtype = ad_CT_MONKNIGHT;
	}
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONKNIGHT);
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
void ad_knight_idlea1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea1 ();
	QCPP_DONEG ();
}
void ad_knight_idlea2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea2 ();
	QCPP_DONEG ();
}
void ad_knight_idlea3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea3 ();
	QCPP_DONEG ();
}
void ad_knight_idlea4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea4 ();
	QCPP_DONEG ();
}
void ad_knight_idlea5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea5 ();
	QCPP_DONEG ();
}
void ad_knight_idlea6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea6 ();
	QCPP_DONEG ();
}
void ad_knight_idlea7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea7 ();
	QCPP_DONEG ();
}
void ad_knight_idlea8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea8 ();
	QCPP_DONEG ();
}
void ad_knight_idlea9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea9 ();
	QCPP_DONEG ();
}
void ad_knight_idlea10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea10 ();
	QCPP_DONEG ();
}
void ad_knight_idlea11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea11 ();
	QCPP_DONEG ();
}
void ad_knight_idlea12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea12 ();
	QCPP_DONEG ();
}
void ad_knight_idlea13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea13 ();
	QCPP_DONEG ();
}
void ad_knight_idlea14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea14 ();
	QCPP_DONEG ();
}
void ad_knight_idlea15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea15 ();
	QCPP_DONEG ();
}
void ad_knight_idlea16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idlea16 ();
	QCPP_DONEG ();
}
void ad_knight_idleb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb1 ();
	QCPP_DONEG ();
}
void ad_knight_idleb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb2 ();
	QCPP_DONEG ();
}
void ad_knight_idleb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb3 ();
	QCPP_DONEG ();
}
void ad_knight_idleb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb4 ();
	QCPP_DONEG ();
}
void ad_knight_idleb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb5 ();
	QCPP_DONEG ();
}
void ad_knight_idleb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb6 ();
	QCPP_DONEG ();
}
void ad_knight_idleb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb7 ();
	QCPP_DONEG ();
}
void ad_knight_idleb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb8 ();
	QCPP_DONEG ();
}
void ad_knight_idleb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb9 ();
	QCPP_DONEG ();
}
void ad_knight_idleb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb10 ();
	QCPP_DONEG ();
}
void ad_knight_idleb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb11 ();
	QCPP_DONEG ();
}
void ad_knight_idleb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb12 ();
	QCPP_DONEG ();
}
void ad_knight_idleb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb13 ();
	QCPP_DONEG ();
}
void ad_knight_idleb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_idleb14 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup1 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup2 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup3 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup4 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup5 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup6 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup7 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup8 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup9 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup10 ();
	QCPP_DONEG ();
}
void ad_knight_kneelup11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneelup11 ();
	QCPP_DONEG ();
}
void ad_knight_runup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup1 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runup2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup2 ();
	QCPP_DONEG ();
}
void ad_knight_runup3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup3 ();
	QCPP_DONEG ();
}
void ad_knight_runup4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup4 ();
	QCPP_DONEG ();
}
void ad_knight_runup5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup5 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runup6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup6 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runup7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup7 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runup8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runup8 ();
	QCPP_DONEG ();
}
void ad_knight_kneel1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel1 ();
	QCPP_DONEG ();
}
void ad_knight_kneel2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel2 ();
	QCPP_DONEG ();
}
void ad_knight_kneel3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel3 ();
	QCPP_DONEG ();
}
void ad_knight_kneel4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel4 ();
	QCPP_DONEG ();
}
void ad_knight_kneel5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel5 ();
	QCPP_DONEG ();
}
void ad_knight_kneel6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneel6 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn1 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn2 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn3 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn4 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn5 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn6 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn7 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn8 ();
	QCPP_DONEG ();
}
void ad_knight_kneeldn9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_kneeldn9 ();
	QCPP_DONEG ();
}
void ad_knight_attn1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_attn1 ();
	QCPP_DONEG ();
}
void ad_knight_attn2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_attn2 ();
	QCPP_DONEG ();
}
void ad_knight_attn3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_attn3 ();
	QCPP_DONEG ();
}
void ad_knight_attn4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_attn4 ();
	QCPP_DONEG ();
}
void ad_knight_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand1 ();
	QCPP_DONEG ();
}
void ad_knight_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand2 ();
	QCPP_DONEG ();
}
void ad_knight_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand3 ();
	QCPP_DONEG ();
}
void ad_knight_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand4 ();
	QCPP_DONEG ();
}
void ad_knight_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand5 ();
	QCPP_DONEG ();
}
void ad_knight_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand6 ();
	QCPP_DONEG ();
}
void ad_knight_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand7 ();
	QCPP_DONEG ();
}
void ad_knight_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand8 ();
	QCPP_DONEG ();
}
void ad_knight_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_stand9 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk1 ();
	QCPP_DONEG ();
}
void ad_knight_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk2 ();
	QCPP_DONEG ();
}
void ad_knight_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk3 ();
	QCPP_DONEG ();
}
void ad_knight_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk4 ();
	QCPP_DONEG ();
}
void ad_knight_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk5 ();
	QCPP_DONEG ();
}
void ad_knight_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk6 ();
	QCPP_DONEG ();
}
void ad_knight_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk7 ();
	QCPP_DONEG ();
}
void ad_knight_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk8 ();
	QCPP_DONEG ();
}
void ad_knight_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk9 ();
	QCPP_DONEG ();
}
void ad_knight_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk10 ();
	QCPP_DONEG ();
}
void ad_knight_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk11 ();
	QCPP_DONEG ();
}
void ad_knight_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk12 ();
	QCPP_DONEG ();
}
void ad_knight_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk13 ();
	QCPP_DONEG ();
}
void ad_knight_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_walk14 ();
	QCPP_DONEG ();
}
void ad_knight_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run1 ();
	QCPP_DONEG ();
}
void ad_knight_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run2 ();
	QCPP_DONEG ();
}
void ad_knight_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run3 ();
	QCPP_DONEG ();
}
void ad_knight_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run4 ();
	QCPP_DONEG ();
}
void ad_knight_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run5 ();
	QCPP_DONEG ();
}
void ad_knight_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run6 ();
	QCPP_DONEG ();
}
void ad_knight_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run7 ();
	QCPP_DONEG ();
}
void ad_knight_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_run8 ();
	QCPP_DONEG ();
}
void ad_knight_runatk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk1 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runatk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk2 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runatk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk3 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runatk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk4 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runatk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk5 ();
	QCPP_DONEG ();
}
void ad_knight_runatk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk6 ();
	QCPP_DONEG ();
}
void ad_knight_runatk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk7 ();
	QCPP_DONEG ();
}
void ad_knight_runatk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk8 ();
	QCPP_DONEG ();
}
void ad_knight_runatk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk9 ();
	QCPP_DONEG ();
}
void ad_knight_runatk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk10 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_runatk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_runatk11 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk6 ();
	QCPP_DONEG ();
}
void ad_knight_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk7 ();
	QCPP_DONEG ();
}
void ad_knight_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk8 ();
	QCPP_DONEG ();
}
void ad_knight_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_atk10 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_knight_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_pain1 ();
	QCPP_DONEG ();
}
void ad_knight_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_pain2 ();
	QCPP_DONEG ();
}
void ad_knight_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_pain3 ();
	QCPP_DONEG ();
}
void ad_knight_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb1 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb2 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb3 ();
	QCPP_DONEG ();
}
void ad_knight_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb4 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb5 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb6 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb7 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb8 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb9 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb10 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_painb11 ();
	QCPP_DONEG ();
}
void ad_knight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_knight_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die1 ();
	QCPP_DONEG ();
}
void ad_knight_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die2 ();
	QCPP_DONEG ();
}
void ad_knight_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die3 ();
	QCPP_DONEG ();
}
void ad_knight_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die4 ();
	QCPP_DONEG ();
}
void ad_knight_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die5 ();
	QCPP_DONEG ();
}
void ad_knight_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die6 ();
	QCPP_DONEG ();
}
void ad_knight_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die7 ();
	QCPP_DONEG ();
}
void ad_knight_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die8 ();
	QCPP_DONEG ();
}
void ad_knight_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die10 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb1 ();
	QCPP_DONEG ();
}
void ad_knight_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb2 ();
	QCPP_DONEG ();
}
void ad_knight_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb3 ();
	QCPP_DONEG ();
}
void ad_knight_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb4 ();
	QCPP_DONEG ();
}
void ad_knight_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb5 ();
	QCPP_DONEG ();
}
void ad_knight_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb6 ();
	QCPP_DONEG ();
}
void ad_knight_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb7 ();
	QCPP_DONEG ();
}
void ad_knight_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb8 ();
	QCPP_DONEG ();
}
void ad_knight_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb9 ();
	QCPP_DONEG ();
}
void ad_knight_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb10 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_dieb11 (game::self ());
	QCPP_DONEG ();
}
void ad_knight_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die ();
	QCPP_DONEG ();
}
void ad_knight_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_knight_aistates ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_aistates (game::self ());
	QCPP_DONEG ();
}
void ad_knight_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_knight_statue ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_statue (game::self ());
	QCPP_DONEG ();
}
void ad_monster_knight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_knight ();
	QCPP_DONEG ();
}
} // namespace qct
