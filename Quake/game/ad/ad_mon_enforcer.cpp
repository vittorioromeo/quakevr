// ad_mon_enforcer.cpp -- the game code of QuakeC's ad/ad_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_enforcer.h"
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
constexpr int ad_enf_stand1 = 12233;
constexpr int ad_enf_stand2 = 12234;
constexpr int ad_enf_stand3 = 12235;
constexpr int ad_enf_stand4 = 12236;
constexpr int ad_enf_stand5 = 12237;
constexpr int ad_enf_stand6 = 12238;
constexpr int ad_enf_stand7 = 12239;
constexpr int ad_enf_walk1 = 12240;
constexpr int ad_enf_walk2 = 12241;
constexpr int ad_enf_walk3 = 12242;
constexpr int ad_enf_walk4 = 12243;
constexpr int ad_enf_walk5 = 12244;
constexpr int ad_enf_walk6 = 12245;
constexpr int ad_enf_walk7 = 12246;
constexpr int ad_enf_walk8 = 12247;
constexpr int ad_enf_walk9 = 12248;
constexpr int ad_enf_walk10 = 12249;
constexpr int ad_enf_walk11 = 12250;
constexpr int ad_enf_walk12 = 12251;
constexpr int ad_enf_walk13 = 12252;
constexpr int ad_enf_walk14 = 12253;
constexpr int ad_enf_walk15 = 12254;
constexpr int ad_enf_walk16 = 12255;
constexpr int ad_enf_run1 = 12256;
constexpr int ad_enf_run2 = 12257;
constexpr int ad_enf_run3 = 12258;
constexpr int ad_enf_run4 = 12259;
constexpr int ad_enf_run5 = 12260;
constexpr int ad_enf_run6 = 12261;
constexpr int ad_enf_run7 = 12262;
constexpr int ad_enf_run8 = 12263;
constexpr int ad_enforcer_fire = 12264;
constexpr int ad_enf_atk1 = 12265;
constexpr int ad_enf_atk2 = 12266;
constexpr int ad_enf_atk3 = 12267;
constexpr int ad_enf_atk4 = 12268;
constexpr int ad_enf_atk5 = 12269;
constexpr int ad_enf_atk6 = 12270;
constexpr int ad_enf_atk7 = 12271;
constexpr int ad_enf_atk8 = 12272;
constexpr int ad_enf_atk9 = 12273;
constexpr int ad_enf_atk10 = 12274;
constexpr int ad_enf_atk11 = 12275;
constexpr int ad_enf_atk12 = 12276;
constexpr int ad_enf_atk13 = 12277;
constexpr int ad_enf_atk14 = 12278;
constexpr int ad_defender_ssg = 12279;
constexpr int ad_def_atkssg1 = 12280;
constexpr int ad_def_atkssg2 = 12281;
constexpr int ad_def_atkssg3 = 12282;
constexpr int ad_def_atkssg4 = 12283;
constexpr int ad_def_atkssg5 = 12284;
constexpr int ad_def_atkssg6 = 12285;
constexpr int ad_def_atkssg7 = 12286;
constexpr int ad_def_atkssg8 = 12287;
constexpr int ad_def_atkssg9 = 12288;
constexpr int ad_def_atkssg10 = 12289;
constexpr int ad_def_atkgl1 = 12290;
constexpr int ad_def_atkgl2 = 12291;
constexpr int ad_def_atkgl3 = 12292;
constexpr int ad_def_atkgl4 = 12293;
constexpr int ad_def_atkgl5 = 12294;
constexpr int ad_def_atkgl6 = 12295;
constexpr int ad_def_atkgl7 = 12296;
constexpr int ad_def_atkgl8 = 12297;
constexpr int ad_def_atkgl9 = 12298;
constexpr int ad_def_atkgl10 = 12299;
constexpr int ad_eliminator_fire = 12300;
constexpr int ad_elim_atk1 = 12301;
constexpr int ad_elim_atk2 = 12302;
constexpr int ad_elim_atk3 = 12303;
constexpr int ad_elim_atk4 = 12304;
constexpr int ad_elim_atk5 = 12305;
constexpr int ad_elim_atk6 = 12306;
constexpr int ad_elim_atk7 = 12307;
constexpr int ad_elim_atk8 = 12308;
constexpr int ad_elim_atk9 = 12309;
constexpr int ad_elim_atk10 = 12310;
constexpr int ad_elim_atk11 = 12311;
constexpr int ad_elim_atk12 = 12312;
constexpr int ad_elim_atk13 = 12313;
constexpr int ad_elim_atk14 = 12314;
constexpr int ad_enf_paina1 = 12315;
constexpr int ad_enf_paina2 = 12316;
constexpr int ad_enf_paina3 = 12317;
constexpr int ad_enf_paina4 = 12318;
constexpr int ad_enf_painb1 = 12319;
constexpr int ad_enf_painb2 = 12320;
constexpr int ad_enf_painb3 = 12321;
constexpr int ad_enf_painb4 = 12322;
constexpr int ad_enf_painb5 = 12323;
constexpr int ad_enf_painc1 = 12324;
constexpr int ad_enf_painc2 = 12325;
constexpr int ad_enf_painc3 = 12326;
constexpr int ad_enf_painc4 = 12327;
constexpr int ad_enf_painc5 = 12328;
constexpr int ad_enf_painc6 = 12329;
constexpr int ad_enf_painc7 = 12330;
constexpr int ad_enf_painc8 = 12331;
constexpr int ad_enf_paind1 = 12332;
constexpr int ad_enf_paind2 = 12333;
constexpr int ad_enf_paind3 = 12334;
constexpr int ad_enf_paind4 = 12335;
constexpr int ad_enf_paind5 = 12336;
constexpr int ad_enf_paind6 = 12337;
constexpr int ad_enf_paind7 = 12338;
constexpr int ad_enf_paind8 = 12339;
constexpr int ad_enf_paind9 = 12340;
constexpr int ad_enf_paind10 = 12341;
constexpr int ad_enf_paind11 = 12342;
constexpr int ad_enf_paind12 = 12343;
constexpr int ad_enf_paind13 = 12344;
constexpr int ad_enf_paind14 = 12345;
constexpr int ad_enf_paind15 = 12346;
constexpr int ad_enf_paind16 = 12347;
constexpr int ad_enf_paind17 = 12348;
constexpr int ad_enf_paind18 = 12349;
constexpr int ad_enf_paind19 = 12350;
constexpr int ad_enf_pain = 12351;
constexpr int ad_enf_die1 = 12352;
constexpr int ad_enf_die2 = 12353;
constexpr int ad_enf_die3 = 12354;
constexpr int ad_enf_die4 = 12355;
constexpr int ad_enf_die5 = 12356;
constexpr int ad_enf_die6 = 12357;
constexpr int ad_enf_die7 = 12358;
constexpr int ad_enf_die8 = 12359;
constexpr int ad_enf_die9 = 12360;
constexpr int ad_enf_die10 = 12361;
constexpr int ad_enf_die11 = 12362;
constexpr int ad_enf_die12 = 12363;
constexpr int ad_enf_die13 = 12364;
constexpr int ad_enf_die14 = 12365;
constexpr int ad_enf_fdie1 = 12366;
constexpr int ad_enf_fdie2 = 12367;
constexpr int ad_enf_fdie3 = 12368;
constexpr int ad_enf_fdie4 = 12369;
constexpr int ad_enf_fdie5 = 12370;
constexpr int ad_enf_fdie6 = 12371;
constexpr int ad_enf_fdie7 = 12372;
constexpr int ad_enf_fdie8 = 12373;
constexpr int ad_enf_fdie9 = 12374;
constexpr int ad_enf_fdie10 = 12375;
constexpr int ad_enf_fdie11 = 12376;
constexpr int ad_enf_die = 12377;
constexpr int ad_monster_base_enforcer = 12378;
constexpr int ad_monster_enforcer = 12379;
constexpr int ad_monster_defender = 12380;
constexpr int ad_monster_eliminator = 12381;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_def_idle1_wav {68767}; // "enforcer/def_idle1.wav"
constexpr game::StrImm enforcer_def_idle2_wav {68768}; // "enforcer/def_idle2.wav"
constexpr game::StrImm enforcer_def_sight1_wav {68769}; // "enforcer/def_sight1.wav"
constexpr game::StrImm enforcer_def_ssg_fire_wav {68757}; // "enforcer/def_ssg_fire.wav"
constexpr game::StrImm enforcer_def_ssg_load_wav {68758}; // "enforcer/def_ssg_load.wav"
constexpr game::StrImm enforcer_elim_idle1_wav {68771}; // "enforcer/elim_idle1.wav"
constexpr game::StrImm enforcer_elim_idle2_wav {68772}; // "enforcer/elim_idle2.wav"
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm enforcer_elim_sight1_wav {68773}; // "enforcer/elim_sight1.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm progs_h_enforcer_mdl {68762}; // "progs/h_enforcer.mdl"
constexpr game::StrImm progs_mon_enforcer_mdl {68761}; // "progs/mon_enforcer.mdl"
constexpr game::StrImm progs_w_enforcergun_mdl {68763}; // "progs/w_enforcergun.mdl"
constexpr game::StrImm was_assasinated_by_a_eliminator_nl {68774}; // " was assasinated by a Eliminator\n"
constexpr game::StrImm was_blasted_by_an_enforcer_nl {56598}; // " was blasted by an Enforcer\n"
constexpr game::StrImm was_destroyed_by_a_defender_nl {68770}; // " was destroyed by a Defender\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_enforcer.qc:40
void ad_enf_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand1);
	// void() ad_enf_stand1 =[ $stand1, ad_enf_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_enf_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:41
void ad_enf_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand2);
	// void() ad_enf_stand2 =[ $stand2, ad_enf_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_enf_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:42
void ad_enf_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand3);
	// void() ad_enf_stand3 =[ $stand3, ad_enf_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_enf_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:43
void ad_enf_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand4);
	// void() ad_enf_stand4 =[ $stand4, ad_enf_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_enf_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:44
void ad_enf_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand5);
	// void() ad_enf_stand5 =[ $stand5, ad_enf_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_enf_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:45
void ad_enf_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand6);
	// void() ad_enf_stand6 =[ $stand6, ad_enf_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_enf_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:46
void ad_enf_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand7);
	// void() ad_enf_stand7 =[ $stand7, ad_enf_stand1 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_enf_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_enforcer.qc:49
void ad_enf_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk1);
	// void() ad_enf_walk1 =[ $walk1,  ad_enf_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().state (7.0f, G->ad_enf_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:50
void ad_enf_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk2);
	// void() ad_enf_walk2 =[ $walk2,  ad_enf_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (8.0f, G->ad_enf_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_enforcer.qc:51
void ad_enf_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk3);
	// void() ad_enf_walk3 =[ $walk3,  ad_enf_walk4 ] {ad_ai_walk(4);};
	game::self ().state (9.0f, G->ad_enf_walk4);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_enforcer.qc:52
void ad_enf_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk4);
	// void() ad_enf_walk4 =[ $walk4,  ad_enf_walk5 ] {ad_ai_walk(3);};
	game::self ().state (10.0f, G->ad_enf_walk5);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_enforcer.qc:53
void ad_enf_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk5);
	// void() ad_enf_walk5 =[ $walk5,  ad_enf_walk6 ] {ad_ai_walk(1);};
	game::self ().state (11.0f, G->ad_enf_walk6);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_enforcer.qc:54
void ad_enf_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk6);
	// void() ad_enf_walk6 =[ $walk6,  ad_enf_walk7 ] {ad_ai_walk(2);};
	game::self ().state (12.0f, G->ad_enf_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:55
void ad_enf_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk7);
	// void() ad_enf_walk7 =[ $walk7,  ad_enf_walk8 ] {ad_ai_walk(2);};
	game::self ().state (13.0f, G->ad_enf_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:56
void ad_enf_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk8);
	// void() ad_enf_walk8 =[ $walk8,  ad_enf_walk9 ] {ad_ai_walk(1);};
	game::self ().state (14.0f, G->ad_enf_walk9);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_enforcer.qc:57
void ad_enf_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk9);
	// void() ad_enf_walk9 =[ $walk9,  ad_enf_walk10 ] {ad_ai_walk(2);};
	game::self ().state (15.0f, G->ad_enf_walk10);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:58
void ad_enf_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk10);
	// void() ad_enf_walk10 =[ $walk10, ad_enf_walk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (16.0f, G->ad_enf_walk11);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_enforcer.qc:59
void ad_enf_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk11);
	// void() ad_enf_walk11 =[ $walk11, ad_enf_walk12 ] {ad_ai_walk(4);};
	game::self ().state (17.0f, G->ad_enf_walk12);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_enforcer.qc:60
void ad_enf_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk12);
	// void() ad_enf_walk12 =[ $walk12, ad_enf_walk13 ] {ad_ai_walk(1);};
	game::self ().state (18.0f, G->ad_enf_walk13);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_enforcer.qc:61
void ad_enf_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk13);
	// void() ad_enf_walk13 =[ $walk13, ad_enf_walk14 ] {ad_ai_walk(2);};
	game::self ().state (19.0f, G->ad_enf_walk14);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:62
void ad_enf_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk14);
	// void() ad_enf_walk14 =[ $walk14, ad_enf_walk15 ] {ad_ai_walk(3);};
	game::self ().state (20.0f, G->ad_enf_walk15);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_enforcer.qc:63
void ad_enf_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk15);
	// void() ad_enf_walk15 =[ $walk15, ad_enf_walk16 ] {ad_ai_walk(4);};
	game::self ().state (21.0f, G->ad_enf_walk16);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_enforcer.qc:64
void ad_enf_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk16);
	// void() ad_enf_walk16 =[ $walk16, ad_enf_walk1 ] {ad_ai_walk(2);};
	game::self ().state (22.0f, G->ad_enf_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_enforcer.qc:67
void ad_enf_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run1);
	// void() ad_enf_run1 =[ $run1,  ad_enf_run2 ] {ad_monster_idle_sound(); ad_ai_run(18);};
	game::self ().state (23.0f, G->ad_enf_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_enforcer.qc:68
void ad_enf_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run2);
	// void() ad_enf_run2 =[ $run2,  ad_enf_run3 ] {ad_ai_run(14);};
	game::self ().state (24.0f, G->ad_enf_run3);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_enforcer.qc:69
void ad_enf_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run3);
	// void() ad_enf_run3 =[ $run3,  ad_enf_run4 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	game::self ().state (25.0f, G->ad_enf_run4);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_enforcer.qc:70
void ad_enf_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run4);
	// void() ad_enf_run4 =[ $run4,  ad_enf_run5 ] {ad_ai_run(12);};
	game::self ().state (26.0f, G->ad_enf_run5);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_enforcer.qc:71
void ad_enf_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run5);
	// void() ad_enf_run5 =[ $run5,  ad_enf_run6 ] {ad_ai_run(14);};
	game::self ().state (27.0f, G->ad_enf_run6);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_enforcer.qc:72
void ad_enf_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run6);
	// void() ad_enf_run6 =[ $run6,  ad_enf_run7 ] {ad_ai_run(14);};
	game::self ().state (28.0f, G->ad_enf_run7);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_enforcer.qc:73
void ad_enf_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run7);
	// void() ad_enf_run7 =[ $run7,  ad_enf_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	game::self ().state (29.0f, G->ad_enf_run8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_enforcer.qc:74
void ad_enf_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run8);
	// void() ad_enf_run8 =[ $run8,  ad_enf_run1 ] {ad_ai_run(11);};
	game::self ().state (30.0f, G->ad_enf_run1);
	qc::ad_ai_run (11.0f);
}

// ad/ad_mon_enforcer.qc:80
void ad_enforcer_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enforcer_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_enforcer_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_enforcer_fire, G->TRUE_) != 0.0f;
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, ad_SPEED_LASER);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_LASER, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_enforcer.qc:99
void ad_enf_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk1);
	// void() ad_enf_atk1 =[ $attack1, ad_enf_atk2 ] {};
	game::self ().state (31.0f, G->ad_enf_atk2);
}

// ad/ad_mon_enforcer.qc:100
void ad_enf_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk2);
	// void() ad_enf_atk2 =[ $attack2, ad_enf_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	self.state (32.0f, G->ad_enf_atk3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:101
void ad_enf_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk3);
	// void() ad_enf_atk3 =[ $attack3, ad_enf_atk4 ] {ad_ai_face();};
	self.state (33.0f, G->ad_enf_atk4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:102
void ad_enf_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk4);
	// void() ad_enf_atk4 =[ $attack4, ad_enf_atk5 ] {ad_ai_face();};
	self.state (34.0f, G->ad_enf_atk5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:103
void ad_enf_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk5);
	// void() ad_enf_atk5 =[ $attack5, ad_enf_atk6 ] {ad_ai_face();};
	self.state (35.0f, G->ad_enf_atk6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:104
void ad_enf_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk6);
	// void() ad_enf_atk6 =[ $attack6, ad_enf_atk7 ] {ad_enforcer_fire();};
	self.state (36.0f, G->ad_enf_atk7);
	qc::ad_enforcer_fire (self);
}

// ad/ad_mon_enforcer.qc:105
void ad_enf_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk7);
	// void() ad_enf_atk7 =[ $attack7, ad_enf_atk8 ] {};
	game::self ().state (37.0f, G->ad_enf_atk8);
}

// ad/ad_mon_enforcer.qc:106
void ad_enf_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk8);
	// void() ad_enf_atk8 =[ $attack8, ad_enf_atk9 ] {};
	game::self ().state (38.0f, G->ad_enf_atk9);
}

// ad/ad_mon_enforcer.qc:107
void ad_enf_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk9);
	// void() ad_enf_atk9 =[ $attack5, ad_enf_atk10 ] {ad_ai_face();};
	self.state (35.0f, G->ad_enf_atk10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:108
void ad_enf_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk10);
	// void() ad_enf_atk10 =[ $attack6, ad_enf_atk11 ] {ad_ai_face();ad_enforcer_fire();};
	self.state (36.0f, G->ad_enf_atk11);
	qc::ad_ai_face (self);
	qc::ad_enforcer_fire (self);
}

// ad/ad_mon_enforcer.qc:109
void ad_enf_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk11);
	// void() ad_enf_atk11 =[ $attack7, ad_enf_atk12 ] {};
	game::self ().state (37.0f, G->ad_enf_atk12);
}

// ad/ad_mon_enforcer.qc:110
void ad_enf_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk12);
	// void() ad_enf_atk12 =[ $attack8, ad_enf_atk13 ] {};
	game::self ().state (38.0f, G->ad_enf_atk13);
}

// ad/ad_mon_enforcer.qc:111
void ad_enf_atk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk13);
	// void() ad_enf_atk13 =[ $attack9, ad_enf_atk14 ] {ad_ai_face();};
	self.state (39.0f, G->ad_enf_atk14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:112
void ad_enf_atk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk14);
	// void() ad_enf_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_enf_atk1);};
	self.state (40.0f, G->ad_enf_run1);
	qc::ad_ai_face (self);
	qc::ad_SUB_CheckRefire (self, G->ad_enf_atk1);
}

// ad/ad_mon_enforcer.qc:118
void ad_defender_ssg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_defender_ssg);
	float t0;
	// if (VR_AimCone_Wait(ad_defender_ssg, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_defender_ssg, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::enforcer_def_ssg_fire_wav, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_QUANTITY_DEFENDER, ad_SPREAD_DEF);
		qc::ad_FireBullets (G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_DEFENDER, ad_SPREAD_DEF, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells (game::self (), G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(2);
	qc::ad_Launch_ShellCasing (game::self (), 2.0f);
	// };
}

// ad/ad_mon_enforcer.qc:137
void ad_def_atkssg1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg1);
	// void() ad_def_atkssg1 =[ $attack1, ad_def_atkssg2 ] {
	self.state (31.0f, G->ad_def_atkssg2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_load.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::enforcer_def_ssg_load_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_enforcer.qc:139
void ad_def_atkssg2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg2);
	// void() ad_def_atkssg2 =[ $attack2, ad_def_atkssg3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	self.state (32.0f, G->ad_def_atkssg3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:140
void ad_def_atkssg3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg3);
	// void() ad_def_atkssg3 =[ $attack3, ad_def_atkssg4 ] {ad_ai_face();};
	self.state (33.0f, G->ad_def_atkssg4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:141
void ad_def_atkssg4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg4);
	// void() ad_def_atkssg4 =[ $attack4, ad_def_atkssg5 ] {ad_ai_face();};
	self.state (34.0f, G->ad_def_atkssg5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:142
void ad_def_atkssg5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg5);
	// void() ad_def_atkssg5 =[ $attack5, ad_def_atkssg6 ] {ad_ai_face();};
	self.state (35.0f, G->ad_def_atkssg6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:143
void ad_def_atkssg6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg6);
	// void() ad_def_atkssg6 =[ $attack6, ad_def_atkssg7 ] {ad_ai_face();ad_defender_ssg();};
	game::self ().state (36.0f, G->ad_def_atkssg7);
	qc::ad_ai_face (game::self ());
	qc::ad_defender_ssg ();
}

// ad/ad_mon_enforcer.qc:144
void ad_def_atkssg7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg7);
	// void() ad_def_atkssg7 =[ $attack7, ad_def_atkssg8 ] {};
	game::self ().state (37.0f, G->ad_def_atkssg8);
}

// ad/ad_mon_enforcer.qc:145
void ad_def_atkssg8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg8);
	// void() ad_def_atkssg8 =[ $attack8, ad_def_atkssg9 ] {};
	game::self ().state (38.0f, G->ad_def_atkssg9);
}

// ad/ad_mon_enforcer.qc:146
void ad_def_atkssg9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg9);
	// void() ad_def_atkssg9 =[ $attack9, ad_def_atkssg10] {ad_ai_face();};
	self.state (39.0f, G->ad_def_atkssg10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:147
void ad_def_atkssg10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg10);
	// void() ad_def_atkssg10=[ $attack10, ad_enf_run1 ] {ad_SUB_CheckRefire (ad_def_atkssg1);};
	self.state (40.0f, G->ad_enf_run1);
	qc::ad_SUB_CheckRefire (self, G->ad_def_atkssg1);
}

// ad/ad_mon_enforcer.qc:150
void ad_def_atkgl1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl1);
	// void() ad_def_atkgl1 =[ $attack1, ad_def_atkgl2 ] {ad_ai_face();};
	self.state (31.0f, G->ad_def_atkgl2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:151
void ad_def_atkgl2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl2);
	// void() ad_def_atkgl2 =[ $attack2, ad_def_atkgl3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	self.state (32.0f, G->ad_def_atkgl3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:152
void ad_def_atkgl3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl3);
	// void() ad_def_atkgl3 =[ $attack3, ad_def_atkgl4 ] {ad_ai_face();
	self.state (33.0f, G->ad_def_atkgl4);
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:155
void ad_def_atkgl4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl4);
	// void() ad_def_atkgl4 =[ $attack4, ad_def_atkgl5 ] {ad_ai_face();
	self.state (34.0f, G->ad_def_atkgl5);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:157
void ad_def_atkgl5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl5);
	// void() ad_def_atkgl5 =[ $attack5, ad_def_atkgl6 ] {ad_ai_face();
	self.state (35.0f, G->ad_def_atkgl6);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:159
void ad_def_atkgl6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl6);
	float t0;
	glm::vec3 v0;
	// void() ad_def_atkgl6 =[ $attack6, ad_def_atkgl7 ] {
	self.state (36.0f, G->ad_def_atkgl7);
	// if (VR_AimCone_Wait(ad_def_atkgl6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_def_atkgl6, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	self.set (&qfields::pos1, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade (self, self->pos1, E (self->enemy)->origin);
	// };
}

// ad/ad_mon_enforcer.qc:166
void ad_def_atkgl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl7);
	// void() ad_def_atkgl7 =[ $attack7, ad_def_atkgl8 ] {};
	game::self ().state (37.0f, G->ad_def_atkgl8);
}

// ad/ad_mon_enforcer.qc:167
void ad_def_atkgl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl8);
	// void() ad_def_atkgl8 =[ $attack8, ad_def_atkgl9 ] {};
	game::self ().state (38.0f, G->ad_def_atkgl9);
}

// ad/ad_mon_enforcer.qc:168
void ad_def_atkgl9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl9);
	// void() ad_def_atkgl9 =[ $attack9, ad_def_atkgl10] {ad_ai_face();};
	self.state (39.0f, G->ad_def_atkgl10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:169
void ad_def_atkgl10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl10);
	// void() ad_def_atkgl10=[ $attack10, ad_enf_run1 ]{ad_ai_face();};
	self.state (40.0f, G->ad_enf_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:176
void ad_eliminator_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eliminator_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_eliminator_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_eliminator_fire, G->TRUE_) != 0.0f;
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONELIMATOR, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, G->ad_CT_MONELIMATOR, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_enforcer.qc:195
void ad_elim_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk1);
	// void() ad_elim_atk1 =[ $attack1, ad_elim_atk2 ] {
	self.state (31.0f, G->ad_elim_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::enforcer_elim_pg_load_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_enforcer.qc:197
void ad_elim_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk2);
	// void() ad_elim_atk2 =[ $attack2, ad_elim_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	self.state (32.0f, G->ad_elim_atk3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:198
void ad_elim_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk3);
	// void() ad_elim_atk3 =[ $attack3, ad_elim_atk4 ] {ad_ai_face();};
	self.state (33.0f, G->ad_elim_atk4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:199
void ad_elim_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk4);
	// void() ad_elim_atk4 =[ $attack4, ad_elim_atk5 ] {ad_ai_face();};
	self.state (34.0f, G->ad_elim_atk5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:200
void ad_elim_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk5);
	// void() ad_elim_atk5 =[ $attack5, ad_elim_atk6 ] {ad_ai_face();};
	self.state (35.0f, G->ad_elim_atk6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:201
void ad_elim_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk6);
	// void() ad_elim_atk6 =[ $attack6, ad_elim_atk7 ] {ad_ai_face();ad_eliminator_fire();};
	self.state (36.0f, G->ad_elim_atk7);
	qc::ad_ai_face (self);
	qc::ad_eliminator_fire (self);
}

// ad/ad_mon_enforcer.qc:202
void ad_elim_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk7);
	// void() ad_elim_atk7 =[ $attack7, ad_elim_atk8 ] {};
	game::self ().state (37.0f, G->ad_elim_atk8);
}

// ad/ad_mon_enforcer.qc:203
void ad_elim_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk8);
	// void() ad_elim_atk8 =[ $attack8, ad_elim_atk9 ] {};
	game::self ().state (38.0f, G->ad_elim_atk9);
}

// ad/ad_mon_enforcer.qc:204
void ad_elim_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk9);
	// void() ad_elim_atk9 =[ $attack5, ad_elim_atk10 ] {ad_ai_face();};
	self.state (35.0f, G->ad_elim_atk10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:205
void ad_elim_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk10);
	// void() ad_elim_atk10 =[ $attack6, ad_elim_atk11 ] {ad_ai_face();ad_eliminator_fire();};
	self.state (36.0f, G->ad_elim_atk11);
	qc::ad_ai_face (self);
	qc::ad_eliminator_fire (self);
}

// ad/ad_mon_enforcer.qc:206
void ad_elim_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk11);
	// void() ad_elim_atk11 =[ $attack7, ad_elim_atk12 ] {};
	game::self ().state (37.0f, G->ad_elim_atk12);
}

// ad/ad_mon_enforcer.qc:207
void ad_elim_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk12);
	// void() ad_elim_atk12 =[ $attack8, ad_elim_atk13 ] {};
	game::self ().state (38.0f, G->ad_elim_atk13);
}

// ad/ad_mon_enforcer.qc:208
void ad_elim_atk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk13);
	// void() ad_elim_atk13 =[ $attack9, ad_elim_atk14 ] {ad_ai_face();};
	self.state (39.0f, G->ad_elim_atk14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_enforcer.qc:209
void ad_elim_atk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk14);
	// void() ad_elim_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_elim_atk1);};
	self.state (40.0f, G->ad_enf_run1);
	qc::ad_ai_face (self);
	qc::ad_SUB_CheckRefire (self, G->ad_elim_atk1);
}

// ad/ad_mon_enforcer.qc:212
void ad_enf_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina1);
	// void() ad_enf_paina1 =[ $paina1, ad_enf_paina2 ] {};
	game::self ().state (66.0f, G->ad_enf_paina2);
}

// ad/ad_mon_enforcer.qc:213
void ad_enf_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina2);
	// void() ad_enf_paina2 =[ $paina2, ad_enf_paina3 ] {};
	game::self ().state (67.0f, G->ad_enf_paina3);
}

// ad/ad_mon_enforcer.qc:214
void ad_enf_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina3);
	// void() ad_enf_paina3 =[ $paina3, ad_enf_paina4 ] {};
	game::self ().state (68.0f, G->ad_enf_paina4);
}

// ad/ad_mon_enforcer.qc:215
void ad_enf_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina4);
	// void() ad_enf_paina4 =[ $paina4, ad_enf_run1 ] {};
	game::self ().state (69.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:218
void ad_enf_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb1);
	// void() ad_enf_painb1 =[ $painb1, ad_enf_painb2 ] {};
	game::self ().state (70.0f, G->ad_enf_painb2);
}

// ad/ad_mon_enforcer.qc:219
void ad_enf_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb2);
	// void() ad_enf_painb2 =[ $painb2, ad_enf_painb3 ] {};
	game::self ().state (71.0f, G->ad_enf_painb3);
}

// ad/ad_mon_enforcer.qc:220
void ad_enf_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb3);
	// void() ad_enf_painb3 =[ $painb3, ad_enf_painb4 ] {};
	game::self ().state (72.0f, G->ad_enf_painb4);
}

// ad/ad_mon_enforcer.qc:221
void ad_enf_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb4);
	// void() ad_enf_painb4 =[ $painb4, ad_enf_painb5 ] {};
	game::self ().state (73.0f, G->ad_enf_painb5);
}

// ad/ad_mon_enforcer.qc:222
void ad_enf_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb5);
	// void() ad_enf_painb5 =[ $painb5, ad_enf_run1 ] {};
	game::self ().state (74.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:225
void ad_enf_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc1);
	// void() ad_enf_painc1 =[ $painc1, ad_enf_painc2 ] {};
	game::self ().state (75.0f, G->ad_enf_painc2);
}

// ad/ad_mon_enforcer.qc:226
void ad_enf_painc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc2);
	// void() ad_enf_painc2 =[ $painc2, ad_enf_painc3 ] {ad_monster_footstep(ad_FALSE);};
	self.state (76.0f, G->ad_enf_painc3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_enforcer.qc:227
void ad_enf_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc3);
	// void() ad_enf_painc3 =[ $painc3, ad_enf_painc4 ] {};
	game::self ().state (77.0f, G->ad_enf_painc4);
}

// ad/ad_mon_enforcer.qc:228
void ad_enf_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc4);
	// void() ad_enf_painc4 =[ $painc4, ad_enf_painc5 ] {};
	game::self ().state (78.0f, G->ad_enf_painc5);
}

// ad/ad_mon_enforcer.qc:229
void ad_enf_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc5);
	// void() ad_enf_painc5 =[ $painc5, ad_enf_painc6 ] {};
	game::self ().state (79.0f, G->ad_enf_painc6);
}

// ad/ad_mon_enforcer.qc:230
void ad_enf_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc6);
	// void() ad_enf_painc6 =[ $painc6, ad_enf_painc7 ] {};
	game::self ().state (80.0f, G->ad_enf_painc7);
}

// ad/ad_mon_enforcer.qc:231
void ad_enf_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc7);
	// void() ad_enf_painc7 =[ $painc7, ad_enf_painc8 ] {};
	game::self ().state (81.0f, G->ad_enf_painc8);
}

// ad/ad_mon_enforcer.qc:232
void ad_enf_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc8);
	// void() ad_enf_painc8 =[ $painc8, ad_enf_run1 ] {};
	game::self ().state (82.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:235
void ad_enf_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind1);
	// void() ad_enf_paind1 =[ $paind1, ad_enf_paind2 ] {};
	game::self ().state (83.0f, G->ad_enf_paind2);
}

// ad/ad_mon_enforcer.qc:236
void ad_enf_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind2);
	// void() ad_enf_paind2 =[ $paind2, ad_enf_paind3 ] {};
	game::self ().state (84.0f, G->ad_enf_paind3);
}

// ad/ad_mon_enforcer.qc:237
void ad_enf_paind3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind3);
	// void() ad_enf_paind3 =[ $paind3, ad_enf_paind4 ] {ad_monster_footstep(ad_FALSE);};
	self.state (85.0f, G->ad_enf_paind4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_enforcer.qc:238
void ad_enf_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind4);
	// void() ad_enf_paind4 =[ $paind4, ad_enf_paind5 ] {ad_ai_painforward(2);};
	self.state (86.0f, G->ad_enf_paind5);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_enforcer.qc:239
void ad_enf_paind5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind5);
	// void() ad_enf_paind5 =[ $paind5, ad_enf_paind6 ] {ad_ai_painforward(1);};
	self.state (87.0f, G->ad_enf_paind6);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_enforcer.qc:240
void ad_enf_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind6);
	// void() ad_enf_paind6 =[ $paind6, ad_enf_paind7 ] {};
	game::self ().state (88.0f, G->ad_enf_paind7);
}

// ad/ad_mon_enforcer.qc:241
void ad_enf_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind7);
	// void() ad_enf_paind7 =[ $paind7, ad_enf_paind8 ] {};
	game::self ().state (89.0f, G->ad_enf_paind8);
}

// ad/ad_mon_enforcer.qc:242
void ad_enf_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind8);
	// void() ad_enf_paind8 =[ $paind8, ad_enf_paind9 ] {};
	game::self ().state (90.0f, G->ad_enf_paind9);
}

// ad/ad_mon_enforcer.qc:243
void ad_enf_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind9);
	// void() ad_enf_paind9 =[ $paind9, ad_enf_paind10 ] {};
	game::self ().state (91.0f, G->ad_enf_paind10);
}

// ad/ad_mon_enforcer.qc:244
void ad_enf_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind10);
	// void() ad_enf_paind10 =[ $paind10, ad_enf_paind11 ] {};
	game::self ().state (92.0f, G->ad_enf_paind11);
}

// ad/ad_mon_enforcer.qc:245
void ad_enf_paind11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind11);
	// void() ad_enf_paind11 =[ $paind11, ad_enf_paind12 ] {ad_ai_painforward(1);};
	self.state (93.0f, G->ad_enf_paind12);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_enforcer.qc:246
void ad_enf_paind12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind12);
	// void() ad_enf_paind12 =[ $paind12, ad_enf_paind13 ] {ad_ai_painforward(1);};
	self.state (94.0f, G->ad_enf_paind13);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_enforcer.qc:247
void ad_enf_paind13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind13);
	// void() ad_enf_paind13 =[ $paind13, ad_enf_paind14 ] {ad_ai_painforward(1);};
	self.state (95.0f, G->ad_enf_paind14);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_enforcer.qc:248
void ad_enf_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind14);
	// void() ad_enf_paind14 =[ $paind14, ad_enf_paind15 ] {};
	game::self ().state (96.0f, G->ad_enf_paind15);
}

// ad/ad_mon_enforcer.qc:249
void ad_enf_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind15);
	// void() ad_enf_paind15 =[ $paind15, ad_enf_paind16 ] {};
	game::self ().state (97.0f, G->ad_enf_paind16);
}

// ad/ad_mon_enforcer.qc:250
void ad_enf_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind16);
	// void() ad_enf_paind16 =[ $paind16, ad_enf_paind17 ] {ad_ai_pain(1);};
	game::self ().state (98.0f, G->ad_enf_paind17);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_enforcer.qc:251
void ad_enf_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind17);
	// void() ad_enf_paind17 =[ $paind17, ad_enf_paind18 ] {ad_ai_pain(1);};
	game::self ().state (99.0f, G->ad_enf_paind18);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_enforcer.qc:252
void ad_enf_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind18);
	// void() ad_enf_paind18 =[ $paind18, ad_enf_paind19 ] {};
	game::self ().state (100.0f, G->ad_enf_paind19);
}

// ad/ad_mon_enforcer.qc:253
void ad_enf_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind19);
	// void() ad_enf_paind19 =[ $paind19, ad_enf_run1 ] {};
	game::self ().state (101.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:257
void ad_enf_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.2) ad_enf_paina1 ();
			if (self->lip < 0.200000003f)
			{
				qc::ad_enf_paina1 ();
				// else if (self.lip < 0.4) ad_enf_painb1 ();
				return;
			}
			if (self->lip < 0.400000006f)
			{
				qc::ad_enf_painb1 ();
				// else if (self.lip < 0.7) ad_enf_painc1 ();
				return;
			}
			if (self->lip < 0.699999988f)
			{
				qc::ad_enf_painc1 ();
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.9;
			self.set (&qfields::ad_pain_finished, G->time + 1.89999998f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1 ();
		}
		// };
	}
}

// ad/ad_mon_enforcer.qc:288
void ad_enf_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die1);
	// void() ad_enf_die1 =[ $death1, ad_enf_die2 ] {};
	game::self ().state (41.0f, G->ad_enf_die2);
}

// ad/ad_mon_enforcer.qc:289
void ad_enf_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die2);
	// void() ad_enf_die2 =[ $death2, ad_enf_die3 ] {ad_monster_check_gib();};
	game::self ().state (42.0f, G->ad_enf_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_enforcer.qc:290
void ad_enf_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die3);
	// void() ad_enf_die3 =[ $death3, ad_enf_die4 ] {ad_monster_check_gib();
	game::self ().state (43.0f, G->ad_enf_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_enforcer.qc:292
void ad_enf_die4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die4);
	// void() ad_enf_die4 =[ $death4, ad_enf_die5 ] {ad_ai_forward(14);};
	self.state (44.0f, G->ad_enf_die5);
	qc::ad_ai_forward (self, 14.0f);
}

// ad/ad_mon_enforcer.qc:293
void ad_enf_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die5);
	// void() ad_enf_die5 =[ $death5, ad_enf_die6 ] {ad_ai_forward(2);};
	self.state (45.0f, G->ad_enf_die6);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_enforcer.qc:294
void ad_enf_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die6);
	// void() ad_enf_die6 =[ $death6, ad_enf_die7 ] {};
	game::self ().state (46.0f, G->ad_enf_die7);
}

// ad/ad_mon_enforcer.qc:295
void ad_enf_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die7);
	// void() ad_enf_die7 =[ $death7, ad_enf_die8 ] {};
	game::self ().state (47.0f, G->ad_enf_die8);
}

// ad/ad_mon_enforcer.qc:296
void ad_enf_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die8);
	// void() ad_enf_die8 =[ $death8, ad_enf_die9 ] {};
	game::self ().state (48.0f, G->ad_enf_die9);
}

// ad/ad_mon_enforcer.qc:297
void ad_enf_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die9);
	// void() ad_enf_die9 =[ $death9, ad_enf_die10 ] {ad_ai_forward(3);};
	self.state (49.0f, G->ad_enf_die10);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_enforcer.qc:298
void ad_enf_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die10);
	// void() ad_enf_die10 =[ $death10, ad_enf_die11 ] {ad_ai_forward(5);};
	self.state (50.0f, G->ad_enf_die11);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_enforcer.qc:299
void ad_enf_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die11);
	// void() ad_enf_die11 =[ $death11, ad_enf_die12 ] {ad_ai_forward(5);};
	self.state (51.0f, G->ad_enf_die12);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_enforcer.qc:300
void ad_enf_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die12);
	// void() ad_enf_die12 =[ $death12, ad_enf_die13 ] {ad_ai_forward(5);};
	self.state (52.0f, G->ad_enf_die13);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_enforcer.qc:301
void ad_enf_die13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die13);
	// void() ad_enf_die13 =[ $death13, ad_enf_die14 ] {ad_monster_death_postcheck();};
	self.state (53.0f, G->ad_enf_die14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_enforcer.qc:302
void ad_enf_die14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die14);
	// void() ad_enf_die14 =[ $death14, ad_enf_die14 ] {ad_monster_deadbody_check();};
	self.state (54.0f, G->ad_enf_die14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_enforcer.qc:305
void ad_enf_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie1);
	// void() ad_enf_fdie1 =[ $fdeath1, ad_enf_fdie2 ] {};
	game::self ().state (55.0f, G->ad_enf_fdie2);
}

// ad/ad_mon_enforcer.qc:306
void ad_enf_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie2);
	// void() ad_enf_fdie2 =[ $fdeath2, ad_enf_fdie3 ] {ad_monster_check_gib();};
	game::self ().state (56.0f, G->ad_enf_fdie3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_enforcer.qc:307
void ad_enf_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie3);
	// void() ad_enf_fdie3 =[ $fdeath3, ad_enf_fdie4 ] {ad_monster_check_gib();
	game::self ().state (57.0f, G->ad_enf_fdie4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_enforcer.qc:309
void ad_enf_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie4);
	// void() ad_enf_fdie4 =[ $fdeath4, ad_enf_fdie5 ] {};
	game::self ().state (58.0f, G->ad_enf_fdie5);
}

// ad/ad_mon_enforcer.qc:310
void ad_enf_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie5);
	// void() ad_enf_fdie5 =[ $fdeath5, ad_enf_fdie6 ] {};
	game::self ().state (59.0f, G->ad_enf_fdie6);
}

// ad/ad_mon_enforcer.qc:311
void ad_enf_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie6);
	// void() ad_enf_fdie6 =[ $fdeath6, ad_enf_fdie7 ] {};
	game::self ().state (60.0f, G->ad_enf_fdie7);
}

// ad/ad_mon_enforcer.qc:312
void ad_enf_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie7);
	// void() ad_enf_fdie7 =[ $fdeath7, ad_enf_fdie8 ] {};
	game::self ().state (61.0f, G->ad_enf_fdie8);
}

// ad/ad_mon_enforcer.qc:313
void ad_enf_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie8);
	// void() ad_enf_fdie8 =[ $fdeath8, ad_enf_fdie9 ] {};
	game::self ().state (62.0f, G->ad_enf_fdie9);
}

// ad/ad_mon_enforcer.qc:314
void ad_enf_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie9);
	// void() ad_enf_fdie9 =[ $fdeath9, ad_enf_fdie10 ] {};
	game::self ().state (63.0f, G->ad_enf_fdie10);
}

// ad/ad_mon_enforcer.qc:315
void ad_enf_fdie10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie10);
	// void() ad_enf_fdie10 =[ $fdeath10, ad_enf_fdie11 ] {ad_monster_death_postcheck();};
	self.state (64.0f, G->ad_enf_fdie11);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_enforcer.qc:316
void ad_enf_fdie11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie11);
	// void() ad_enf_fdie11 =[ $fdeath11, ad_enf_fdie11 ] {ad_monster_deadbody_check();};
	self.state (65.0f, G->ad_enf_fdie11);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_enforcer.qc:320
void ad_enf_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_death1_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_enf_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_enf_die1 ();
			// };
			return;
		}
		// else ad_enf_fdie1 ();
		qc::ad_enf_fdie1 ();
	}
	// };
}

// ad/ad_mon_enforcer.qc:336
void ad_monster_base_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_base_enforcer);
	const Ent self = game::self ();
	// self.mdl = "progs/mon_enforcer.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_enforcer_mdl);
	// self.ad_headmdl = "progs/h_enforcer.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_enforcer_mdl);
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_enforcergun_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// self.ad_gibhealth = -35;
	self.set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // low pain threshold
	self.set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Long pain animation for axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy player
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '28 8.5 16'; // End of Gun
	self.set (&qfields::ad_attack_offset, glm::vec3 (28.0f, 8.5f, 16.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ (self->ad_deathstring, qstr::empty))
	{
		// self.ad_deathstring = " was blasted by an Enforcer\n";
		self.set (&qfields::ad_deathstring, qstr::was_blasted_by_an_enforcer_nl);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.ad_classtype == ad_CT_MONELIMATOR) self.ad_resist_cells = 0.5;
	if (self->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		self.set (&qfields::ad_resist_cells, 0.5f);
		// else if (self.ad_classtype == ad_CT_MONDEFENDER) self.ad_resist_rockets = 0.5;
	}
	else if (self->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		self.set (&qfields::ad_resist_rockets, 0.5f);
	}
	// self.ad_th_stand = ad_enf_stand1;
	self.set (&qfields::ad_th_stand, G->ad_enf_stand1);
	// self.ad_th_walk = ad_enf_walk1;
	self.set (&qfields::ad_th_walk, G->ad_enf_walk1);
	// self.ad_th_run = ad_enf_run1;
	self.set (&qfields::ad_th_run, G->ad_enf_run1);
	// self.ad_th_pain = ad_enf_pain;
	self.set (&qfields::ad_th_pain, G->ad_enf_pain);
	// self.ad_th_die = ad_enf_die;
	self.set (&qfields::ad_th_die, G->ad_enf_die);
	// self.ad_classgroup = ad_CG_ENFORCER;
	self.set (&qfields::ad_classgroup, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_enforcer.qc:382
void ad_monster_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_enforcer);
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
	// self.ad_classtype = ad_CT_MONENFORCER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONENFORCER);
	// precache_model (ad_MODEL_PROJ_LASER); // Originally - progs/laser.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_LASERGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASERGRN));
	}
	// if (self.health < 1) self.health = ad_HP_MONENFORCER;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TD_FROM_);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 3.0f);
	}
	// self.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	game::self ().set (&qfields::ad_exactskin, qbi::rint (t0 + -0.5f));
	// self.ad_gib1skin = 0;
	game::self ().set (&qfields::ad_gib1skin, 0.0f);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_count = 4;
	game::self ().set (&qfields::ad_sight_count, 4.0f);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// self.ad_sight_sound2 = "enforcer/sight2.wav";
	game::self ().set (&qfields::ad_sight_sound2, qstr::enforcer_sight2_wav);
	// self.ad_sight_sound3 = "enforcer/sight3.wav";
	game::self ().set (&qfields::ad_sight_sound3, qstr::enforcer_sight3_wav);
	// self.ad_sight_sound4 = "enforcer/sight4.wav";
	game::self ().set (&qfields::ad_sight_sound4, qstr::enforcer_sight4_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (E (G->self)->ad_sight_sound2);
	// precache_sound (self.ad_sight_sound3);
	bi::precache_sound (E (G->self)->ad_sight_sound3);
	// precache_sound (self.ad_sight_sound4);
	bi::precache_sound (E (G->self)->ad_sight_sound4);
	// precache_sound (ad_SOUND_LASER_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	// precache_sound (ad_SOUND_LASER_HIT);
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	// self.ad_th_missile = ad_enf_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_enf_atk1);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// }
}

// ad/ad_mon_enforcer.qc:427
void ad_monster_defender ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_defender);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DEFENDER)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONDEFENDER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDEFENDER);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// if (self.health < 1) self.health = 100;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
	}
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E (G->self)->ammo_shells < 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 0.0f);
		// else if (self.ammo_shells == 0) self.ammo_shells = 5;
	}
	else if (E (G->self)->ammo_shells == 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 5.0f);
	}
	// self.ad_exactskin = 3 + rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	t0 = 3.0f + qbi::rint (t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 1;
	game::self ().set (&qfields::ad_gib1skin, 1.0f);
	// self.ad_idle_sound = "enforcer/def_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_def_idle1_wav);
	// self.ad_idle_sound2 = "enforcer/def_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, qstr::enforcer_def_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (E (G->self)->ad_idle_sound2);
	// self.ad_sight_sound = "enforcer/def_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_def_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/def_ssg_load.wav");
	bi::precache_sound (qstr::enforcer_def_ssg_load_wav);
	// precache_sound ("enforcer/def_ssg_fire.wav");
	bi::precache_sound (qstr::enforcer_def_ssg_fire_wav);
	// self.ad_th_missile = ad_def_atkgl1;
	game::self ().set (&qfields::ad_th_missile, G->ad_def_atkgl1);
	// self.ad_th_melee = ad_def_atkssg1;
	game::self ().set (&qfields::ad_th_melee, G->ad_def_atkssg1);
	// self.ad_th_checkattack = ad_DefenderCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DefenderCheckAttack);
	// self.ad_bouncegrenade = ad_TRUE;
	game::self ().set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_deathstring = " was destroyed by a Defender\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_destroyed_by_a_defender_nl);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// };
}

// ad/ad_mon_enforcer.qc:471
void ad_monster_eliminator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eliminator);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ELIMINATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->AID_LAVA_NAILS_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONELIMATOR;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONELIMATOR);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	}
	// if (self.health < 1) self.health = 120;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 120.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 5;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 5.0f);
	}
	// self.ad_exactskin = 6 + rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	t0 = 6.0f + qbi::rint (t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 2;
	game::self ().set (&qfields::ad_gib1skin, 2.0f);
	// self.ad_idle_sound = "enforcer/elim_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_elim_idle1_wav);
	// self.ad_idle_sound2 = "enforcer/elim_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, qstr::enforcer_elim_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (E (G->self)->ad_idle_sound2);
	// self.ad_sight_sound = "enforcer/elim_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_elim_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_th_missile = ad_elim_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_elim_atk1);
	// self.ad_th_checkattack = ad_EliminatorCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_EliminatorCheckAttack);
	// self.ad_deathstring = " was assasinated by a Eliminator\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_assasinated_by_a_eliminator_nl);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_enf_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand1 ();
	QCPP_DONEG ();
}
void ad_enf_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand2 ();
	QCPP_DONEG ();
}
void ad_enf_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand3 ();
	QCPP_DONEG ();
}
void ad_enf_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand4 ();
	QCPP_DONEG ();
}
void ad_enf_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand5 ();
	QCPP_DONEG ();
}
void ad_enf_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand6 ();
	QCPP_DONEG ();
}
void ad_enf_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_stand7 ();
	QCPP_DONEG ();
}
void ad_enf_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk1 ();
	QCPP_DONEG ();
}
void ad_enf_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk2 ();
	QCPP_DONEG ();
}
void ad_enf_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk3 ();
	QCPP_DONEG ();
}
void ad_enf_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk4 ();
	QCPP_DONEG ();
}
void ad_enf_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk5 ();
	QCPP_DONEG ();
}
void ad_enf_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk6 ();
	QCPP_DONEG ();
}
void ad_enf_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk7 ();
	QCPP_DONEG ();
}
void ad_enf_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk8 ();
	QCPP_DONEG ();
}
void ad_enf_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk9 ();
	QCPP_DONEG ();
}
void ad_enf_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk10 ();
	QCPP_DONEG ();
}
void ad_enf_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk11 ();
	QCPP_DONEG ();
}
void ad_enf_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk12 ();
	QCPP_DONEG ();
}
void ad_enf_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk13 ();
	QCPP_DONEG ();
}
void ad_enf_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk14 ();
	QCPP_DONEG ();
}
void ad_enf_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk15 ();
	QCPP_DONEG ();
}
void ad_enf_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_walk16 ();
	QCPP_DONEG ();
}
void ad_enf_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run1 ();
	QCPP_DONEG ();
}
void ad_enf_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run2 ();
	QCPP_DONEG ();
}
void ad_enf_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run3 ();
	QCPP_DONEG ();
}
void ad_enf_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run4 ();
	QCPP_DONEG ();
}
void ad_enf_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run5 ();
	QCPP_DONEG ();
}
void ad_enf_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run6 ();
	QCPP_DONEG ();
}
void ad_enf_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run7 ();
	QCPP_DONEG ();
}
void ad_enf_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_run8 ();
	QCPP_DONEG ();
}
void ad_enforcer_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_enforcer_fire (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk1 ();
	QCPP_DONEG ();
}
void ad_enf_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk6 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk7 ();
	QCPP_DONEG ();
}
void ad_enf_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk8 ();
	QCPP_DONEG ();
}
void ad_enf_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk10 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk11 ();
	QCPP_DONEG ();
}
void ad_enf_atk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk12 ();
	QCPP_DONEG ();
}
void ad_enf_atk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk13 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_atk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_atk14 (game::self ());
	QCPP_DONEG ();
}
void ad_defender_ssg ()
{
	float* const qg = qcvm->globals;
	qc::ad_defender_ssg ();
	QCPP_DONEG ();
}
void ad_def_atkssg1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg1 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg2 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg3 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg4 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg5 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg6 ();
	QCPP_DONEG ();
}
void ad_def_atkssg7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg7 ();
	QCPP_DONEG ();
}
void ad_def_atkssg8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg8 ();
	QCPP_DONEG ();
}
void ad_def_atkssg9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg9 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkssg10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkssg10 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl1 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl2 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl3 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl4 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl5 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl6 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl7 ();
	QCPP_DONEG ();
}
void ad_def_atkgl8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl8 ();
	QCPP_DONEG ();
}
void ad_def_atkgl9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl9 (game::self ());
	QCPP_DONEG ();
}
void ad_def_atkgl10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_def_atkgl10 (game::self ());
	QCPP_DONEG ();
}
void ad_eliminator_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_eliminator_fire (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk6 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk7 ();
	QCPP_DONEG ();
}
void ad_elim_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk8 ();
	QCPP_DONEG ();
}
void ad_elim_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk10 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk11 ();
	QCPP_DONEG ();
}
void ad_elim_atk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk12 ();
	QCPP_DONEG ();
}
void ad_elim_atk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk13 (game::self ());
	QCPP_DONEG ();
}
void ad_elim_atk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elim_atk14 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paina1 ();
	QCPP_DONEG ();
}
void ad_enf_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paina2 ();
	QCPP_DONEG ();
}
void ad_enf_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paina3 ();
	QCPP_DONEG ();
}
void ad_enf_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paina4 ();
	QCPP_DONEG ();
}
void ad_enf_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painb1 ();
	QCPP_DONEG ();
}
void ad_enf_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painb2 ();
	QCPP_DONEG ();
}
void ad_enf_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painb3 ();
	QCPP_DONEG ();
}
void ad_enf_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painb4 ();
	QCPP_DONEG ();
}
void ad_enf_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painb5 ();
	QCPP_DONEG ();
}
void ad_enf_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc1 ();
	QCPP_DONEG ();
}
void ad_enf_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc2 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc3 ();
	QCPP_DONEG ();
}
void ad_enf_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc4 ();
	QCPP_DONEG ();
}
void ad_enf_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc5 ();
	QCPP_DONEG ();
}
void ad_enf_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc6 ();
	QCPP_DONEG ();
}
void ad_enf_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc7 ();
	QCPP_DONEG ();
}
void ad_enf_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_painc8 ();
	QCPP_DONEG ();
}
void ad_enf_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind1 ();
	QCPP_DONEG ();
}
void ad_enf_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind2 ();
	QCPP_DONEG ();
}
void ad_enf_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind3 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind4 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind5 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind6 ();
	QCPP_DONEG ();
}
void ad_enf_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind7 ();
	QCPP_DONEG ();
}
void ad_enf_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind8 ();
	QCPP_DONEG ();
}
void ad_enf_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind9 ();
	QCPP_DONEG ();
}
void ad_enf_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind10 ();
	QCPP_DONEG ();
}
void ad_enf_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind11 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind12 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind13 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind14 ();
	QCPP_DONEG ();
}
void ad_enf_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind15 ();
	QCPP_DONEG ();
}
void ad_enf_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind16 ();
	QCPP_DONEG ();
}
void ad_enf_paind17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind17 ();
	QCPP_DONEG ();
}
void ad_enf_paind18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind18 ();
	QCPP_DONEG ();
}
void ad_enf_paind19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_paind19 ();
	QCPP_DONEG ();
}
void ad_enf_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_enf_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die1 ();
	QCPP_DONEG ();
}
void ad_enf_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die2 ();
	QCPP_DONEG ();
}
void ad_enf_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die3 ();
	QCPP_DONEG ();
}
void ad_enf_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die4 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die5 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die6 ();
	QCPP_DONEG ();
}
void ad_enf_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die7 ();
	QCPP_DONEG ();
}
void ad_enf_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die8 ();
	QCPP_DONEG ();
}
void ad_enf_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die10 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die13 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die14 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_fdie1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie1 ();
	QCPP_DONEG ();
}
void ad_enf_fdie2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie2 ();
	QCPP_DONEG ();
}
void ad_enf_fdie3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie3 ();
	QCPP_DONEG ();
}
void ad_enf_fdie4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie4 ();
	QCPP_DONEG ();
}
void ad_enf_fdie5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie5 ();
	QCPP_DONEG ();
}
void ad_enf_fdie6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie6 ();
	QCPP_DONEG ();
}
void ad_enf_fdie7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie7 ();
	QCPP_DONEG ();
}
void ad_enf_fdie8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie8 ();
	QCPP_DONEG ();
}
void ad_enf_fdie9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie9 ();
	QCPP_DONEG ();
}
void ad_enf_fdie10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie10 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_fdie11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_fdie11 (game::self ());
	QCPP_DONEG ();
}
void ad_enf_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die ();
	QCPP_DONEG ();
}
void ad_monster_base_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_base_enforcer ();
	QCPP_DONEG ();
}
void ad_monster_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_enforcer ();
	QCPP_DONEG ();
}
void ad_monster_defender ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_defender ();
	QCPP_DONEG ();
}
void ad_monster_eliminator ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_eliminator ();
	QCPP_DONEG ();
}
} // namespace qct
